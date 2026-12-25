#include <conio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "graph3d.h"

#include "object3d.h"
#include "world.h"
#include "world3d.h"

#include "object3d.hpp"
#include "world.hpp"
#include "world3d.hpp"

#include "cannon.h"

  char c;

  CANNON cannon("cannon.3d1");

  WORLD3D world;

void main(void)
{
  int i,Xdg=0,Ydg=0,Zdg=0,XZng=0,XYng=0;
  randomize();
  SetMCGA();
  initfnt();
  void *virtscr=malloc(320*200+16);
  unsigned other=FP_SEG(virtscr);
  other++;
  world.set_virtscr(other);
  loadpal("3ddemo.pal");
  int on=1;
  cannon(world);
  int Xdeg,Ydeg,Xdeg2,Xoff,Yoff,Zoff;
  viewpoint.GetPoint(Xoff,Yoff,Zoff);
  viewpoint.SetPoint(Xoff,Yoff,-300);
  viewpoint.GetPoint(Xoff,Yoff,Zoff);
  viewpoint.GetAngle(Xdeg,Ydeg,Xdeg2);
  /* Main loop */
  cannon.set_rotate(0,0);
  do {
    if (kbhit()) {
      c = getch();
      #pragma warn -pre
      switch (c) {
	case '1':if (on==1) { cannon--; on=0; } else { cannon(world); on=1 ; } break;
	case 72 :XZng+=5;break;
	case 80 :XZng-=5;break;
	case 75 :XYng+=5;break;
	case 77 :XYng-=5;break;
	case 73 :Ydg+=5;break;
	case 81 :Ydg-=5;break;
	case 71 :Zdg+=5;break;
	case 79 :Zdg-=5;break;
	case 's' :Xoff-=50;break;
	case 'd' :Xoff+=50;break;
	case 'e' :Yoff-=50;break;
	case 'x' :Yoff+=50;break;
	case '+':Zoff-=30;break;
	case '-':Zoff+=30;break;
/*	case '2' :Ydeg+=5;break;
	case '3' :Ydeg-=5;break;
	case '4' :Xdeg+=5;break;
	case '5' :Xdeg-=5;break;
	case '6' :Xdeg2+=5;break;
	case '7' :Xdeg2-=5;break;
	case '7' :Xdeg2-=5;break;*/
	case ' '  : Xdeg2++;
      }
      Deg(XYng);
      Deg(XZng);
      Deg(Xdg);
      Deg(Ydg);
      Deg(Zdg);
      viewpoint.SetPoint(Xoff,Yoff,Zoff);
      viewpoint.SetAngle(Xdeg,Ydeg,Xdeg2);
      cannon.set_rotate(XYng,XZng);
    }
    world.clear_last();
    cannon.rotate(Xdg, Ydg, Zdg);
    cannon.screen();
    world.calculate_depth();
    world.sort_polys();
    world.draw_polys();
    delay(100);

   char buffer[80];
    sprintf(buffer, "View:%i,%i,%i, Deg:%i,%i,%i,RotDeg:%i,%i",Xoff,Yoff,Zoff,Xdg,Ydg,Zdg,XYng,XZng);
    PrintStr(0,10,buffer,1,0,other);
    world.update_screen();
  } while (c!=27);
  SetText();
}



/* Yaniv Fais 3D Object File Format
  first the string
  Yaniv Fais's 3D Object File
  than the number of points and \n
  in each line x,y,z values of a point
  than the number of faces and \n
  in each line the number of the 4 points of the face,than the face type,and the face color
*/
