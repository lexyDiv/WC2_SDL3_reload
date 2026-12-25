#include "Game.h"
//=>menu.h

class GameField
{
public:
    int fieldMidIndex = 0;

    GameField() {};
    ~GameField();
    Unit *focusUnit = nullptr;
    void create();
    void mapInit(Array<string> &array);
    void getFieldImage();
    void miniMapUpdate();
    void miniMapDraw();
    void cellsIteration(function<void(Cell *cell)> fn);
    void getAroundCells(int wing, bool selfCell, function<void(Cell *focusCell, Cell *cellToPush)> fn);
    void offsetControl();
    void miniMapMouseControl();
    void miniMapHoldLeftMouseKey();
    void getContinents();
    void getMaxAroundCellsDis();
    void getToOtherPlaneCellsNumber();
    void getToTreeCellLineNumber();
    void getCellImageCellDrawIndexCellUnitInit();
    void getVectorCells(Cell *cell);
    void fieldClickControl();
    void checkOneFieldClick();
    void checkZoneFieldClick();
    Array<Cell *> zc;
    void getPathes(string *path, int type);
    void createClasters();

    double getMinCellsDis(Cell *cell, Cell *cell2);

    Cell *tc = nullptr;

    Color getDefaultColor(char lit);

    // ProtoObjMenu* objMenu = nullptr;
    Game *game = nullptr;
    Array<Fraction *> fractions;

    Array<Array<Cell *>> field;

    Array<Plane *> planes;
    Array<string> goldData;
    Array<string> oilData;
    Array<Unit *> activeShahts;

    Array<Unit *> trupsOnDelete;

    void trupsControl();
    void addToTrupsOnDelete(Unit *unit);
    // void addToTraces(Trace *trace);
    void activeShahtsControl();

    Image *miniMap = nullptr;
    Cell *drawCell = nullptr;
    string path;
    int type;
    int miniMapUpdateVer = 0;
    double gabarit = 0;
    double screenWidth = 720;
    double screenHeight = 720;
    double cellSize = this->screenHeight / 15;
    Delta delta = {deltaX : cellSize, deltaY : cellSize};
    double degDis = getDis(delta); // 67.882251;
    double x = 0;
    double y = 48;
    double centerX = this->screenWidth / 2;  //+ this->x;
    double centerY = this->screenHeight / 2; //+ this->y;
    double offsetX = 0;
    double offsetY = 0;
    double drawDeltaX = 0;
    double drawDeltaY = 0;
    double drawOffsetX = 0;
    double drawOffsetY = 0;
    double width = 0;
    double height = 0;
    double offsetStep = 20;
    bool init = false;

    double createCount = 0.0;
    ////////////////////////////// => miniMap
    double miniMapX = 732;
    double miniMapY = 5;
    double miniMapGab = 200;
    double miniMapClickX = 0;
    double miniMapClickY = 0;
    bool miniMapClick = false;
    double miniMapWinGab = 0;
    double mcs = 0.0f;
    double dx = 0;
    double dy = 0;
    //////////////////////////// <= miniMap

    ///////////////// => fieldClick
    // bool isFieldClickHold = false;
    //////////////// <= fieldClick

    FieldClick *fieldClick = nullptr;
    FieldClick *prevFieldClick = nullptr;
    void savePushOnTrups(Unit *unit);
    ////////////////////////// => clasters
    Array<Array<Claster>> clasters;
    // Array<Zone *> zones;
    int clasterGabarit = 7;
    // mutex muteUpdateClasters;
    Array<Claster *> clastersOnUpdate;
    void addClasterOnUpdate(Claster *claster);
    void updateClasters();

    Claster *focusClaster = nullptr;

private:
};

class FieldClick
{
public:
    FieldClick(double x, double y)
    {
        this->firstX = x;
        this->firstY = y;
        this->clickPoint.x = x;
        this->clickPoint.y = y;
    };
    Point clickPoint;
    Cell *cell = nullptr;
    Unit *unit = nullptr;

    int tiks = 0;
    int prevTiks = 0;
    int time = 5;
    bool up = false;
    double firstX, firstY, secX, secY, gabX, gabY;
    bool isZone = false;
    bool isZoneCheckNeeded = false;
    bool isDoubleClick = false;
    bool isOneUnit = false;
    bool isQuickUnit = false;
    void moveControl(double cursorX, double cursorY, int minY, int maxX)
    {

        double x = mouse.x;
        double y = mouse.y;

        double X = this->clickPoint.x;
        double Y = this->clickPoint.y;
        if (X <= cursorX)
        {
            this->firstX = X;
            this->secX = cursorX;
        }
        else
        {
            this->firstX = cursorX;
            this->secX = X;
        }

        if (Y <= cursorY)
        {
            this->firstY = Y;
            this->secY = cursorY;
        }
        else
        {
            this->firstY = cursorY;
            this->secY = Y;
        }

        if (y < minY)
        {
            this->firstY = this->firstY + (minY - y);
        }

        if (x > maxX)
        {
            double delX = x - maxX;
            this->secX = this->secX - delX;
        }

        this->gabX = this->secX - this->firstX;
        this->gabY = this->secY - this->firstY;
    };
};