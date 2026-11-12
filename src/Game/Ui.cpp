#include "pch.h"
#include "Ui.h"

Ui::Ui()
{
    cpu_mesh* mesh = new cpu_mesh();
    mesh->CreateCube();
    cpu_material* mat = new cpu_material();

    std::function<void()> callbackPlay = []()
        {
            App::GetInstance().enterCollect();
        };
    Button* buttonPlay = new Button(mesh, mat, callbackPlay);
    buttonPlay->Place(0.0f, 10.0f, -2.0f);
    m_buttons.push_back(buttonPlay);

    std::function<void()> callbackQuit = []()
        {
            cpuEngine.Quit();
        };
    Button* buttonQuit = new Button(mesh, mat, callbackQuit);
    buttonQuit->Place(0.0f, 5.0f, -2.0f);
    m_buttons.push_back(buttonQuit);

}

void Ui::Update()
{
    cpu_engine* engine = &cpuEngine;
    XMFLOAT2 cursorPos;
    engine->GetCursor(cursorPos);

    bool click = cpuInput.IsActionPressed();

    cpu_ray ray;

    cpuEngine.GetCursorRay(ray);
    cpu_hit hit;
    cpu_entity* e = cpuEngine.HitEntity(hit, ray);

    for (auto button : m_buttons)
    {
        button->Update(cursorPos.x, cursorPos.y);

        if (click == false) continue;

        if (e == button->m_entity) {
            button->onClick();
        }
    }
}
