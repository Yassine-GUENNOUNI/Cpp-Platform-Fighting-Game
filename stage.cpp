#include "stage.h"

void stage::DisplayStage(){
    fillRect(xmoins,ymoins,(xplus-xmoins),(yplus-ymoins),colorStage);
}
void stage::DisplayBackground(){
    fillRect(0,0,width,height,colorBackground);
}
