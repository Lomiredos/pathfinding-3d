#include "pch.h"
#include "Ui.h"
#include "GameAssets.h"
#include "TextTexture.h"

void Ui::init(GameAssets* _assets)
{
    std::function<void()> callbackPlay = []()
        {
            App::GetInstance().enterCollect();
        };

    m_font.Create(16);

    TextureUtils::createTextureWithText(&m_playText, &m_font, "   Play   ");
    TextureUtils::createTextureWithText(&m_quitText, &m_font, "   Quit   ");
    TextureUtils::createTextureWithText(&m_resumeText, &m_font, " Resume ");

    m_playMat.pTexture = &m_playText;
    m_quitMat.pTexture = &m_quitText;
    m_resumeMat.pTexture = &m_resumeText;

    Button* buttonPlay = new Button(_assets->cube, m_playMat, callbackPlay, PLAY_BUTTON);
    buttonPlay->m_entity->pMaterial->color = CPU_GREEN;
    buttonPlay->Place(0.0f, 10.0f, 20.0f);
    m_buttons.push_back(buttonPlay);

    std::function<void()> callbackResume = []()
        {
            App::GetInstance().enterCollect();
        };
    Button* buttonResume = new Button(_assets->cube, m_resumeMat, callbackResume, RESUME_BUTTON);
    buttonResume->Place(0.0f, 7.5f, 20.0f);
    m_buttons.push_back(buttonResume);
    DisableButton(RESUME_BUTTON);

    std::function<void()> callbackQuit = []()
        {
            cpuEngine.Quit();
        };
    Button* buttonQuit = new Button(_assets->cube, m_quitMat, callbackQuit, QUIT_BUTTON);
    buttonQuit->m_entity->pMaterial->color = CPU_RED;
    buttonQuit->Place(0.0f, 5.0f, 20.0f);
    m_buttons.push_back(buttonQuit);

    Button* buttonScore = new Button(_assets->cube, m_quitMat, []() {}, SCORE_UI);
    buttonScore->Place(0.0f, 5.0f, 20.0f);
    m_buttons.push_back(buttonScore);
    DisableButton(SCORE_UI);

    Button* buttonLevel = new Button(_assets->cube, m_quitMat, []() {}, LEVEL_UI);
    buttonLevel->Place(0.0f, 5.0f, 20.0f);
    m_buttons.push_back(buttonLevel);
    DisableButton(LEVEL_UI);
}

void Ui::DisableButton(int _id)
{
    m_buttons[_id]->m_isEnabled = false;
    m_buttons[_id]->m_entity->visible = false;
}

void Ui::EnableButton(int _id)
{
    m_buttons[_id]->m_isEnabled = true;
    m_buttons[_id]->m_entity->visible = true;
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
        if (button->m_isEnabled == false)
            continue;

        if (button->GetId() == SCORE_UI)
        {

        }

        if (button->GetId() == LEVEL_UI)
        {

        }

        button->Update(cursorPos.x, cursorPos.y);

        if (click == false) continue;

        if (e == button->m_entity) {
            button->onClick();
        }
    }
}
