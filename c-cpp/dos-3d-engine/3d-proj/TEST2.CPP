# include "graph3d.h"
# include <mouse.h>
# include <dos.h>
# include <strings.h>
# include <conio.h>
MOUSE ms(2,1);
POINT3D obj1[5]={{-10,-10,-10},{10,-10,-10},{-10,-10,10},{10,-10,10},{ 0,10,0}};
POINT3D obj[5];
int xang=15,yang=0,zang=0;
void line3d(int a,int b,int c)
{
  int x1,y1,x2,y2;
  p3d2screen(obj[a],x1,y1);
  p3d2screen(obj[b],x2,y2);
  if ((x1>0)&&(x2>0)&&(y1>0)&&(y2>0)) Line(x1,y1,x2,y2,c,0xa000);
}
void drawobj(int c)
{
  Line(obj[0].x,obj[0].y,obj[1].x,obj[1].y,1,0xa000);
  Line(obj[1].x,obj[1].y,obj[3].x,obj[3].y,2,0xa000);
  Line(obj[2].x,obj[2].y,obj[3].x,obj[3].y,3,0xa000);
  Line(obj[0].x,obj[0].y,obj[2].x,obj[2].y,4,0xa000);
  Line(obj[0].x,obj[0].y,obj[4].x,obj[4].y,5,0xa000);
  Line(obj[1].x,obj[1].y,obj[4].x,obj[4].y,6,0xa000);
  Line(obj[2].x,obj[2].y,obj[4].x,obj[4].y,7,0xa000);
  Line(obj[3].x,obj[3].y,obj[4].x,obj[4].y,8,0xa000);
}
void add_sub(int x,int y,int z)
{
  for (int i=0;i<5;i++) {
    obj1[i].x+=x;
    obj1[i].y+=y;
    obj1[i].z+=z;
  }
  set_points3d(xang,yang,zang,obj1,obj,5,0,0,0);
}
int main(void)
{
  init3d();
  init3dasm();
  initfnt();
  SetMCGA();
  int x,y,buttons,a=0,b=0,c=0,x1,y1,z1,Xoff=160,Yoff=100,Zoff=200,ch;
  POINT3D p,tmp;
  view_point.SetPoint(Xoff,Yoff,Zoff);
  p.y = -10;
  p.x = p.z = -20;
  ms.get(x,y,buttons);
  x1=x;
  y1=y;
  add_sub(0,0,0);
  while ((buttons!=3)&&(ch!=27)) {
    p.x = p.y = p.z = 0;
    drawobj(1);
    ms.get(x,y,buttons); //delay a bit
    if (buttons==0) {
      if (x1>x) p.x+=(x1-x);
      if (x1<x) p.x-=(x-x1);
      if (y1>y) p.y+=(y1-y);
      if (y1<y) p.y-=(y-y1);
    }
    if (buttons==1)  p.z-=10;
    if (buttons==2)  p.z+=10;
    x1=x;y1=y;
    delay(100);
    Cls(0,0xa000);
    PrintStr(0,0,concat(6,"POINT:",int2str(obj[4].x),",",int2str(obj[4].y),",",int2str(obj[4].z)),15,0,0xa000);
    PrintStr(0,10,concat(4,"Angle:",int2str(a),",",int2str(b)),15,0,0xa000);
    PrintStr(0,20,concat(6," View:",int2str(Xoff),",",int2str(Yoff),",",int2str(Zoff)),15,0,0xa000);
    if (kbhit()) {
      ch = getch();
      #pragma warn -pre
      switch (ch) {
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
      view_point.SetPoint(Xoff,Yoff,Zoff);
      view_point.SetAngle(a,b,c);
    }
    add_sub(p.x,p.y,p.z);
  }
  SetText();
  return 0;
}