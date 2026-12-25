#ifndef __FIELD__GO__Func__H
#define __FIELD__GO__Func__H
#define NoProcess     0
#define INC 15  // just increase rate
#include "3dpoint.h"
void FIELD::move(void)
{
  int x=ball.x()-X,y=ball.y()-Y,z=ball.z();
  if ((processx>NoProcess)||(processy>NoProcess)) {
    _3d_2_2d(x,y,z);
    if ((processx==WentLeft )&&(x<CenterX)) X-=INC;
    if ((processx==WentRight)&&(x>CenterX)) X+=INC;
    if ((processy==WentUp   )&&(y<CenterY)) Y-=INC-5;
    if ((processy==WentDown )&&(y>CenterY)) Y+=INC-5;

    if (X<0) X=0;
    if (Y<0) Y=0;
    if (X>maxx-MAX_X) X=maxx-MAX_X;
    if (Y>maxy-MAX_Y) Y=maxy-MAX_Y;

    if ((processx==WentLeft )&&(x>=CenterX)) processx=NoProcess; // done
    if ((processx==WentRight)&&(x<=CenterX)) processx=NoProcess; // done
    if ((processy==WentUp   )&&(y>=CenterY)) processy=NoProcess; // done
    if ((processy==WentDown )&&(y<=CenterY)) processy=NoProcess; // done
  }
  if (x<70 ) processx=WentLeft ;
  if (x>250) processx=WentRight;
  if (y<80 ) processy=WentUp   ;
  if (y>150) processy=WentDown ;
}
#endif