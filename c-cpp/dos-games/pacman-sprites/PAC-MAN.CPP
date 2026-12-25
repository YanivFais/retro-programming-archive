#include <dos.h>
#include <mcga.h>
#include <images2.h>
#include <conio.h>
#include <strings.h>
#include <alloc.h>

#define Speed  4
#define MaxPsilot  3
#define Cancel   0
#define Left    1
#define Right   2
#define Up      3
#define Down    4
#define Death    0
#define Kill     1
#define BeKilled   2
#define Can  1
#define RED          1
#define GREEN        2
#define BLUE         3
#define LightMagenta 4
#define Yellow       5
#define LightBlue    6
FPICTURE P[2],C,U[3],D[3],L[3],R[3],DM[7];

void putpict(int x1,int y1,void * P)
{
  char * p=(char *) P;
  char * screen=(char*)MK_FP(0xA000,y1*320+x1);
  p+=7;
  int x,y;
  for (y=y1;y<=y1+7;y++,screen+=312)
    for (x=x1;x<=x1+7;x++,screen++,p++) {
      switch (*p) {
	case 15:
	case 0:
	       *screen = *p;
      }
    }
}

typedef int Screen[16][16];
Screen  Scr ={
/*0*/{3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3},
/*1*/{3,1,1,1,1,1,1,3,3,1,1,1,1,1,1,3},
/*2*/{3,2,1,3,3,3,1,3,3,1,3,3,3,3,2,3},
/*3*/{3,1,1,1,1,3,1,1,1,1,3,3,3,1,1,3},
/*4*/{3,3,1,3,1,1,1,1,1,1,1,1,1,1,1,3},
/*5*/{3,1,1,3,3,3,0,0,0,3,3,3,3,3,1,3},
/*6*/{3,1,1,1,1,3,0,0,0,3,3,1,1,1,1,3},
/*7*/{3,1,1,3,1,3,0,0,0,3,3,1,3,3,1,3},
/*8*/{3,1,1,3,1,3,0,0,0,3,3,1,1,1,1,3},
/*9*/{3,1,3,3,1,3,3,3,3,3,3,1,3,1,3,3},
/*0*/{3,1,3,3,1,1,1,1,1,1,1,1,1,1,1,3},
/*1*/{3,1,3,3,1,3,3,3,3,3,3,1,3,3,1,3},
/*2*/{3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,3},
/*3*/{3,2,3,3,3,1,3,3,3,3,1,3,3,3,2,3},
/*4*/{3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,3},
/*5*/{3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3}},vis;
/*   0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5*/
  enum Boolean { False=0,True=1 };
  unsigned long Points;
  Boolean ManEaten;
  unsigned char Eaten,Psilot;
  class Man {
       unsigned char DrawVar;
       int Mode;
       unsigned CountVar;
       int X,Y;
       int GO_TO,GO_TO1;
       unsigned char Color,BeKilledColor,KillColor;
       void Check(void);
       void Hide(void);
       void Show(void);
       void SetXY(int,int);
      public:
       void init(void);
       void Go(int Pos);
       int Gx(void) { return X; };
       int Gy(void) { return Y; };
       long Gc(void) { return CountVar; };
       unsigned char Gm(void) { return Mode; };
      };
