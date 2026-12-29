#pragma once
#include <Imagine/Graphics.h>
using namespace Imagine;
#include "vector.h"

class stage{
public :
    double xmoins,xplus,ymoins,yplus;
    Color colorStage;
    Color colorBackground;
    void DisplayStage();
    void DisplayBackground();
};

