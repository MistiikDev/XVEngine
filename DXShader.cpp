#include "DXShader.h"

void DXShader::CreateConstantBuffers() {
    // Create "unforms" vertex constant buffers
    D3D11_BUFFER_DESC CB_desc = {};

    CB_desc.ByteWidth = sizeof(CB_Data);
    CB_desc.Usage = D3D11_USAGE_DYNAMIC;
    CB_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    CB_desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = m_device->CreateBuffer(&CB_desc, nullptr, &this->mShader_ctx_buffer);

    if (FAILED(hr)) {
        XV_LOG_ERROR("Failed to create CST buffer. HRESULT: {}", static_cast<int>(hr));

        return;
    }

    XV_LOG_DEBUG("{} : {} ", "DX11_SHADER", "Created Constant Buffers");
}

void DXShader::PassMat4(glm::mat4 mat) {
    D3D11_MAPPED_SUBRESOURCE map_subre;

    CB_Data cb_data;
    cb_data.mvp = glm::transpose(mat);

    m_context->Map(this->mShader_ctx_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map_subre);
    memcpy(map_subre.pData, &cb_data, sizeof(cb_data));
    m_context->Unmap(this->mShader_ctx_buffer.Get(), 0);

    m_context->VSSetConstantBuffers(0, 1, this->mShader_ctx_buffer.GetAddressOf());
}

void DXShader::CompileShaders(const wchar_t* hlsl_shader_source) {
    Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;
    HRESULT hr;

    hr = D3DCompileFromFile(L"default_vs.hlsl", nullptr, nullptr, "VS", "vs_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_ENABLE_STRICTNESS, 0, &this->mVS_shader_buffer, &errorBlob);

    if (FAILED(hr)) {
        if (errorBlob) {
            XV_LOG_ERROR("DX11 VS compile error:\n{}", (char*)errorBlob->GetBufferPointer());
        }
        else {
            XV_LOG_ERROR("DX11 VS compile error: unknown");
        }
    }

    hr = D3DCompileFromFile(L"default_ps.hlsl", nullptr, nullptr, "PS", "ps_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_ENABLE_STRICTNESS, 0, &this->mPS_shader_buffer, nullptr);

    if (FAILED(hr)) {
        if (errorBlob) {
            XV_LOG_ERROR("DX11 PS compile error:\n{}", (char*)errorBlob->GetBufferPointer());
        }
        else {
            XV_LOG_ERROR("DX11 PS compile error: unknown");
        }
    }

    hr = m_device->CreateVertexShader(this->mVS_shader_buffer->GetBufferPointer(), this->mVS_shader_buffer->GetBufferSize(), NULL, &this->mVS_shader);

    if (FAILED(hr)) {
        XV_LOG_ERROR("{} : {}", "DirectX11 Shader Error", "Failed to Create VS on DEFAULT.hlsl");
    }

    hr = m_device->CreatePixelShader(this->mPS_shader_buffer->GetBufferPointer(), mPS_shader_buffer->GetBufferSize(), NULL, &this->mPS_shader);

    if (FAILED(hr)) {
        XV_LOG_ERROR("{} : {}", "DirectX11 Shader Error", "Failed to Create PS on DEFAULT.hlsl");
    }

    XV_LOG_DEBUG("{} : {}", "DX11_SHADER", "Compiled HLSL Shaders");

    m_context->VSSetShader(this->mVS_shader.Get(), 0, 0);
    m_context->PSSetShader(this->mPS_shader.Get(), 0, 0);
}

void DXShader::Bind() {
    m_context->VSSetShader(this->mVS_shader.Get(), 0, 0);
    m_context->PSSetShader(this->mPS_shader.Get(), 0, 0);
}