void Man::init(void)
{
  GO_TO=Left;
  BeKilledColor=Yellow;
  KillColor=7;
  Color=BeKilledColor;
  X=150;
  Y=126;
}
void Man::Check(void)
{
  if (Mode==Kill)
  {
    ++(CountVar);
    if (CountVar==1000)   Mode =BeKilled;
    if (CountVar==1000)   Color=BeKilledColor;
  }
  if ((X % 20 == 10) && ( vis[Y / 12][X / 20] == 1 ))
  {
    ++(Points);
    vis[Y / 12][X / 20]=0;
  }
  if ((X % 20 == 10) && ( vis[Y / 12][X / 20] == 2 ))
  {
    (Points+=50);
    vis[Y / 12][X / 20]=0;
    Color=KillColor;
    CountVar=0;
    Mode = Kill;
    Eaten=1;
  }
  if (GO_TO1==Left)
    if ((X % 20 ==10) && ( vis[Y / 12][X / 20 - 1] == 3 ) || (Y % 12 != 6 ))
      GO_TO1=Cancel;
  if (GO_TO1==Right)
    if ((X % 20 ==10) &&( vis[Y / 12][X / 20 + 1] == 3 ) || (Y % 12 != 6 ))
      GO_TO1=Cancel;
  if (GO_TO1==Up)
    if ((Y % 12 ==6) &&( vis[Y / 12 - 1 ][X / 20] ==3 ) || (X % 20 != 10 ))
      GO_TO1=Cancel;
  if (GO_TO1==Down)
    if ((Y % 12 ==6) &&( vis[Y / 12 + 1][X / 20] ==3 ) || (X % 20 != 10 ))
      GO_TO1=Cancel;
}
void Man::Show(void)
{
  if (GO_TO==Left)   {
			if (DrawVar%30<10) L[0].put(X-4,Y-4);
			if ((DrawVar%30<20)&&(DrawVar%30>10)) L[1].put(X-4,Y-4);
			if (DrawVar%30>20) L[2].put(X-4,Y-4);
			++(DrawVar);
			DrawVar=DrawVar % 30;
		     }
  if (GO_TO==Right)  {
			if (DrawVar%30<10) R[0].put(X-4,Y-4);
			if ((DrawVar%30<20)&&(DrawVar%30>10)) R[1].put(X-4,Y-4);
			if (DrawVar%30>20) R[2].put(X-4,Y-4);
			++(DrawVar);
			DrawVar=DrawVar % 30;
		     }
  if (GO_TO==Up)  {
			if (DrawVar%30<10) U[0].put(X-4,Y-4);
			if ((DrawVar%30<20)&&(DrawVar%30>10)) U[1].put(X-4,Y-4);
			if (DrawVar%30>20) U[2].put(X-4,Y-4);
			++(DrawVar);
			DrawVar=DrawVar % 30;
		  }
  if (GO_TO==Down)   {
			if (DrawVar%30<10) D[0].put(X-4,Y-4);
			if ((DrawVar%30<20)&&(DrawVar%30>10)) D[1].put(X-4,Y-4);
			if (DrawVar%30>20) D[2].put(X-4,Y-4);
			++(DrawVar);
			DrawVar=DrawVar % 30;
		     }
  if (GO_TO==Cancel) C.put(X-4,Y-4);
}

void Man::Hide(void)
{
  bar(X-4,Y-4,X+4,Y+4,0);
}

void Man::SetXY(int x1,int y1)
{
   if (x1>X)
     GO_TO = Right;
   else if (x1<Y) GO_TO = Left;
   if (y1>Y)
     GO_TO=Down;
   else if (y1<Y)   GO_TO=Up;
   X=x1;
   Y=y1;
}

void Man::Go(int Pos)
{
  int x1,y1,GO_TO2;
  x1=X;
  y1=Y;
  GO_TO1=Pos;
  GO_TO2=GO_TO1;
  Check();
  if ((GO_TO!=GO_TO2)&&(GO_TO1!=Cancel))   GO_TO=GO_TO1;
  if ((GO_TO==GO_TO2)&&(GO_TO1==Cancel))   GO_TO=GO_TO1;
  if ((GO_TO!=GO_TO2)&&(GO_TO1==Cancel))   {
					       GO_TO1=GO_TO;
					       Check();
					       GO_TO=GO_TO1;
					     }
  Hide();
  if (GO_TO==Left) SetXY(x1-Speed,y1);
  if (GO_TO==Right) SetXY(x1+Speed,y1);
  if (GO_TO==Up)      SetXY(x1,y1-Speed);
  if (GO_TO==Down)    SetXY(x1,y1+Speed);
  Show();
}
class Deamon  /*i wanted to inherite from man object but it's a bit diffrent*/
      {
       void far * ImageBefore;
       int Mode;
       int X,Y,Cx,Cy;
       int LR,UD;
       unsigned char BeKilledColor,KillColor,Change; /*i 4 index*/
       unsigned CountVar;
       void Check(void);
       void SetXY(int ,int );
      public:
       void init(unsigned char C,unsigned char X1,unsigned char Y1);
       void Go(int x1,int y1,unsigned char ManMode,unsigned char Eaten);
       void Show(void);
       void Hide(void);
      };
