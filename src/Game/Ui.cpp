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

    m_font.Create(64);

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

    m_scoreMat.pTexture = &m_scoreText;
    m_levelMat.pTexture = &m_levelText;

    Button* buttonScore = new Button(_assets->cube, m_scoreMat, []() {}, SCORE_UI);
    buttonScore->m_entity->depth = CPU_DEPTH_WRITE;
    m_buttons.push_back(buttonScore);
    DisableButton(SCORE_UI);

    Button* buttonLevel = new Button(_assets->cube, m_levelMat, []() {}, LEVEL_UI);
    buttonLevel->m_entity->depth = CPU_DEPTH_WRITE;
    m_buttons.push_back(buttonLevel);
    DisableButton(LEVEL_UI);

    TextureUtils::createTextureWithText(&m_playAgainText, &m_font, " Play again ");
    m_playAgainMat.pTexture = &m_playAgainText;
    m_playAgainMat.color = CPU_GREEN;
    m_gameOverMat.pTexture = &m_gameOverText;

    std::function<void()> callbackPlayAgain = []()
        {
            App::GetInstance().restart();
            App::GetInstance().enterCollect();
        };
    Button* buttonPlayAgain = new Button(_assets->cube, m_playAgainMat, callbackPlayAgain, PLAY_AGAIN_BUTTON);
    buttonPlayAgain->Place(0.0f, 7.5f, 20.0f);
    m_buttons.push_back(buttonPlayAgain);
    DisableButton(PLAY_AGAIN_BUTTON);

    Button* gameOverInfo = new Button(_assets->cube, m_gameOverMat, []() {}, GAME_OVER_INFO);
    gameOverInfo->m_entity->transform.sca.y = 2.0f;
    gameOverInfo->Place(0.0f, 10.5f, 20.0f);
    m_buttons.push_back(gameOverInfo);
    DisableButton(GAME_OVER_INFO);

    UpdateHud(0, 1);
}

void Ui::ShowGameOver(int _score, int _level)
{
    char text[64];
    snprintf(text, sizeof(text), "   Perdu !   \n Score : %d \n Niveau : %d ", _score, _level);
    TextureUtils::createTextureWithText(&m_gameOverText, &m_font, text, CPU_TEXT_CENTER);
    TextureUtils::fillBackground(&m_gameOverText, 40, 50, 110);

    DisableButton(SCORE_UI);
    DisableButton(LEVEL_UI);
    EnableButton(GAME_OVER_INFO);
    EnableButton(PLAY_AGAIN_BUTTON);
    EnableButton(QUIT_BUTTON);
}

void Ui::HideGameOver()
{
    DisableButton(GAME_OVER_INFO);
    DisableButton(PLAY_AGAIN_BUTTON);
}

void Ui::DisableButton(int _id)
{
    m_buttons[_id]->m_isEnabled = false;
    m_buttons[_id]->m_entity->visible = false;
    m_buttons[_id]->m_entity->active = false;
}

void Ui::EnableButton(int _id)
{
    m_buttons[_id]->m_isEnabled = true;
    m_buttons[_id]->m_entity->visible = true;
    m_buttons[_id]->m_entity->active = true;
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

        if (button->GetId() == SCORE_UI || button->GetId() == LEVEL_UI)
            continue;

        button->Update(cursorPos.x, cursorPos.y);

        if (click == false)
            continue;

        if (e == button->m_entity)
        {
            button->onClick();
        }
    }
}

void Ui::UpdateHud(int _score, int _level)
{
    char text[32];

    if (_score != m_shownScore)
    {
        snprintf(text, sizeof(text), " Score : %-4d ", _score);
        TextureUtils::createTextureWithText(&m_scoreText, &m_font, text);
        TextureUtils::fillBackground(&m_scoreText, 40, 50, 110);
        m_shownScore = _score;
    }

    if (_level != m_shownLevel)
    {
        snprintf(text, sizeof(text), " Niveau : %-3d ", _level);
        TextureUtils::createTextureWithText(&m_levelText, &m_font, text);
        TextureUtils::fillBackground(&m_levelText, 110, 40, 80);
        m_shownLevel = _level;
    }

    placeOnScreen(m_buttons[SCORE_UI], 0);
    placeOnScreen(m_buttons[LEVEL_UI], 1);
}

void Ui::placeOnScreen(Button* _button, int _row)
{
    cpu_camera* cam = cpuEngine.GetCamera();
    cpu_transform& t = _button->m_entity->transform;

    const float dist = 1.0f;
    float viewH = 2.0f * dist * tanf(cam->fov * 0.5f);
    float viewW = viewH * cam->aspectRatio;

    float h = viewH * 0.05f;
    float w = h * 8.0f;
    float margin = viewH * 0.02f;

    float right = -viewW * 0.5f + margin + w * 0.5f;
    float up = viewH * 0.5f - margin - h * 0.5f - _row * (h + margin);

    XMFLOAT3& p = cam->transform.pos;
    XMFLOAT3& d = cam->transform.dir;
    XMFLOAT3& r = cam->transform.right;
    XMFLOAT3& u = cam->transform.up;

    XMFLOAT2 cursor;
    cpuEngine.GetCursor(cursor);
    float cursorX = cursor.x / cpuDevice.GetWidth() * 2.0f - 1.0f;
    float cursorY = 1.0f - cursor.y / cpuDevice.GetHeight() * 2.0f;
    float buttonX = right / (viewW * 0.5f);
    float buttonY = up / (viewH * 0.5f);

    const float tilt = 0.12f;
    t.SetRotation(cam->transform);
    t.AddYPR(-(cursorX - buttonX) * tilt, (cursorY - buttonY) * tilt, 0.0f);
    t.sca = {w, h, h * 0.1f};
    t.SetPosition(p.x + d.x * dist + r.x * right + u.x * up,
                  p.y + d.y * dist + r.y * right + u.y * up,
                  p.z + d.z * dist + r.z * right + u.z * up);
    t.ResetFlags();
    cam->transform.ResetFlags();
}
