#include "checkOneFieldClick.cpp"
//=>out

void GameField::checkZoneFieldClick()
{
    this->zc.clear();
    int startVer = this->fieldClick->firstY / this->cellSize;
    int startHor = this->fieldClick->firstX / this->cellSize;
    int finishVer = 1 + this->fieldClick->secY / this->cellSize;
    int finishHor = 1 + this->fieldClick->secX / this->cellSize;

    finishHor = finishHor >= this->gabarit ? this->gabarit : finishHor;

    for (int ver = startVer; ver < finishVer; ver++)
    {
        Array<Cell *> &line = this->field.getItemLnk(ver);
        for (int hor = startHor; hor < finishHor; hor++)
        {
            Cell *cell = line.getItem(hor);
            this->zc.push(cell);
        }
    }
}