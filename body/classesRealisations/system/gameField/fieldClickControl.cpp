#include "addToTrupsOnDelete.cpp"
//=>checkOneFieldClick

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

    double cx = x - drawDeltaX;
    double cy = y - drawDeltaY;

    if (clickLeft &&
        x < this->screenWidth &&
        y > this->y)
    {
        int xIndex = cx / this->cellSize;
        int yIndex = cy / this->cellSize;
        Cell *tc = this->field.getItemPtr(yIndex)->getItem(xIndex);
        this->fieldClick = new FieldClick(cx, cy);
        this->fieldClick->cell = tc;
        this->checkOneFieldClick();
    }
    else if (clickLeftUp)
    {

        if (this->fieldClick &&
            this->fieldClick->isZone)
        {
            this->checkZoneFieldClick();
            delete this->fieldClick;
            this->fieldClick = nullptr;
            console.log("check zone");
        }
        else if (this->prevFieldClick &&
                 this->prevFieldClick->unit &&
                 this->prevFieldClick->prevTiks <= this->prevFieldClick->time &&
                 this->fieldClick->tiks <= 3 &&
                 this->prevFieldClick->cell == this->fieldClick->cell)
        {
            this->fieldClick->isDoubleClick = true;
            console.log("double click !!!");
        }

        if (this->prevFieldClick)
        {
            delete this->prevFieldClick;
            //  console.log("delete");
        }
        this->prevFieldClick = this->fieldClick;

        if (this->prevFieldClick &&
            this->prevFieldClick->isQuickUnit)
            {
                this->prevFieldClick->prevTiks = this->prevFieldClick->time + 1;
            }

        // if (this->prevFieldClick && ///   QUICK HERE !!!!!!!!!!!
        //     this->prevFieldClick->cell->groundUnit &&
        //     ((this->prevFieldClick->cell->groundUnit->canStandStill &&
        //       this->prevFieldClick->cell->groundUnit->fraction &&
        //       this->prevFieldClick->cell->groundUnit->fraction->control) ||
        //      this->prevFieldClick->cell->groundUnit->canGiveGold))
        // {
        //     this->prevFieldClick->prevTiks = this->prevFieldClick->time + 1;
        //     console.log("quick");
        // }
    }

    if (this->fieldClick)
    {
        if (this->fieldClick->tiks <= this->fieldClick->time)
        {
            this->fieldClick->tiks++;
        }
        else if (this->fieldClick->tiks > this->fieldClick->time &&
                 this->fieldClick != this->prevFieldClick)
        {
            this->fieldClick->isZone = true;
            this->fieldClick->moveControl(cx, cy, this->y, this->screenWidth);
        }

        //  console.log(this->fieldClick->tiks);

        if (this->prevFieldClick &&
            this->prevFieldClick->unit &&
            this->prevFieldClick->prevTiks > this->prevFieldClick->time &&
            !this->fieldClick->isZoneCheckNeeded &&
            !this->fieldClick->isDoubleClick &&
            !this->fieldClick->isOneUnit &&
            this->fieldClick == this->prevFieldClick)
        {
            this->fieldClick->isOneUnit = true;
            // this->checkOneFieldClick();
             console.log("one unit");
        }
    }

    if (this->prevFieldClick &&
        this->prevFieldClick->prevTiks < this->prevFieldClick->time + 1)
    {
        this->prevFieldClick->prevTiks++;
    }
}