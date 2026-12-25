#define _DEBUG__GRAPH__3D__H
#define WALL    1
#define NOTHING 0
#define MAX_X 32
#define MAX_Y 20
#include <conio.h>
#include <grp.h>
#include <graph3d.h>
#include <math.h>
int cos1[1926],sine1[1926];
int map[MAX_Y][MAX_X];
void init(void);
void linecheck(int ,int,int,int);
void full_check(int,int,int);
void VerticalRetrace(void);
void borders(void);
void Bar (int,int,int,int,int ,unsigned);
unsigned virt,x3,y3;
void main()
{
  void * virtptr=malloc(64016);
  int x=160,y=100,ch=0;
  int angle=90;
  init();
  virt = FP_SEG(virtptr)+1;
//  virt = 0xA000;
  SetMCGA();
  borders();
  full_check(x,y,angle);
  Flip(virt,0xA000);
  do {
    if (kbhit()) {
      VerticalRetrace();
      Cls(0,virt);
      borders();
      full_check(x,y,angle);
      Flip(virt,0xA000);
      ch = getch();
      #pragma warn -pre
      switch (ch) {
	case 80 :y++;  if (y>200) y--;break;
	case 72 :y--;  if (y<0) y++;break;
	case 77 :x++;  if (x>320) x--;break;
	case 75 :x--;  if (x<0) x++;break;
	case 73 :angle+=5;if(angle>360) angle-=360;break;  // turn left
	case 71 :angle-=5;if(angle<0) angle=360+angle;break;  //turn right
	case 76 :angle=angle; break;
      }
    }
  } while (ch!=27);
  SetText();
  free(virtptr);
}
void full_check(int x1,int y1,int alpha)
{
  int beta=alpha-30;
  char mod = beta % 3;
  int idx = (beta/3)*16 + mod * 5;
  for (int i=0;i<360;i++,idx++) {
    if (idx<0) idx+=1920;
    idx%=1920;
    linecheck(x1,y1,idx,1);
  }
}
void linecheck(int x1,int y1,int idx,int Color)
{
  if (Color==15) Color--;
  int sx, sy, dx,dy,ax1,ay1,d,bool=0;
  long x2,y2;
  x2=160;
  x2*=cos1[idx];
  x2/=32767;
  x2+=160;
  y2 = 100;
  y2*=sine1[idx];
  y2/=32767;
  y2+=100;
  if ((x3==x2)&&(y3==y2)) Color = 2;
  x3 = x2; y3 = y2;
  dx = x2-x1;  ax1 = abs (dx) << 1; if (dx<0) sx=-1; else sx=1;
  dy = y2-y1;  ay1 = abs (dy) << 1; if (dy<0) sy=-1; else sy=1;
  if (ax1>ay1) {
    d=ay1-(ax1 >> 1);
    while (x1!=x2) {
      if (d>=0) { (y1+=sy); (d-=ax1); }
      (x1+=sx);
      (d+=ay1);
      if (map[y1/10][x1/10]==WALL) return;
      pokeb (virt,y1*320+x1, Color);
    }
  }
  else {
    d=ax1-(ay1 >> 1);
    while (y1!=y2) {
      if (d>=0) { (x1+=sx); (d-=ay1); }
      (y1+=sy);
      (d+=ax1);
      if (map[y1/10][x1/10]==WALL) return;
      pokeb (virt,y1*320+x1, Color);
    }
 }
}
void borders(void)
{
  for (int a=0,y=0;a<MAX_Y;a++,y+=(200/MAX_Y))
    for (int b=0,x=0;b<MAX_X;b++,x+=(320/MAX_X)) {
      if (map[a][b]==WALL) Bar(x,y,x+(320/MAX_X)-1,y+(200/MAX_Y)-1,15,virt);
    }
}
void init(void)
{
  int i=0;
  for (float f=0;f<=360;i++) {
    cos1[i]=cos(rad(f))*32767;
    sine1[i]=sin(rad(f))*32767;
    f+=0.1875;
  }
  for (i=0;i<MAX_Y;i++) map[i ][0 ]=WALL;
  for (i=0;i<MAX_Y;i++) map[i ][MAX_X-1]=WALL;
  for (i=0;i<MAX_X;i++) map[0 ][i ]=WALL;
  for (i=0;i<MAX_X;i++) map[MAX_Y-1][i ]=WALL;
  for (i=5;i<15;i++) map[i ][10]=WALL;
  for (i=5;i<15;i++) map[i ][20]=WALL;
  for (i=10;i<20;i++) map[5][i ]=WALL;
  for (i=10;i<21;i++) map[15][i ]=WALL;
  map[5][14]=0;
  map[5][15]=0;
  map[5][16]=0;
  map[15][14]=0;
  map[15][15]=0;
  map[15][16]=0;
  map[9][10]=0;
  map[10][10]=0;
  map[11][10]=0;
  map[9][20]=0;
  map[10][20]=0;
  map[11][20]=0;
}
void  VerticalRetrace(void)
{
  asm  MOV   DX,3DAh
Wait:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JZ    Wait
	}
Retr:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JNZ   Retr
	}
}
void Bar (int x1,int y1,int x2,int y2,int Color,unsigned Where)
{
  for (;y1<=y2;y1++)
    Line(x1,y1,x2,y1,Color,Where);
}