void Deamon::init(unsigned char C,unsigned char X1,unsigned char Y1)
{
  KillColor=C;
  BeKilledColor=Yellow;
  X=X1;
  Y=Y1;
  Mode=Kill;
  free(ImageBefore);
  ImageBefore=farmalloc(imagesize(X,Y,X+7,Y+7));
}
void Deamon::Check(void)
{
  int pxl1,pxl2,pxl3,pxl4;
  if ((LR==Left)||(LR==Right)) {
    if ((UD==Up)||(UD==Down)) {
      pxl1=getpixel(X,Y);
      pxl2=getpixel(X+7,Y+7);
      pxl3=getpixel(X,Y+7);
      pxl4=getpixel(X+7,Y);
      if ((pxl1==1)||(pxl2==1)||(pxl3==1)||(pxl4==1)) {
	UD=Cancel;
	pxl1=getpixel(X,Y-Cy);
	pxl2=getpixel(X+7,Y-Cy);
	pxl3=getpixel(X,Y-Cy+7);
	pxl4=getpixel(X+7,Y-Cy+7);
	if ((pxl1==1)||(pxl2==1)||(pxl3==1)||(pxl4==1)) LR=Cancel;
      }
    }
    else if (UD==Cancel) {
      pxl1=getpixel(X,Y);
      pxl2=getpixel(X+7,Y+7);
      pxl3=getpixel(X,Y+7);
      pxl4=getpixel(X+7,Y);
      if ((pxl1==1)||(pxl2==1)||(pxl3==1)||(pxl4==1)) LR=Cancel;
    }
  }
  else if (LR==Cancel) {
    pxl1=getpixel(X,Y);
    pxl2=getpixel(X+7,Y+7);
    pxl3=getpixel(X,Y+7);
    pxl4=getpixel(X+7,Y);
    if ((pxl1==1)||(pxl2==1)||(pxl3==1)||(pxl4==1)) UD=Cancel;
  }
}
void Deamon::Show(void)
{
  getpic(X,Y,X+7,Y+7,0,ImageBefore);
  if (Mode==BeKilled)
  {
    if (CountVar>700)
      if (CountVar % 50 < 25) DM[LightBlue].put(X,Y);
      else DM[Yellow].put(X,Y);
    else DM[Yellow].put(X,Y);;
  }
  else DM[KillColor].put(X,Y);;
}

void Deamon::Hide(void)
{
  putpict(X,Y,ImageBefore);
//  bar(X,Y,X+7,Y+7,0);
}

void Deamon::SetXY(int x1,int y1)
{
   if (x1>X)
     LR = Right;
   else if (x1<X)   LR = Left;
   if (y1>Y)
     UD=Down;
   else if (y1<Y)   UD=Up;
   X=x1;
   Y=y1;
}

void Deamon::Go(int x1,int y1,unsigned char ManMode,unsigned char Eaten)
{
  int horiz=0,vert=0;
  if (Mode==Death) return;
  if (ManMode==Kill) { Mode=BeKilled;CountVar++; } else Mode=Kill;
  if ((Mode==BeKilled) && ((X>x1-6)&&(X<x1+6)) && ((Y>y1-6)&&(Y<y1+6)))
  {
    Mode=Death;
    ++(Eaten);
    (Points+=(Eaten+1)*200);
    init(KillColor,(125 / 20)*20+6,74);
    return;
  }
  if ((Mode==Kill) && ((X>x1-6)&&(X<x1+6)) && ((Y>y1-6)&&(Y<y1+6))) ManEaten=True;
  Cx = random(11);
  Cy = random(11);
  int x3=X,y3=Y;
  int x2=X+Cx,y2=Y+Cy;
  int ud=UD,lr=LR;
  if (LR==Left) {
    Cx=-Cx;
    x2=x3+Cx;  //-Cx
    SetXY(x2,y2);
    Check();
    if (LR==Left) horiz=1;
    UD=ud;
  }
  if (LR==Right) {
    x2=x3+Cx;
    SetXY(x2,y2);
    Check();
    if (LR==Right) horiz=1;
    UD=ud;
  }
  if (UD==Up) {
    Cy=-Cy;
    y2=y3+Cy;  // - Cy
    SetXY(x2,y2);
    Check();
    if (UD==Up) vert=1;
    LR=lr;
  }
  if (UD==Down) {
    y2=y3+Cy;
    SetXY(x2,y2);
    Check();
    if (UD==Down) vert=1;
    LR=lr;
  }
  if (horiz+vert<2) {
    if (horiz==0) {
      Cx = random(21);
      Cx-=10;
      x2=x3+Cx;
    }
    if (vert==0) {
      Cy = random(21);
      Cy-=10;
      y2=y3+Cy;
    }
    SetXY(x2,y2);
    Check();
  }
  if (LR==Cancel) X-=Cx;
  if (UD==Cancel) Y-=Cy;
}

  Man Pac;
  unsigned char Key;
  int Pos;
  Deamon Rd,Gd,Bd,Pd;

