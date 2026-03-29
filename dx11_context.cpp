#include "dx11_context.h"

DX11Context::DX11Context() {

}

HWND DX11Context::GetActiveWindowHandle() {
    SDL_Window* win = Window::GetSDLWindow();
    SDL_SysWMinfo wmInfo;
    SDL_VERSION(&wmInfo.version);
    SDL_GetWindowWMInfo(win, &wmInfo);

    m_SDL_HWND = wmInfo.info.win.window;

    XV_LOG_DEBUG("{} : {} ", "DX11_CTX", "Created HWND");

    return m_SDL_HWND;
}


void DX11Context::CreateSwapChain(int screen_w, int screen_h) {
    DXGI_SWAP_CHAIN_DESC scd = { 0 };
    scd.BufferCount = 1;
    scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;               // Buffer will hold RBGA default 8 bytes values (vector3s)
    scd.BufferDesc.Width = screen_w;
    scd.BufferDesc.Height = screen_h;
    scd.BufferDesc.RefreshRate.Numerator = 144;
    scd.BufferDesc.RefreshRate.Denominator = 1;
    scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;          // this buffer will be the rendering target

    scd.OutputWindow = m_SDL_HWND;
    scd.SampleDesc.Count = 1;                                        // TODO: Check wtf this is later (AA)?
    scd.Windowed = TRUE;
    scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;                 // previous buffer is cleared after swap

    // flags
    UINT flags = D3D11_CREATE_DEVICE_DEBUG;
    D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 }; // force strict at dx11

    D3D11CreateDeviceAndSwapChain(
        nullptr,                            // default adapter for gpu
        D3D_DRIVER_TYPE_HARDWARE,           // TODO: Currently set as GPU rendering, can be set by user later if needed
        nullptr,
        flags,
        featureLevels,
        1,
        D3D11_SDK_VERSION,
        &scd,
        &m_swapChain,
        &m_device,
        nullptr,
        &m_context
    );

    XV_LOG_DEBUG("{} : {} ", "DX11_CTX", "Created Swap Chain");
}


void DX11Context::CreateRenderTarget() {
    XV_LOG_DEBUG("{} : {} ", "DX11_CTX", "Created Render Target");

    ID3D11Texture2D* BackBuf;
    m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)(&BackBuf));
    m_device->CreateRenderTargetView(BackBuf, nullptr, &m_renderTargetView);

    BackBuf->Release();
}

void DX11Context::CreateDepthStencil(int screen_w, int screen_h) {
    // 2D Texture Where depth is drawn
    D3D11_TEXTURE2D_DESC depthDesc = {};
    depthDesc.Width = screen_w;
    depthDesc.Height = screen_h;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = 1;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    HRESULT hr = m_device->CreateTexture2D(
        &depthDesc,
        nullptr,
        m_depthBuffer.GetAddressOf()
    );

    if (FAILED(hr)) {
        // TODO: Handle error on texture creation failure
        return;
    }

    hr = m_device->CreateDepthStencilView(
        m_depthBuffer.Get(),
        nullptr,
        m_depthStencilView.GetAddressOf()
    );

    if (FAILED(hr)) {
        // TODO: Handle error on depth stencil view creation failure
        return;
    }

    XV_LOG_DEBUG("{} : {} ", "DX11_CTX", "Created Depth Stencil");
}

void DX11Context::CreateRasterizer() {
    // how to draw the shape
    D3D11_RASTERIZER_DESC rasterDesc = {};
    rasterDesc.FillMode = D3D11_FILL_SOLID;
    rasterDesc.CullMode = D3D11_CULL_NONE; // Disable culling
    rasterDesc.FrontCounterClockwise = FALSE;

    m_device->CreateRasterizerState(&rasterDesc, &m_rasterState);
    m_context->RSSetState(m_rasterState.Get());

    XV_LOG_DEBUG("{} : {} ", "DX11_CTX", "Created Rasterizer");
}

void DX11Context::CreateViewport(int screen_w, int screen_h) {
    D3D11_VIEWPORT vp = {};
    vp.TopLeftX = 0;
    vp.TopLeftY = 0;
    vp.Width = screen_w;
    vp.Height = screen_h;
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;

    m_context->RSSetViewports(1, &vp);
}

void DX11Context::BindRenderTargets() {
    // Merge Render View and Depth View
    m_context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), m_depthStencilView.Get());
}

void DX11Context::Init(int screen_x, int screen_y, int screen_w, int screen_h) {
    // Get HWND First
    XV_LOG_DEBUG("{} : {}", "DirectX11", "INIT");

    GetActiveWindowHandle();
    CreateSwapChain(screen_w, screen_h);
    CreateRenderTarget();
    CreateDepthStencil(screen_w, screen_h);
    CreateRasterizer();
    CreateViewport(screen_w, screen_h);

    BindRenderTargets();


    m_activeShader = new DXShader(m_device, m_context);
    m_activeShader->CreateConstantBuffers();
    m_activeShader->CompileShaders(L"default.hlsl");

    mVertexLayout = new DX11Layout();
    mVertexLayout->LinkAttribute("POSITION", DXGI_FORMAT_R32G32B32_FLOAT, 0);
    mVertexLayout->LinkAttribute("NORMAL", DXGI_FORMAT_R32G32B32_FLOAT, offsetof(Vertex, Normal));
    mVertexLayout->LinkAttribute("TEXCOORD", DXGI_FORMAT_R32G32_FLOAT, offsetof(Vertex, UV));

    mVertexLayout->CompileAttributeLayer(m_device, m_context, m_activeShader->GetVSShaderBuffer());

    //
    HRESULT hr;
    // TODO: Add Image loading (WIC or anything) passs it to mDefaultTexture

    std::string defaultTexturePath = SysUtil::GetExeDir() + "\\assets\\default.xtex";
    ID3D11ShaderResourceView* defaultSRVTexture = XTEX::loadTexSRV(defaultTexturePath, m_device.Get(), nullptr);

    if (defaultSRVTexture == nullptr) {
        printf(">> Could not create default texture from file : %s\n", defaultTexturePath.c_str());
    }
    else {
        mDefaultTexture = Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>(defaultSRVTexture);
    }

    //
    D3D11_SAMPLER_DESC sampler_desc = {};
    sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;

    sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sampler_desc.MinLOD = 0;
    sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;

    m_device->CreateSamplerState(&sampler_desc, mDefaultTextureSamplerState.GetAddressOf());
}

