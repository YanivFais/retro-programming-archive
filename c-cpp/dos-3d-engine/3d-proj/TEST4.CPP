#define _DEBUG__GRAPH__3D__H
#include "graph3d.h"
#include <conio.h>
#include <dos.h>
void main()
{
  POINT2D data[4]= { (10,10),(60,10),(10,60),(60,60) };
  int Angle=0,RadiusX=160,RadiusY=100;
  SetMCGA();
  do {
     Line(RadiusX-Cosinef[Angle]*RadiusX,RadiusY-Sinef[Angle]*RadiusY,RadiusX+Cosinef[Angle]*RadiusX,RadiusY+Sinef[Angle]*RadiusY,12,screen_addr);
     delay(60);
     Line(RadiusX-Cosinef[Angle]*RadiusX,RadiusY-Sinef[Angle]*RadiusY,RadiusX+Cosinef[Angle]*RadiusX,RadiusY+Sinef[Angle]*RadiusY,0,screen_addr);
     Angle++;
     Angle%=360;
  } while (!kbhit());
  SetText();
}