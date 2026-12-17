#include "fieldClickControl.cpp"
//=>checkZoneFieldClick

void GameField::checkOneFieldClick()
{

    double mx = mouse.x;
    double my = mouse.y;

    double cx = mx - drawDeltaX;
    double cy = my - drawDeltaY;
    double xIndex = cx / this->cellSize;
    double yIndex = cy / this->cellSize;
    
    Unit *prev = nullptr;
    Unit *act = nullptr;

    this->tc = this->field.getItemPtr(yIndex)->getItem(xIndex);




}