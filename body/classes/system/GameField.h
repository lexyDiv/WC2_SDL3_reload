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
   // void fieldClick();
    void fieldClickRight();
    void getPathes(string *path, int type);
    void createClasters();

    double getMinCellsDis(Cell *cell, Cell *cell2);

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
    //void addToTraces(Trace *trace);
    void activeShahtsControl();

    Image *miniMap = nullptr;
    Cell *drawCell = nullptr;
    string path;
    int type;
    int miniMapUpdateVer = 0;
    float gabarit = 0;
    float screenWidth = 720;
    float screenHeight = 720;
    double cellSize = this->screenHeight / 15;
    Delta delta = {deltaX : cellSize, deltaY : cellSize};
    double degDis = getDis(delta); // 67.882251;
    float x = 0;
    float y = 48;
    float centerX = this->screenWidth / 2;  //+ this->x;
    float centerY = this->screenHeight / 2; //+ this->y;
    float offsetX = 0;
    float offsetY = 0;
    float drawDeltaX = 0;
    float drawDeltaY = 0;
    float drawOffsetX = 0;
    float drawOffsetY = 0;
    float width = 0;
    float height = 0;
    float offsetStep = 20;
    bool init = false;

    double createCount = 0.0;
    ////////////////////////////// => miniMap
    float miniMapX = 732;
    float miniMapY = 5;
    float miniMapGab = 200;
    float miniMapClickX = 0;
    float miniMapClickY = 0;
    bool miniMapClick = false;
    float miniMapWinGab = 0;
    float mcs = 0.0f;
    double dx = 0;
    double dy = 0;
    //////////////////////////// <= miniMap

    ///////////////// => fieldClick
   // bool isFieldClickHold = false;
    //////////////// <= fieldClick

    FieldClick *fieldClick = nullptr;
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

struct FieldClick
{
    Point clickPoint;
    bool isFieldClickHold = false;
    int time = 10;
    bool up = false;
    float firstX, firstY, secX, secY, gabX, gabY;
    void moveControl(int cursorX, int cursorY)
    {

        float X = this->clickPoint.x;
        float Y = this->clickPoint.y;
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
        this->gabX = this->secX - this->firstX;
        this->gabY = this->secY - this->firstY;
    };
};