void DX11Context::PassBatch(Scene& scene) {
    s_activeScene = &scene;
    s_activeCamera = scene.camera;

    for (Model* model : s_activeScene->models) {
        // create data buffers for each of the meshs' verticies
        StaticMesh mMesh = model->staticModel.mesh;

        /*
            Create a list of buffers for each vertex groups
        */

        UINT totalVertices = 0;
        std::vector<VertexGroup> vGroups = mMesh.vertexGroups;
        std::vector<Vertex> vertices;

        for (auto& vGroup : vGroups) {
            if (vGroup.vertices.empty() || vGroup.Count <= 0 || vGroup.IndexCount <= 0) {
                XV_LOG_ERROR("{}", "Skipping invalid vertex group");
                continue; 
            }

            totalVertices += vGroup.Count;
            vertices.insert(vertices.end(), vGroup.vertices.begin(), vGroup.vertices.end());
            /*
                TODO: Free vGroup Vertex Data IF SAFE
            */
        }

        DX11Buf* buffer = new DX11Buf();

        buffer->Init(D3D11_USAGE_DEFAULT, D3D11_BIND_VERTEX_BUFFER, 0); // Vertex Buffer
        buffer->UploadData(vertices.data(), totalVertices, sizeof(Vertex));
        buffer->CreateBuffer(m_device);

        mMeshVertexBuffers[model->ID] = buffer; // set mesh buffer

        /*
            Create indices
        */

        DX11Buf* indexBuffer = new DX11Buf();

        indexBuffer->Init(D3D11_USAGE_DEFAULT, D3D11_BIND_INDEX_BUFFER, 0);
        indexBuffer->UploadData(mMesh.indices.data(), mMesh.indices.size(), sizeof(uint32_t));
        indexBuffer->CreateBuffer(m_device);

        mIndexBuffers[model->ID] = indexBuffer;
    }
}

void DX11Context::PrepareRender() {
    const float clearColor[4] = { 0.52f, 0.80f, 0.92f, 1.0f };

    // clear front buffer to prepare swap
    m_context->ClearRenderTargetView(m_renderTargetView.Get(), clearColor);
    m_context->ClearDepthStencilView(
        m_depthStencilView.Get(),
        D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
        1.0f,
        0
    );

    BindRenderTargets();
}

void DX11Context::RenderActive() {
    m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    m_activeShader->Bind();
    mVertexLayout->Bind(m_context);

    UINT STRIDE = sizeof(Vertex);
    UINT OFFSET = 0;

    for (Model* model : s_activeScene->models) {
        if (mMeshVertexBuffers.find(model->ID) == mMeshVertexBuffers.end()) {
            XV_LOG_ERROR("{}", " Mesh not found inside buffer list");
            continue;
        };

        /*
            Set Index List
            Loop through vBuffers
            Draw indexed
        */

        DX11Buf* indexBuffer = mIndexBuffers[model->ID];

        m_activeShader->PassMat4(s_activeCamera->GetVPMatrix() * Transform::ToMatrix(model->transform));
        m_context->IASetIndexBuffer(indexBuffer->GetRawBufferPtr().Get(), DXGI_FORMAT_R32_UINT, 0);
        
        /*
            Activate buffer then draw from active buffer to back buffer
            And Draw texture (s)
        */

        DX11Buf* buffer = mMeshVertexBuffers[model->ID];
        ID3D11ShaderResourceView* textureSRV = mDefaultTexture.Get();
        
        for (auto& vGroup : model->staticModel.mesh.vertexGroups) {
            UINT IndexCount = vGroup.IndexCount;
            UINT IndexOffset = vGroup.Offset;

            if (!model->staticModel.matNameToTexturesSRV.empty()) {
                std::string activeMaterial = model->staticModel.indexToMaterial[IndexOffset];

                auto it = model->staticModel.matNameToTexturesSRV.find(activeMaterial);
                if (it != model->staticModel.matNameToTexturesSRV.end()) {
                    if (it->second != nullptr) {
                        textureSRV = it->second;
                    }
                }
                else {
                    printf("[DX11] Could Not Find Texture For : %s", activeMaterial.c_str());
                }
            }

            m_context->PSSetShaderResources(0, 1, &textureSRV);
            m_context->IASetVertexBuffers(0, 1, (buffer->GetRawBufferPtr().GetAddressOf()), &STRIDE, &OFFSET);
            m_context->DrawIndexed(IndexCount, IndexOffset, 0);
        }
    }
}

void DX11Context::SwapBuffers() {
    m_swapChain->Present(1, 0);
}

void DX11Context::Destroy() {

}