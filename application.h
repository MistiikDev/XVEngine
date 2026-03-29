#ifndef APPLICATION_H
#define APPLICATION_H

#include "bootstrap.h"
#include "timexv.h"
#include "window.h"
#include "dx11_context.h"

// temporary
#include "scene.h"

class Application {
public:
    static void Init();
    static void Close();

    static void BeginFrame();
    static void UpdateFrame(float dt);
    static void RenderFrame();
    static void EndFrame();

    static bool bIsRunning() { return m_isRunning; };
private:
    Application() = delete;
    ~Application() = delete;

    static bool m_isRunning;
    static GraphicContext* s_graphicCTX;

    static Scene scene;

};

#endif