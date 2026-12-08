#include "in.h"

// => Mouse.cpp



class Mouse
{
   public:
   double x;
   double y;
   bool leftKey = false;
   bool rightKey = false;
   bool midKey = false;
   void move(double x, double y);
   void pressKey(int keyCode);
   void upKey(int keyCode);

   /////

   bool leftKeyDown = false;
   bool leftKeyUp = false;
   bool midKeyDown = false;
   bool midKeyUp = false;
   bool rightKeyDown = false;
   bool rightKeyUp = false;
   bool isMove = false;

   bool listen = false;

   void keyDown(int keyCode);
   void keyUp(int keyCode);

   void defaultKeys();


};