void InitDisplay(void)
{
  int x,y;
  for (y=0;y<16;y++)
    for (x=0;x<16;x++)
    {
      if (vis[y][x]==1)  P[0].put(x*20+8,y*12+4);
      if (vis[y][x]==2)  P[1].put(x*20+6,y*12+2);;
      if (vis[y][x]==3)  bar(x*20,y*12,(x+1)*20,(y+1)*12,1);
    }
}

void Ready(void)
{
  initgraph(0x13);
  InitDisplay();
  PrintStr(150,185,"READY..",14,0);
  delay(500);
  PrintStr(200,185,"GO!!",14,0);
  delay(500);
  bar(150,185,230,192,1);
  Pos=Left;
//  nosound();
}

int Check(void)
{
  unsigned char x,y;
  int rvl;
  rvl=0;
  for (y=0;y<16;y++)
  {
    for (x=0;x<16;x++)
    {
      if ((vis[y][x]==2) || (vis[y][x]==1))   rvl=1;
    }
  }
  return rvl;
}
void CopyScr(void)
{
  for (int y=0;y<16;y++)
    for (int x=0;x<16;x++)
      vis[y][x]=Scr[y][x];
  vis[0][0]=3;
  vis[0][1]=3;
}
void init(void)
{
  P[0].load("p1.imc");
  P[1].load("p2.imc");
  C.load("c.img");
  U[0].load("u1.img");
  U[1].load("u2.img");
  U[2].load("u3.img");
  D[0].load("d1.img");
  D[1].load("d2.img");
  D[2].load("d3.img");
  L[0].load("l1.img");
  L[1].load("l2.img");
  L[2].load("l3.img");
  R[0].load("r1.img");
  R[1].load("r2.img");
  R[2].load("r3.img");
  DM[RED].load("rd.img");
  DM[BLUE].load("bd.img");
  DM[LightMagenta].load("pd.img");
  DM[GREEN].load("gd.img");
  DM[Yellow].load("yd.img");
  DM[LightBlue].load("lbd.img");
}

void init2(void)
{
  Pac.init();
  Rd.init(RED,(125 / 20)*20+6,74),
  Gd.init(GREEN,(170 / 20)*20+6,74),
  Bd.init(BLUE,(125 / 20)*20+6,98),
  Pd.init(LightMagenta,(170 / 20)*20+6,98);
}
void main(void)
{
  init();
  init2();
  CopyScr();
  randomize();
  Ready();
  Bd.Show();
  Rd.Show();
  Gd.Show();
  Pd.Show();
  while ((Key != 27)&&(Psilot<MaxPsilot))
  {
    if (kbhit()) Key=getch();//inportb(0x60);
    switch (Key) {
	case 77:Pos=Right ;break;
	case 75:Pos=Left  ;break;
	case 72:Pos=Up    ;break;
	case 80:Pos=Down  ;break;
    }
    Pac.Go(Pos);
    Bd.Hide();
    Rd.Hide();
    Gd.Hide();
    Pd.Hide();
    Rd.Go(Pac.Gx(),Pac.Gy(),Pac.Gm(),Eaten);
    Gd.Go(Pac.Gx(),Pac.Gy(),Pac.Gm(),Eaten);
    Bd.Go(Pac.Gx(),Pac.Gy(),Pac.Gm(),Eaten);
    Pd.Go(Pac.Gx(),Pac.Gy(),Pac.Gm(),Eaten);
    Bd.Show();
    Rd.Show();
    Gd.Show();
    Pd.Show();
    bar(100,185,130,190,1);
    PrintStr(100,185,long2str(Points),12,1);
    if (ManEaten==True)
    {
      init2();
      ManEaten=False;
      ++(Psilot);
      Ready();
    }
    if (Check()==0)
    {
      CopyScr();
      Ready();
      init2();
    }
    Stop();
    Stop();
    Stop();
  }
  initgraph(0x3);
}
