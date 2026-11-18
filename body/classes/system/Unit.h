#include "Th.h"
//=>system out

struct BlockedData
{
  bool isBlocked = false;
  char type = 'f';
};

struct Td_xploredData
{
  double explored = 0;
};

class Unit
{
public:
  Unit() {};
  virtual ~Unit() {};

  Cell *cell = nullptr;
  Cell *prevCell = nullptr;
  bool focus = false;
  virtual bool create(Cell *c, bool isComplite = false, bool isNew = false) {return true;};
  virtual bool create(int x, int y, double width, double height, Unit *father, Cell *c = nullptr) {return true;};

  virtual void getContactCells();
  virtual void draw() {};
  virtual void drawTrup() { console.log("drawTrup"); };
  virtual bool get2x2myCells(Cell *cell);
  virtual bool get3x3myCells(Cell *cell);
  virtual bool get4x4myCells(Cell *cell);
  virtual void getContactAndExitCells(Cell *cell, Cell *exitCell, Cell *centerCell);
  virtual void getWellComeCells();
  virtual void startedCheckAroundCells(ThData *th) {};

  virtual void orderOnWayControl() {};
  virtual void goWayAnimation() {};
  virtual void inFightAnimation() {};
  virtual void goWay() {};
  virtual bool isNextCellFreeToGoWay(Cell *nextCell) { return false; };
  virtual bool isNeedHoldGoWay() { return false; };
  virtual bool isGetTarget() { return false; };
  virtual bool isTargetObjValide() { return false; };
  //  virtual bool isBlockedd(Unit *unit) { return false; };
  // virtual bool isBlockedd_full(Unit *unit) { return false; };
  virtual BlockedData blockedCheck(Unit *unit)
  {
    BlockedData bd;
    return bd;
  };
  virtual void iAmHere() {};
  virtual void iSeeYou(Unit *unit) {};

  virtual void wellCome(Unit *peon) {};
  virtual void activeProg() {};
  virtual void getTrees() {};
  virtual void getShahts() {};
  virtual bool isActiveCheck() { return false; };

  virtual void getDeltasXY(Cell *nextCell) {};
  virtual void getConor(Cell *nextCell) {};

  virtual MinData getPeonOutCell()
  {
    return {
      index : 0,
      min : 0.0,
      i : 0,
      k : 0,
      cell : nullptr
    };
  };
  virtual MinData getPeonExtrimeOutCell() { return {
    index : 0,
    min : 0.0,
    i : 0,
    k : 0,
    cell : nullptr
  }; };

  virtual void selectGetTargetLambda() {};
  virtual bool basicActionCheck() { return false; };
  virtual void getCurrentTarget() {};
  virtual void getHandTarget(Cell *cell) {};
  virtual void getCurrentTargetCell() {};
  virtual void stendOnCell() {};
  virtual void stendOnCellWait() {};
  virtual void selectAnAction() {};
  virtual void fightControl() {};
  virtual void createInside(Cell *c, bool isNew = false) {};
  virtual Unit *getAnyTree() { return nullptr; };
  virtual Unit *getAnyShaht() { return nullptr; };
  virtual Unit *getTreeNear() { return nullptr; };
  virtual Unit *getBaseForUnloading() { return nullptr; };
  virtual Unit *getBaseForUnloadingGold() { return nullptr; };
  virtual void preDraw() {};
  virtual void updateCurrentTarget() {};
  virtual void takeDamage(int damage) {};
  virtual void takeDamageByPeon(int damage) {};
  virtual void trupCreate() {};

  virtual void standOnCell() {};
  virtual void stressControl() {};
  virtual void targetObjControl() {};

  bool checkStateNeed = false;
  bool stopCreateUnit = false;
  bool fastDead = false;
  bool readyToHardDelete = false;
  bool readyToLightDelete = false;
  Uint64 timeOfDeath = 0;

  int deleteTimer = 50;
  int maxDeleteTimer = 0;

  bool isValidBuildStation = false;

  Array<Cell *> myCells;
  Array<Cell *> notValidMyCells;
  Array<Cell *> contactCells;
  Array<Cell *> exitCells;
  // Array<Unit *> clients;
  //  Array<Unit *> outClients;
  Array<MinData> wellComeCells;
  // Array<Unit *> potentialClients;
  Array<Cell *> potentialWay;
  Array<Cell *> way;
  Array<Unit *> orderedTrees;
  Array<Unit *> orderedShahts;
  // Array<Unit *> potentialClients;
  Cell *myDoorCell = nullptr;

  Array<Unit *> potentialClients;
  Array<Unit *> clients;
  Array<Unit *> outClients;

  string name = "tree";
  string type = "building";
  Color mapColor = {R : 0, G : 150, B : 0};

  int randX = intRand(0, 15);
  int randXVec = intRand(0, 2);
  int randY = intRand(0, 15);
  int randYVec = intRand(0, 2);
  double x = randXVec = 0;
  double y = randYVec = 0;

