# include "graph3d.h"
# include <mouse.h>
# include <dos.h>
# include <strings.h>
# include <conio.h>
MOUSE ms(2,1);
POINT3D obj1[5]={{-10,-10,-10},{10,-10,-10},{-10,-10,10},{10,-10,10},{ 0,10,0}};
POINT3D obj[5];
int xng=15,yng=0,zng=0,a=0,b=0,c=0;
float g[3][3];
void line3d(int a,int b,int c)
{
  float x1,y1,x2,y2,z;
//  p3d2screen(obj[a],x1,y1);
//  p3d2screen(obj[b],x2,y2);
//  Line(x1,y1,x2,y2,c,0xa000);
 /* if ((obj[a].z>=Zoff/2)&&(obj[b].z>=Zoff/2))*/
    x1=obj[a].x;x2=obj[b].x;
    y1=obj[a].y;y2=obj[b].y;
 if ((x1>0)&&(x2>0)&&(y1>0)&&(y2>0)) Line(x1,y1,x2,y2,c,0xa000);
}
void drawobj(int c)
{
  line3d(0,1,c);
  line3d(1,3,c+1);
  line3d(2,3,c+2);
  line3d(0,2,c+3);
  line3d(0,4,c+4);
  line3d(1,4,c+5);
  line3d(2,4,c+6);
  line3d(3,4,c+7);
}
void add_sub(int x,int y,int z)
{
  for (int i=0;i<5;i++) {
    obj1[i].x+=x;
    obj1[i].y+=y;
    obj1[i].z+=z;
  }
//  rotate_points3d(xng,yng,zng,obj1,obj,5);
//  set_points3d(xng,yng,zng,obj1,obj,5,0,0,0);
  ca=Cosinef[a];
  cb=Cosinef[b];
  cc=Cosinef[c];
  sa=  Sinef[a];
  sb=  Sinef[b];
  sc=  Sinef[c];
  g[0][0] = cc*ca + sc*sb*sa;
  g[1][0] = -sc*cb;
  g[2][0] = sc*sb*ca - cc*sa;
  g[0][1] = sc*ca - cc*sb*sa;
  g[1][1] = cc*cb;
  g[2][1] = -cc*sb*ca - sc*sa;
  g[0][2] = cb*sa;
  g[1][2] = sb;
  g[2][2] = cb*ca;
  for (i=0;i<5;i++) {
    float tx=obj1[i].x - Xoff;
    float ty=obj1[i].y - Yoff;
    float tz=obj1[i].z - Zoff;

    float x,y,z;
    x = g[0][0]*tx + g[1][0]*ty + g[2][0]*tz;
    y = g[0][1]*tx + g[1][1]*ty + g[2][1]*tz;
    z = g[0][2]*tx + g[1][2]*ty + g[2][2]*tz;
    tz=z*0.002;
    obj[i].x = x/tz;
    obj[i].y = y/tz;
    obj[i].z = z;
  }
}
int main(void)
{
  init3d();
  init3dasm();
  initfnt();
  SetMCGA();
  int x,y,b=0,x1,y1,z1;
  POINT3D p,tmp;
  Xoff=160;
  Yoff=100;
  Zoff=200;
  ms.get(x,y,b);
  x1=x;
  y1=y;
  add_sub(0,0,0);
  int c=0;
  while ((b!=3)&&(c!=27)) {
    p.x = p.y = p.z = 0;
    drawobj(1);
    ms.get(x,y,b); //delay a bit
    if (b==0) {
      if (x1>x) p.x+=(x1-x);
      if (x1<x) p.x-=(x-x1);
      if (y1>y) p.y+=(y1-y);
      if (y1<y) p.y-=(y-y1);
    }
    if (b==1)  p.z-=10;
    if (b==2)  p.z+=10;
    x1=x;y1=y;
    delay(100);
    Cls(0,0xa000);
    PrintStr(0,0,concat(6,"POINT:",int2str(obj[4].x),",",int2str(obj[4].y),",",int2str(obj[4].z)),15,0,0xa000);
    PrintStr(0,10,concat(4,"Angle:",int2str(a),",",int2str(b)),15,0,0xa000);
    PrintStr(0,20,concat(6," View:",int2str(Xoff),",",int2str(Yoff),",",int2str(Zoff)),15,0,0xa000);
    if (kbhit()) {
      c = getch();
      #pragma warn -pre
      switch (c) {
	case 72 :b-=10;if(b<0) b=360+b;break;  // look up
	case 80 :b+=10;if(b>360) b-=360;break;  // look down
	case 75 :a+=10;if(a>360) a-=360;break;  // turn left
	case 77 :a-=10;if(a<0) a=360+a;break;  //turn right
	case 71 :Yoff+=10;break;  // view up
	case 73 :Yoff-=10;break;  // view down
	case 79 :Xoff+=10;break;  // view left
	case 81 :Xoff-=10;break;  // view right
	case '+':Zoff-=10;break;  // in
	case '-':Zoff+=10;break;  // out
      }

    }
    add_sub(p.x,p.y,p.z);
//      set_points3d(0,0,0,obj1,obj,5,p.x,p.y,p.z);
  }
  SetText();
  return 0;
}