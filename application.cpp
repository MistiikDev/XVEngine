#include "application.h"

bool Application::m_isRunning = true;
GraphicContext* Application::s_graphicCTX = nullptr;
Scene Application::scene;

float rot = 0.0f;

StaticModel CreateDebugCube()
{
    StaticModel model = StaticModel{};
    StaticMesh mesh = StaticMesh{};
    VertexGroup group = VertexGroup{};

    // 8 unique vertices of a cube
    std::vector<Vertex> vertices = {
        // Position              Normal           UV
        { {-0.5f, -0.5f, -0.5f}, {0, 0, -1}, {0, 0} }, // 0 front
        { { 0.5f, -0.5f, -0.5f}, {0, 0, -1}, {1, 0} }, // 1
        { { 0.5f,  0.5f, -0.5f}, {0, 0, -1}, {1, 1} }, // 2
        { {-0.5f,  0.5f, -0.5f}, {0, 0, -1}, {0, 1} }, // 3

        { {-0.5f, -0.5f,  0.5f}, {0, 0,  1}, {0, 0} }, // 4 back
        { { 0.5f, -0.5f,  0.5f}, {0, 0,  1}, {1, 0} }, // 5
        { { 0.5f,  0.5f,  0.5f}, {0, 0,  1}, {1, 1} }, // 6
        { {-0.5f,  0.5f,  0.5f}, {0, 0,  1}, {0, 1} }, // 7
    };

    std::vector<uint32_t> indices = {
        0, 1, 2,  0, 2, 3,  // front
        4, 6, 5,  4, 7, 6,  // back
        0, 3, 7,  0, 7, 4,  // left
        1, 5, 6,  1, 6, 2,  // right
        3, 2, 6,  3, 6, 7,  // top
        0, 4, 5,  0, 5, 1   // bottom
    };

    group.Offset = 0;
    group.Count = vertices.size();
    group.IndexCount = indices.size();
    group.vertices = vertices;

    mesh.vertexCount = vertices.size();
    mesh.indexCount = indices.size();
    mesh.vertexGroupCount = 1;
    mesh.vertexGroups.push_back(group);
    mesh.indices = indices;

    model.MatCount = 0;
    model.mesh = mesh;

    return model;
}

void Application::Init() {
    xv::UserSettings settings = Bootstrap::GetUserSettings();

    bool bWindowInit = Window::Create(settings);
    if (bWindowInit) {
        XV_LOG_DEBUG("SDL {}: {}", "Window", "Window sucessfully initiated.");
    }

    if (settings.graphics.api == xv::GraphicsAPI::OpenGL) {
        // TODO : Deprecate GLContext
    }
    else if (settings.graphics.api == xv::GraphicsAPI::DirectX11) {
        s_graphicCTX = new DX11Context();
    }

    if (s_graphicCTX == nullptr) {
        // TODO: Proper error handling here
        return;
    }

    XV_LOG_DEBUG("App Graphics {}: {}", "USING Render API", (settings.graphics.api == xv::GraphicsAPI::DirectX11) ? "DirectX11" : "OpenGL");

    scene = Scene{};
    scene.camera = new Camera(
        0.1f,
        0.1f,
        glm::radians(70.0f),
        (float)(settings.graphics.ScreenW),
        (float)(settings.graphics.ScreenH)
    );

    // INIT SCENE / TEMPLATE FOR NOW
    Model* model1 = new Model{};
    Model* model2 = new Model{};

    model1->ID = 1;
    model2->ID = 2;

    model1->transform.position = glm::vec3(0, 0, -5); // perspective * view1 * model;
    model2->transform.position = glm::vec3(3, 0, -5); // perspective * view2 * model;

    scene.models.push_back(model1);
    scene.models.push_back(model2);

    //
    scene.camera->Init(glm::vec3(1, 1, 1));
    s_graphicCTX->Init(0, 0, settings.graphics.ScreenW, settings.graphics.ScreenH); // TODO: Replace with actual window resoltion like Window::GetResoltion
    
    std::string xmdel = "assets\\Yoshi.xmdl";

    model1->staticModel = XMDL::readModelDX11(
        s_graphicCTX->GetContext(),
        xmdel,
        nullptr
    );

    model2->staticModel = CreateDebugCube();
    

    s_graphicCTX->PassBatch(scene);
}

void Application::BeginFrame() {
    Time::Update();

    if (!Window::PollActiveEvents()) {
        m_isRunning = false;
    }

    s_graphicCTX->PrepareRender(); // TODO: pass a batch of verticies maybe...
}

void Application::UpdateFrame(float dt) {
    //DEBUG XV_LOG_DEBUG("{} : {} {}", "Application", "Update : DELTA_TIME = ", dt);
    scene.camera->Update(dt);

    for (Model* model : scene.models) {
        model->transform.rotation = glm::rotate(model->transform.rotation, glm::radians(rot + (10.0f * dt)), glm::vec3(0, 1, 0));
    }
}


void Application::RenderFrame() {
    s_graphicCTX->RenderActive();
}

void Application::EndFrame() {
    Input::Clear();

    s_graphicCTX->SwapBuffers();
}

void Application::Close() {
    XV_LOG_DEBUG("{} : {}", "Application", "CLOSING");
}