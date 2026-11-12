#pragma once
#include "Button.h"
#include "GameAssets.h"
#include <vector>

#define PLAY_BUTTON    0
#define RESUME_BUTTON  1
#define QUIT_BUTTON    2
#define SCORE_UI       3
#define LEVEL_UI       4

class GameAssets;

class Ui
{
private:
    std::vector<Button*> m_buttons;

    cpu_font m_font;
    cpu_texture m_playText;
    cpu_texture m_quitText;
    cpu_texture m_resumeText;
    cpu_material m_playMat;
    cpu_material m_quitMat;
    cpu_material m_resumeMat;

    cpu_texture m_scoreText;
    cpu_texture m_levelText;
    cpu_material m_scoreMat;
    cpu_material m_levelMat;
    int m_shownScore = -1;
    int m_shownLevel = -1;

    void placeOnScreen(Button* _button, int _row);

public:
    Ui() {}

    void init(GameAssets* _assets);

    void DisableButton(int _id);
    void EnableButton(int _id);
    void Update();
    void UpdateHud(int _score, int _level);

};

