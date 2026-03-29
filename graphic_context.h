#ifndef GRAPHIC_CONTEXT
#define GRAPHIC_CONTEXT

#include "window.h"
#include "scene.h"
#include <d3d11.h>

class GraphicContext {
public:
    virtual void Init(int screen_x, int screen_y, int screen_w, int screen_h);
    virtual void PassBatch(Scene& scene);
    virtual void RenderActive();
    virtual void Destroy();

    virtual void PrepareRender();
    virtual void SwapBuffers();

    virtual ID3D11Device* GetContext();

    ~GraphicContext() {

    }

protected:
    static Scene* s_activeScene;
    static Camera* s_activeCamera;
};

#endif