#include <conio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "strings.h" // more string funcs

#include "graph3d.h"

typedef struct
  {
  int addx,addy,addz;
  int curx,cury,curz;
  } dataobj3d;

  char c;
  dataobj3d myobject[3];
  int xdir[3]={1,-1,1},ydir[3]={1,1,-1},zdir[3]={-1,1,1};
  int xpos[3]={0,200,-200},ypos[3]={0,0,0},zpos[3]={0,0,0};
  OBJECT_3D cube("mycube.3d1"),tri("mytri.3d1"),cyl("mycyl.3d1");

  WORLD_3D wld;

void main(void)
{
 void rotateobjs(void);
 void bounce_object(void);
  int i;
  randomize();
  for (i=0; i < 3; i++)  {
    xpos[i] = random(100)-100;//(random(450)-300);
    ypos[i] = (random(200)-100);
    zpos[i] = -(random(500)+100);
  }
  myobject[0].addx=2;myobject[1].addx=-2;myobject[2].addx=10;
  myobject[2].addy=2;myobject[1].addy=-2;myobject[0].addy=10;
  myobject[2].addz=2;myobject[0].addz=-2;myobject[1].addz=10;
  SetMCGA();
  initfnt();
  void *virtscr=malloc(320*200+16);
  unsigned other=FP_SEG(virtscr);
  other++;
  wld.set_virtscr(other);
  loadpal("3ddemo.pal");
  int on[3]={1,1,1};
  cube(wld);
  wld+=tri;  //it's just the same
  cyl(wld);
  Xoff =  160; //the view point
  Yoff =  100;
  Zoff = 200;
  /* Main loop */
  do {
    if (kbhit()) {
      c = getch();
      #pragma warn -pre
      switch (c) {
	case '1':if (on[0]==1) { cube--; on[0]=0; } else { cube(wld); on[0]=1 ; } break;
	case '2':if (on[1]==1) { tri--; on[1]=0; } else { wld+=tri; on[1]=1 ; } break;
	case '3':if (on[2]==1) { wld-=cyl; on[2]=0; } else { wld+=cyl; on[2]=1 ; } break;
	case 75 :Xdeg+=10;if(Xdeg>360) Xdeg-=360;break;  // turn left
	case 77 :Xdeg-=10;if(Xdeg<0) Xdeg=360+Xdeg;break;  //turn right
	case 73 :Ydeg+=10;if(Ydeg>360) Ydeg-=360;break;  // look up
	case 81 :Ydeg-=10;if(Ydeg<0) Ydeg=360+Ydeg;break;  //look down
	case '+':Zoff-=30;break;
	case '-':Zoff+=30;break;
      }
    }
    wld.clear_last();
    bounce_object();
    rotateobjs();
    wld.calculate_depth();
    wld.sort_polys();
    wld.draw_polys();
    PrintStr(0,0,concat(4,"Angle:",int2str(Xdeg),",",int2str(Ydeg)),1,0,other);
    PrintStr(0,10,concat(6," View:",int2str(Xoff),",",int2str(Yoff),",",int2str(Zoff)),1,0,other);
    wld.update_screen();
  } while (c!=27);
  SetText();
}

void bounce_object(void)
/* Make objects bounce in 3D space.  When they change direction, they also
   change their rotational motion */
{
  int i;

  for (i = 0; i < 3; i++) {
    xpos[i] += xdir[i]*4;
    ypos[i] += ydir[i]*4;
    zpos[i] += zdir[i]*4;

   if (xpos[i] > 150) {
     xdir[i] = -1;
     myobject[i].addx = -4;
   }
   if (ypos[i] > 100) {
     ydir[i] = -1;
     myobject[i].addy = -4;
   }
   if (zpos[i] > 50) {
     zdir[i] = -1;
     myobject[i].addz = -4;
   }
   if (xpos[i] < -150) {
     xdir[i] = 1;
     myobject[i].addx = 4;
   }
   if (ypos[i] < -50) {
     ydir[i] = 1;
     myobject[i].addy = 4;
   }
   if (zpos[i] < -1500) {
     zdir[i] = 1;
     myobject[i].addz = 4;
   }
   switch (i) {
     case 0:cube.place(xpos[i],ypos[i],zpos[i]);break;
     case 1:tri .place(xpos[i],ypos[i],zpos[i]);break;
     case 2:cyl .place(xpos[i],ypos[i],zpos[i]);break;
   }
 }
}

void rotateobjs(void)
{
  int i;

  for (i = 0; i < 3; i++) {
    myobject[i].curx += myobject[i].addx;
    myobject[i].cury += myobject[i].addy;
    myobject[i].curz += myobject[i].addz;

    if (myobject[i].curx > 359) myobject[i].curx -= 360;
    if (myobject[i].cury > 359) myobject[i].cury -= 360;
    if (myobject[i].curz > 359) myobject[i].curz -= 360;
    if (myobject[i].curx < 0) myobject[i].curx += 360;
    if (myobject[i].cury < 0) myobject[i].cury += 360;
    if (myobject[i].curz < 0) myobject[i].curz += 360;

    switch (i) {
      case 0 : cube.rotate(myobject[i].curx, myobject[i].cury, myobject[i].curz);break;
      case 1 : tri.rotate(myobject[i].curx, myobject[i].cury, myobject[i].curz);break;
      case 2 : cyl.rotate(myobject[i].curx, myobject[i].cury, myobject[i].curz);break;
    }
  }
}

/* Yaniv Fais 3D Object File Format
  first the string
  Yaniv Fais's 3D Object File
  than the number of points and \n
  in each line x,y,z values of a point
  than the number of faces and \n
  in each line the number of the 4 points of the face,than the face type,and the face color
*/
