#include "miniMapMouseControl.cpp"
//=>miniMapDraw

int iter = 0;

void GameField::offsetControl()
{
    int mx = mouse.x;
    int my = mouse.y;
    int maxOffsetX = this->width - this->centerX * 2;
    int maxOffsetY = this->height - this->centerY * 2;

    if (mx <= 0 && this->offsetX > 0)
    {
        this->offsetX -= this->offsetStep;
    }
    else if (mx >= ctx.SCREEN_WIDTH - 1)
    {
        this->offsetX += this->offsetStep;
    }

    if (my <= 0)
    {
        this->offsetY -= this->offsetStep;
    }
    else if (my >= ctx.SCREEN_HEIGHT - 1)
    {
        this->offsetY += this->offsetStep;
    }

    if (this->offsetX < 0)
    {
        this->offsetX = 0;
    }
    if (this->offsetX > maxOffsetX)
    {
        this->offsetX = maxOffsetX;
    }

    if (this->offsetY < 0)
    {
        this->offsetY = 0;
    }
    if (this->offsetY > maxOffsetY)
    {
        this->offsetY = maxOffsetY;
    }

    this->drawOffsetX = this->x + this->offsetX + this->centerX;
    this->drawOffsetY = this->y + this->offsetY + this->centerY;

    int offsetIndexX = (this->drawOffsetX) / this->cellSize;
    int offsetIndexY = (this->drawOffsetY - this->y) / this->cellSize;

    this->drawCell = this->field.getItem(offsetIndexY).getItem(offsetIndexX);
    this->drawDeltaX = this->x - this->offsetX;
    this->drawDeltaY = this->y - this->offsetY;

    ////////////////////////////////////////////////////////////////////////////////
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

    ////////////////////////////////////////////////////////////////// => VREMENNO DEBUG !!!!
    // if (clickRight)
    // {
    //     int cx = x - drawDeltaX;
    //     int cy = y - drawDeltaY;
    //     int xIndex = cx / this->cellSize;
    //     int yIndex = cy / this->cellSize;
    //     if (xIndex < this->gabarit && yIndex < this->gabarit)
    //     {
    //         Cell *tc = this->field.getItemPtr(yIndex)->getItem(xIndex);
    //         if (this->focusUnit)
    //         {
    //             this->focusUnit->orderOnWay.go(tc, 0
    //                                            // , true
    //             );
    //             this->focusUnit->isActive = true;
    //            // this->focusUnit->iNeedFreeWay = true;

    //             // this->focusUnit->specialFreeGo = true;
    //             // console.log("CLICK  = " + to_string(this->focusUnit->orderOnWay.cell->persNum) + " !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
    //         }
    //         //this->focusClaster = nullptr;
    //         // if (tc->groundUnit && tc->groundUnit->name == "tree") {
    //         //     this->savePushOnTrups(tc->groundUnit);
    //         //     // Unit *hz = this->field.getItemLnk(tc->ver).getItem(tc->hor + 6)->groundUnit;
    //         //     // if (hz) {
    //         //     //     this->savePushOnTrups(hz);
    //         //     // }
    //         // }
    //     }
    // }

    // if (clickLeft)
    // {
    //     int cx = x - drawDeltaX;
    //     int cy = y - drawDeltaY;
    //     int xIndex = cx / this->cellSize;
    //     int yIndex = cy / this->cellSize;
    //     if (xIndex < this->gabarit && yIndex < this->gabarit && x < 721)
    //     {
    //         Cell *tc = this->field.getItemPtr(yIndex)->getItem(xIndex);
    //         if (tc->groundUnit
    //           //  && tc->groundUnit->type == "life"
    //         )
    //         {
    //             if (this->focusUnit)
    //             {
    //                 this->focusUnit->focus = false;
    //             }
    //             tc->groundUnit->focus = true;
    //             this->focusUnit = tc->groundUnit;
    //            // console.log("prof = " + this->focusUnit->profession + " n = " + to_string(this->focusUnit->persNum));
    //             // if (focusUnit->type == "life") {
    //             //     console.clear();
    //             // }
    //              if (this->focusUnit->canStandStill)
    //              {
    //                // this->focusUnit->takeDamage(100);
    //               // this->focusUnit->startUpdate = true;
    //               // this->focusUnit->isActive = true;
    //              }
    //            // console.log(this->focusUnit->profession);
    //         }
    //         else
    //         {
    //             if (this->focusUnit)
    //             {
    //                 this->focusUnit->focus = false;
    //             }
    //             this->focusUnit = nullptr;

    //             Unit *u = new TownHall;
    //             u->fraction = this->game->fractions.getItem(0);
    //             bool ok = u->get4x4myCells(tc);
    //             if (ok)
    //             {
    //                 console.log("ok");
    //                 u->create(tc, true, true);
    //             }
    //             else
    //             {
    //                 delete u;
    //                 u = nullptr;
    //                 console.log("bad station");
    //             }

    //             // delete u;
    //             // u = nullptr;

    //              // Unit *boo = new TowerBoo;
    //             //  boo->create(cx, cy, 200, 200, nullptr, tc);

    //         }

    //         if (!this->focusUnit && !tc->groundUnit) {
    //              this->focusClaster = tc->claster;
    //             // console.log("claster zones.length = ", this->focusClaster->zones.length);
    //             // this->focusClaster->zones.forEach([this](Zone *z){
    //             //     console.log("claster zone.cells.length = ", z->cells.length);
    //             // });
    //             // console.log("-------------------------------------------------------");
    //         }

    //     }
    // }
}