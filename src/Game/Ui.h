#pragma once
#include "Button.h"
#include <vector>

#define PLAY_BUTTON    0
#define RESUME_BUTTON  1
#define QUIT_BUTTON    2


class Ui
{
private:
    std::vector<Button*> m_buttons;
    std::vector<Button*> m_UiElements;

public:
    Ui();

    void DisableButton(int _id);
    void EnableButton(int _id);
    void Update();

};

