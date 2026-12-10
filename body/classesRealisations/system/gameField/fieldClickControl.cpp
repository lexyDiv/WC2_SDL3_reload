#include "addToTrupsOnDelete.cpp"
//=>out

void GameField::fieldClickControl()
{
    bool clickLeft = mouse.leftKeyDown;
    bool clickLeftUp = mouse.leftKeyUp;
    bool clickRight = mouse.rightKeyDown;
    bool clickRightUp = mouse.rightKeyUp;

    double x = mouse.x;
    double y = mouse.y;

    // float drawDeltaX = this->drawDeltaX;
    // float drawDeltaY = this->drawDeltaY;

    if (clickLeft &&
        x < this->screenWidth &&
        y > this->y)
    {

        double cx = x - drawDeltaX;
        double cy = y - drawDeltaY;
        int xIndex = cx / this->cellSize;
        int yIndex = cy / this->cellSize;
        Cell *tc = this->field.getItemPtr(yIndex)->getItem(xIndex);
        this->fieldClick = new FieldClick(cx, cy);
        this->fieldClick->cell = tc;
    }
    else if (clickLeftUp && this->fieldClick)
    {
        if (this->prevFieldClick)
        {
            if (this->prevFieldClick->tiks <= 5 &&
                this->fieldClick->tiks <= 3 &&
                this->prevFieldClick->cell == this->fieldClick->cell)
            {
                console.log("double click !!!");
            }
            delete this->prevFieldClick;
            this->prevFieldClick = nullptr;
        }
        this->prevFieldClick = this->fieldClick;
    }

    if (this->fieldClick &&
        this->fieldClick->tiks < this->fieldClick->time)
    {
        this->fieldClick->tiks++;
    }
}