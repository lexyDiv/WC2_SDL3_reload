#include "create.cpp"
//=>preDraw

void Peon_peasant::draw()
{
  this->isAddOnDraw = false;
  if (this->cell)
  {
    this->preDraw();
    float drawDeltaX = this->gf->drawDeltaX;
    float drawDeltaY = this->gf->drawDeltaY;

    if (!this->inSave)
    {
      ctx.DrawImage(
          this->image,
          this->animX,
          this->animY,
          this->animGabX,
          this->animGabY,
          this->x + drawDeltaX - this->animCorrectionX, // 25
          this->y + drawDeltaY - this->animCorrectionY, // 25
          this->drawGabaritX, this->drawGabaritY);

          if (this->focus)
          {
            ctx.StrokeRect(this->cell->x + drawDeltaX, this->cell->y + drawDeltaY, this->cell->gabX, this->cell->gabY, "red");
          }
        
          // ctx.StrokeRect(this->cell->x + drawDeltaX, this->cell->y + drawDeltaY, this->cell->gabX, this->cell->gabY, "red");
          // ctx.StrokeRect(this->x + drawDeltaX - this->animCorrectionX, this->y + drawDeltaY - this->animCorrectionY, this->drawGabaritX, this->drawGabaritY, "violet");
          // ctx.FillRect(
          //   this->x + drawDeltaX - this->animCorrectionX + this->drawGabaritX / 2,
          //   this->y + drawDeltaY - this->animCorrectionY + this->drawGabaritY / 2, 
          //   3, 3, "black");

    }
    else
    {
      double gabX = 100 * this->animMashtab;
      double gabY = 100 * this->animMashtab;
      double cx = this->x + drawDeltaX - 25 + 50;
      double cy = this->y + drawDeltaY - 25 + 50;
      double dx = this->x + drawDeltaX - 25;
      double dy = this->y + drawDeltaY - 25;

      ctx.DrawImage(
          this->image,
          this->animX,
          this->animY,
          this->animGabX,
          this->animGabY,
          cx - gabX / 2,
          cy - gabY / 2,
          gabX,
          gabY);
    }
  }
};