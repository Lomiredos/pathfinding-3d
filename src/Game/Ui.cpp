#include "pch.h"
#include "Ui.h"

Ui::Ui()
{
    cpu_mesh* mesh = new cpu_mesh();
    mesh->CreateCube();
    cpu_material* mat = new cpu_material();

    std::function<void()> callback = []() { };

    Button* button = new Button(mesh, mat, callback);
    button->Place(10.0f, 10.0f, 0.0f);
    m_buttons.push_back(button);

}

void Ui::Update()
{
    cpu_engine* engine = &cpuEngine;
    XMFLOAT2 cursorPos;
    engine->GetCursor(cursorPos);
    
    for (auto button : m_buttons)
    {
        if (cpuInput.IsLeftPressed())
            button->onClick(cursorPos.x, cursorPos.y);
        button->Update(cursorPos.x, cursorPos.y);
    }
}
