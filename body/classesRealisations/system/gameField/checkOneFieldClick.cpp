#include "fieldClickControl.cpp"
//=>checkZoneFieldClick

void GameField::checkOneFieldClick()
{

    Unit *prev = nullptr;
    Unit *fcgu = this->fieldClick->cell->groundUnit;
    Unit *fcfu = this->fieldClick->cell->flyUnit;
    Array<Unit *> units;
    Array<MinData> dists;

    Unit *valideGU = fcgu && ((fcgu->fraction && fcgu->fraction->control) || fcgu->canGiveGold) ? fcgu : nullptr;
    Unit *valideFU = fcfu && fcfu->fraction && fcfu->fraction->control ? fcfu : nullptr;

    this->fieldClick->cell->aroundCells.forEach([this, &units](Cell *ac)
                                                {
                                                    Unit *cgu = ac->groundUnit;

                                                    if (cgu &&
                                                        cgu->prevCell == this->fieldClick->cell &&
                                                        cgu->fraction &&
                                                        cgu->fraction->control)
                                                    {
                                                        units.push(cgu);
                                                    } });
    if (valideGU)
    {
        units.push(valideGU);
    }

    if (valideFU)
    {
        units.push(valideFU);
    }

    units.forEach([this, &dists](Unit *u)
                  {
        PointF center = { x: u->x + drawDeltaX - u->animCorrectionX + u->drawGabaritX / 2, 
                         y: u->y + drawDeltaY - u->animCorrectionY + u->drawGabaritY / 2 };

        PointF click = { x: this->fieldClick->firstX, 
                        y: this->fieldClick->firstY};  
                        
        Delta delta = getDeltas(&center, &click);
        
        double dis = getDis(&delta);
        
        MinData data;
        data.dis = dis;
        data.unit = u;
        dists.push(data); });

        dists.sort([](MinData &a, MinData &b){
            return a.dis < b.dis;
        });

        if (units.length)
        {
           Unit *fu = dists.getItem(0).unit;
           if (fu->canStandStill || fu->canGiveGold)
           {
               this->fieldClick->isQuickUnit = true;
               this->fieldClick->unit = fu;
           }
           else
           {
               this->fieldClick->unit = fu;
           }
        }

  

    // if (
    //     valideGU &&
    //     (valideGU->canStandStill ||
    //      valideGU->canGiveGold))
    // {
    //     this->fieldClick->unit = valideGU;
    //     this->fieldClick->isQuickUnit = true;
    // }
    // else
    // {
    //     this->fieldClick->cell->aroundCells.forEach([this, &prev](Cell *c)
    //                                                 {
    //         Unit *unit = c->groundUnit;
    //         if (unit->fraction &&
    //             unit->fraction->control &&
    //             unit->prevCell == this->fieldClick->cell)
    //             {
    //                 prev = unit;

    //             } });
    // }
}