#pragma once
#include "Button.h"
#include <vector>


class Ui
{
private:
    std::vector<Button*> m_buttons;

    
public:
    Ui();

    void Update();


};

