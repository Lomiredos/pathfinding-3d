#pragma once
#include "Button.h"
#include <vector>

#define PLAY_BUTTON    0
#define RESUME_BUTTON  1
#define QUIT_BUTTON    2
#define SCORE_UI       3
#define LEVEL_UI       4


class Ui
{
private:
    std::vector<Button*> m_buttons;

public:
    Ui();

    void DisableButton(int _id);
    void EnableButton(int _id);
    void Update();

};