  double saveX2 = 0;

  double conor = 0;
  double saveX = 0;
  double drawIndexY = 0;
  int hp = 50;
  int hpMax = 0;
  bool isComplite = false;
  int level = 0;

  /////////////////////////// => anim
  float animGabX = 0;
  float animGabY = 0;
  float animStepX = 0;
  float animStepY = 0;
  float animCorrectionX = 0;
  float animCorrectionY = 0;
  float animX = 0;
  float animY = 0;
  float animTakt = 0;
  double drawGabaritX = 0;
  double drawGabaritY = 0;
  float centerDrawX = 0;
  float centerDrawY = 0;


  float animGabX_2 = 0;
  float animGabY_2 = 0;
  float animStepX_2 = 0;
  float animStepY_2 = 0;
  float animCorrectionX_2 = 0;
  float animCorrectionY_2 = 0;
  float animX_2 = 0;
  float animY_2 = 0;
  float animTakt_2 = 0;
  double drawGabaritX_2 = 0;
  double drawGabaritY_2 = 0;
  /////////////////////////// <= anim
    int bufferIndex = 0;
  Image *image = nullptr;
  Image *image2 = nullptr;

  GameField *gf = nullptr;
  Game *game = nullptr;
  Fraction *fraction = nullptr;
  bool isAddOnDraw = false;
  bool isAddOnDrawTrup = false;
  int alpha = 255;
  int getGabX = 0;
  int getGabY = 0;
  int gold = 0;
  int wood = 0;
  bool inSave = false;
  double animMashtab = 1;
  bool isActive = false;
  bool needResetAround = false;
  int animTimer = 0;
  bool isGetMyCell = true;
  // bool inFight = false;
  Unit *fightTarget = nullptr;
  int createTimer = 0;
  int persNum = 0;
  string profession = "";
  int inOutTimer = 0;
  int inOutCount = 0;
  double inOutMashtabCount = 0;
  double inOutMashtabMin = 0.456000;
  double startAnimMashtab = 0.456000;

  double wayDeltaX = 0;
  double wayDeltaY = 0;
  int outHoldTimer = 0;
  int updateTicker = 0;
  int updateCompliteTick = 0;
  bool startUpdate = false;
  

  double speedTale = 0;
  int wayTakts = 0;
  // int holdWayCount = 0;
  int wayIndex = 0;
  bool isPotentialWayComplite = true;
  bool isIgetMyTarget = false;
  bool iNeedFreeWay = false;
  Order orderOnWay = Order(this);
  TargetData targetData;
  // Cell *targetCell = nullptr;
  // Cell *preTargetCell = nullptr;
  Unit *lesorub = nullptr;
  int bornCount = 0;
  int inFightTimer = 0;
  int stress = 0;
  bool isWarrior = false;
  bool thSpin = true;
  bool isDelete = false;
  Cell *flipCell = nullptr;
  Cell *nextCell = nullptr;
  Unit *badNCU = nullptr;

  function<bool(Cell *c)> isOnGetPotentialWayGetTarget = [](Cell *c)
  { return false; };

  function<bool(Cell *c, int iter)> isNewCellOnGetWayValide = [](Cell *c, int iter)
  { return false; };

  function<bool(Cell *c)> isGetTargetLambda = [](Cell *c)
  { return false; };

  int needHolTimer = 0;
  int needHoldTimerMax = 500;

  virtual bool crox() { return false; };

  // RefactorWayData rwd;
  void getRefactorCell();
  BlockedData blockedData;
  // bool isBlocked = false;
  // bool metka = false;

  virtual void stepToTheSide() {};
  int personalCaseDeep = 0;
  bool frashWayCheckNeed = false;
  ThData *thd = nullptr;
  // Unit *targetUnit = nullptr;
  Cell *freeCell = nullptr;
  ////////////////////////// => debug
  // bool freeSpetial = false;
  int freeGoWayTimer = 0;
  bool isIexplored = false;
  bool isLoopNextCellUnit = false;
  // bool deepMetka = false;
  // Cell *tt = nullptr;
  // Unit *valU = nullptr;
  // bool specialFreeGo = false;
  bool canGiveMeal = false;
  bool canGiveTree = false;
  bool canGiveGold = false;
  bool canTakeWood = false;
  bool canTakeGold = false;
  bool canBuild = false;
  bool canFight = false;
  bool canDestroyFly = false;
  bool canGuard = false;
  bool canDestroyTowers = false;
  bool canCreateBuilders = false;
  bool canCreateFighters = false;
  bool canOgre = false;
  bool canStandStill = false;
  bool canMove = false;

  bool onWood = false;

  bool inBufer = false;

  ////////////////////////// <= debug

  virtual void checkNextMagistralCell() {};
  bool isBlockedBuilding(Unit *u, ThData *td);

  Array<Td_xploredData> thwd;
  mutex potentialClientsMT;
};
