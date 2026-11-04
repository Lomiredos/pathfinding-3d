#pragma once

#include "../cpu-core/cpu_mesh.h"

class App
{
public:
    App();
    virtual ~App();

    static App& GetInstance() { return *s_pApp; }

    void OnStart();
    void OnUpdate();
    void OnExit();
    void OnRender(int pass);

    static void MyPixelShader(cpu_ps_io& io);

private:
    inline static App* s_pApp = nullptr;
    cpu_mesh m_cube;
    cpu_mesh m_plane;
};
