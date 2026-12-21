#include "fieldClickControl.cpp"
//=>checkZoneFieldClick

void GameField::checkOneFieldClick()
{

    Unit *prev = nullptr;
    Unit *fcgu = this->fieldClick->cell->groundUnit;
    Unit *fcfu = this->fieldClick->cell->flyUnit;
    Array<Unit *> units;

    Unit *valideGU = fcgu && ((fcgu->fraction && fcgu->fraction->control) || fcgu->canGiveGold) ? fcgu : nullptr;
    Unit *valideFU = fcfu && fcfu->fraction && fcfu->fraction->control ? fcfu : nullptr;

    this->fieldClick->cell->aroundCells.forEach([this, &units](Cell *ac)
                                                {
                                                    Unit *cgu = ac->groundUnit;
                                                    Unit *cfu = ac->flyUnit;

                                                    if (cgu &&
                                                        cgu->prevCell == this->fieldClick->cell &&
                                                        cgu->fraction &&
                                                        cgu->fraction->control)
                                                    {
                                                        units.push(cgu);
                                                    }

                                                    if (cfu &&
                                                        cfu->prevCell == this->fieldClick->cell &&
                                                        cfu->fraction &&
                                                        cfu->fraction->control)
                                                    {
                                                        units.push(cfu);
                                                    } });
    if (valideGU)
    {
        units.push(valideGU);
    }

    if (valideFU)
    {
        units.push(valideFU);
    }

    
   console.log(units.length);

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