#define _DEBUG__GRAPH__3D__H
#define WALL    1
#define BLUE1  1
#define GREEN1 2
#define CYAN1  3
#define RED1   4
#define VIOLET1 5
#define BBLUE1 9
#define BRED1   12
#define WHITE1 15
#define NOTHING 0
#define MAX_X 32
#define MAX_Y 20
#include <conio.h>
#include <graph3d.h>
#include <math.h>
#include <alloc.h>
int cos1[1926],sine1[1926];
char far screen[201][320];
int map[MAX_Y][MAX_X];
void init(void);
void linecheck(int& ,int&,int,int&,int hey=0);
void full_check(int,int,int);
void VerticalRetrace(void);
void borders(void);
void Bar (int,int,int,int,int ,unsigned);
void DrawLineV(unsigned,unsigned ,unsigned ,unsigned char ,unsigned );
unsigned virt,x3,y3,stat=0,Speed=5;
void main()
{
//  void far * virtptr=farmalloc(64016);
  int x=160,y=100,ch=0;
  int angle=90;
  init();
  init3d();
  virt = FP_SEG(screen)+1;
//  virt = 0xA000;
  SetMCGA();
  Cls(0,virt);
//  borders();
  full_check(x,y,angle);
  Flip(virt,0xA000);
  do {
    if (kbhit()) {
      ch = getch();
      #pragma warn -pre
      switch (ch) {
	case 80 :x-=(Cosinef[angle]*Speed);y-=(Sinef[angle]*Speed); break;
	case 72 :x+=(Cosinef[angle]*Speed);y+=(Sinef[angle]*Speed); break;
	case 77 :angle+=5;if(angle>360) angle-=360;break;  // turn left
	case 75 :angle-=5;if(angle<0) angle=360+angle;break;  //turn right
	case 13 :(stat==0) ? (stat = 1) : (stat = 0);
	case 76 :angle=angle; break;
      }
      VerticalRetrace();
      Cls(0,virt);
      if (stat) borders();
      full_check(x,y,angle);
      Flip(virt,0xA000);
    }
  } while (ch!=27);
  SetText();
//  farfree(virtptr);
}
void full_check(int x1,int y1,int alpha)
{
  int beta=alpha-30,x2,y2;
  char mod = beta % 3;
  int idx = (beta/3)*16 + mod * 5;
  int Color;
  unsigned long delta;
  for (int i=0;i<320;i++,idx++) {
  if (idx<0) idx+=1920;
    idx%=1920;
    x2 = x1;
    y2 = y1;
    linecheck(x2,y2,idx,Color,stat);
    delta = ((x2-x1)*(x2-x1))+((y2-y1)*(y2-y1));
//    delta = sqrt(delta);
    delta/=55;
    unsigned char Sy=delta-20;
/*	 if (delta<3000) Sy=sqrt(delta);
    else if (delta<5000) Sy=sqrt(delta);
    else if (delta<7000) Sy=sqrt(delta);
    else if (delta<10000) Sy=sqrt(delta);
    else if (delta>10000) Sy=sqrt(delta);*/
    if (Sy>100) Sy=100;
    if (!stat) DrawLineV(i,Sy,200-Sy,Color,virt);
  }
}
void linecheck(int &x1,int &y1,int idx,int &Color,int hey)
{
  if (Color==15) Color--;
  int sx, sy, dx1,dy1,ax1,ay1,d;
  long x2,y2;
  x2=320;
  x2*=cos1[idx];
  x2/=32767;
  x2+=160;
  y2 = 200;
  y2*=sine1[idx];
  y2/=32767;
  y2+=100;
  dx1 = x2-x1;  ax1 = abs (dx1) << 1; if (dx1<0) sx=-1; else sx=1;
  dy1 = y2-y1;  ay1 = abs (dy1) << 1; if (dy1<0) sy=-1; else sy=1;
  if (ax1>ay1) {
    d=ay1-(ax1 >> 1);
    while (x1!=x2) {
      if (d>=0) { (y1+=sy); (d-=ax1); }
      (x1+=sx);
      (d+=ay1);
      if (map[y1/10][x1/10]!=NOTHING) {
       Color = map[y1/10][x1/10];
       return;
      }
     if (hey) pokeb (virt,y1*320+x1, Color);
    }
  }
  else {
    d=ax1-(ay1 >> 1);
    while (y1!=y2) {
      if (d>=0) { (x1+=sx); (d-=ay1); }
      (y1+=sy);
      (d+=ax1);
      if (map[y1/10][x1/10]!=NOTHING) {
       Color = map[y1/10][x1/10];
       return;
      }
      if (hey)  pokeb (virt,y1*320+x1, Color);
    }
 }
}
void borders(void)
{
  for (int a=0,y=0;a<MAX_Y;a++,y+=(200/MAX_Y))
    for (int b=0,x=0;b<MAX_X;b++,x+=(320/MAX_X)) {
      if (map[a][b]!=NOTHING) Bar(x,y,x+(320/MAX_X)-1,y+(200/MAX_Y)-1,map[a][b],virt);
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
  for (i=0;i<MAX_Y;i++) map[i ][0 ]=BLUE1;
  for (i=0;i<MAX_Y;i++) map[i ][MAX_X-1]=GREEN1;
  for (i=0;i<MAX_X;i++) map[0 ][i ]=CYAN1;
  for (i=0;i<MAX_X;i++) map[MAX_Y-1][i ]=RED1;
  for (i=5;i<15;i++) map[i ][10]=VIOLET1;
  for (i=5;i<15;i++) map[i ][20]=BRED1;
  for (i=10;i<20;i++) map[5][i ]=BBLUE1;
  for (i=10;i<21;i++) map[15][i ]=WHITE1;
  map[5][14]=NOTHING;
  map[5][15]=NOTHING;
  map[5][16]=NOTHING;
  map[15][14]=NOTHING;
  map[15][15]=NOTHING;
  map[15][16]=NOTHING;
  map[9][10]=NOTHING;
  map[10][10]=NOTHING;
  map[11][10]=NOTHING;
  map[9][20]=NOTHING;
  map[10][20]=NOTHING;
  map[11][20]=NOTHING;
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
void DrawLineV(unsigned X1,unsigned Y1,unsigned Y2,unsigned char C,unsigned scr_seg)
{
     asm {
	mov ax,X1
	mov bx,Y1
	mov dx,Y2
	cmp bx,dx
	jl Label1
	xchg bx,dx
      }
Label1: asm {
	cmp bx,200
	jl  Label2
	mov bx,200
       }
Label2: asm {
	cmp dx,200
	jl Label3
	mov dx,200
       }
Label3: asm {
	mov di,bx
	shl di,1
	shl di,1
	add di,bx
	mov cl,6
	shl di,cl
	add di,ax
	mov cx,scr_seg
	mov es,cx
	mov cx,dx
	sub cx,bx
	inc cx
	mov al,C
	mov bx,0x13f
      }
Label4: asm {
	stosb
	add di,bx
	loop Label4
     }
}
