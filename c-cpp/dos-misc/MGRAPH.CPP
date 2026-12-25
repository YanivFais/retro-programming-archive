#include <dos.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>
#include <string.h>

//#define  MaxX        +10
double MaxX=+10;
double MinX=-10;
//#define  MinX        -10
//#define  RangeX       0.01
double RangeX = 0.01;
#define  ScreenMaxX   800
#define  ScreenMaxY   (600-25)
#define  Infinity  5E1
#define  BInfinity  5E30
  struct Data_errT {
	   float where,I;
	   Data_errT * next ;
	 } ;
  Data_errT Data_errH, *Data_err = &Data_errH;
  int Data_errN = 0;
 float F(float,char&);
int Round(double R)
{
  if (((ceil(R)-R)<(R-floor(R)))) return ceil(R);
  return int(R);
}
int Data_errSrc(int I)
{
  Data_err = &Data_errH;
  int i =  0;
  while (i<Data_errN)
  {
    if ((*Data_err).I == I) return 1;
    Data_err = (*Data_err).next;
    i++;
  }
  return 0;
}
char * float2Str(float R)
{
  char * S = (char*)calloc(15,1);
  char I;
  sprintf(S,"%f",R);
  I  =  1;
  if (I<strlen(S))
  {
    I = strlen(S);
    do {
      I--;
    } while (S[I]=='0');
    if ((S[I]=='.')||(S[I]=='0')) S[I]=0;
    else                          S[I+1]=0;
  }
  return S;
}

void Doline(int x,int y,int x2,int y2,char color)
{
  int C;
  C=getcolor();
  setcolor(color);
  line(x,y,x2,y2);
  setcolor(C);
}


  float Data[10000/*(MaxX-MinX)*RangeX1+1*/];
  double Z,X,ScreenRangeX,ScreenRangeY,MaxY=-BInfinity,MinY=BInfinity,MaxMinos;
  unsigned I;
  int InfMin,InfMax;
  char *s = (char *)calloc(15,1);
  char * DataS = (char *)calloc(100,1);
  float Ym,Yp;

void init(void)
{
  int graphicsDriver,graphicsMode;
  graphicsDriver = installuserdriver("vesa",NULL);
  graphicsMode = 3;
  initgraph(&graphicsDriver,&graphicsMode,"c:\\compile\\bpascal7\\bgi");
  graphicsMode = graphresult();
  printf("graphics error: %s", grapherrormsg(graphicsMode));
  setfillstyle(1,15);
  bar(0,0,ScreenMaxX,ScreenMaxY);
  setfillstyle(1,1);
  bar(0,ScreenMaxY,ScreenMaxX,ScreenMaxY+25);
  setcolor(15);
  settextstyle(0,0,0);
//  sprintf(s,"%d %d %d",getmaxx(),getmaxy(),getmaxcolor());
//  outtextxy(10,10,s);
}
void GetF(void)
{
  for (I=0,X=MinX;X<=MaxX+RangeX*2;I++,X=I*RangeX+MinX)
  {  /*read function 1 into the array*/
    Data[I] = F(X,I);
    if (Data[I] > Infinity)  { Data[I]  =  Infinity; InfMax++; };
    if (Data[I] < -Infinity)  { Data[I]  =  -Infinity; InfMin--; };
    if (Data[I] > MaxY)  MaxY = Data[I];
    if (Data[I] < MinY)  MinY = Data[I];
  }
}
void DrawF(void)
{
  setcolor(0);
  setlinestyle(3,0,3);
  line(Round(-RangeX*ScreenRangeX),Round((MaxMinos+ScreenMaxY)),Round((ScreenMaxX)),Round((MaxMinos+ScreenMaxY)));
  setlinestyle(0,0,3);
  setcolor(1);
  float Y,y=0;
  char E=0,e=0;
  for (X=MinX,I=1,Z=0;(X<MaxX);Z+=RangeX*ScreenRangeX,I++,X=I*RangeX+MinX)
  {
    E = 0;
    Y = F(X,E);
    if ((E)||(e))
    {
      if (E)
      {
	setlinestyle(3,0,3);
	setcolor(12);
	line(Round((Z-RangeX*ScreenRangeX)),0,
	    Round((Z)),ScreenMaxY);
	setcolor(9);
	sprintf(s,"%s%s%s","AsmY(",float2Str(X),")");
	outtextxy(Round(Z)-30,MaxMinos+ScreenMaxY+1,s);
	strcat(s,"\n");
	strcat(DataS,s);
	setlinestyle(0,0,3);
	setcolor(1);
      }
    }
    else line(Round((Z-RangeX*ScreenRangeX)),Round((MaxMinos+ScreenMaxY-(y*ScreenRangeY))),
	 Round((Z)),Round((MaxMinos+ScreenMaxY-(Y*ScreenRangeY))));
    y = Y;
    e = E;
  }

}
void DrawMinMax(void)
{
  setcolor(1);
  setlinestyle(3,0,3);
  for (Z=0,X=MinX,I=1;(X < MaxX);Z += RangeX*ScreenRangeX,I++,X = I*RangeX+MinX)
  {
    if ((Data[I-1]<Data[I]) && (Data[I+1]<Data[I])&&(!Data_errSrc(I+1))&&(!Data_errSrc(I-1)))
    {
      setfillstyle(1,4);
      setcolor(4);
      circle(Round(Z),Round(MaxMinos+ScreenMaxY-(Data[I]*ScreenRangeY)),2);
      setcolor(2);
      sprintf(s,"%s%s%s%s%s","Max(",float2Str(I*RangeX+MinX),",",float2Str(Data[I]),")");
      outtextxy(Round(Z),Round(MaxMinos+ScreenMaxY-Data[I]*ScreenRangeY),s);
      strcat(s,"\n");
      strcat(DataS,s);
    }
    if ((Data[I-1]>Data[I]) && (Data[I+1]>Data[I])&&(!Data_errSrc(I+1))&&(!Data_errSrc(I-1)) )
    {
      setfillstyle(1,5);
      setcolor(5);
      circle(Round(Z),Round(MaxMinos+ScreenMaxY-(Data[I]*ScreenRangeY)),2);
      setcolor(2);
      sprintf(s,"%s%s%s%s%s","Min(",float2Str(I*RangeX+MinX),",",float2Str(Data[I]),")");
      outtextxy(Round(Z),Round(MaxMinos+ScreenMaxY-Data[I]*ScreenRangeY),s);
      strcat(s,"\n");
      strcat(DataS,s);
    }
    if (((X-RangeX)<0) && (X>=0))
    {
      setcolor(0);
      line(Round(Z-RangeX*ScreenRangeX),0,
	   Round(Z-RangeX*ScreenRangeX),ScreenMaxY);
      setcolor(1);
    }
  }
}
void close(void)
{
  setcolor(15);
  settextstyle(6,HORIZ_DIR,1);
  sprintf(s,"%s%s%s%s%s%s%s%s%s%s","(",float2Str(MinX),",",float2Str(MinY),"),","(",float2Str(MaxX),",",float2Str(MaxY),")");
  outtextxy(0,ScreenMaxY,s);
  getc(stdin);
  closegraph();
  printf("%s",DataS);
  getc(stdin);
}
void check(float M1,float M2)
{
  char e;
  Ym = F(-BInfinity,e);
  Yp = F( BInfinity,e);
  float X = M1,Y;
  MinX = M1; MaxX = M2;
  if (M1==1000)
  {
    if (fabs(Ym)>Infinity) do
    {
      Y = F(X,e);
      X += fabs(X/Infinity)+0.1;
    } while ((fabs(Y)>Infinity));
    else { do
      {
	Y = F(X,e);
	X += fabs(X/Infinity);
      } while (fabs(Y-Ym)<0.1);
      X-=10;
    }
    MinX = X;
    X = M2;
    if (fabs(Yp)>Infinity) do
    {
      Y = F(X,e);
      X -= X/Infinity + 0.1;
    } while ((fabs(Y)>Infinity));
    else { do
      {
	Y = F(X,e);
	X -= X/Infinity;
      } while (fabs(Y-Yp)<0.1);
      X+=10;
    }
    MaxX = X;
  }
  X = MinX;
  do {
    Y = F(X,e);
    if (Y>MaxY) MaxY = Y;
    if (Y<MinY) MinY = Y;
    X += fabs(X/Infinity)+0.1;
  } while (X<MaxX);
  MinX = floor(MinX);
  MaxX = floor(MaxX);
}
float F(float X,char&e)
{
   if ((X+1==0)&&(I>0)) {
/*      (*Data_err).where = X;
      (*Data_err).I = I;
      (*Data_err).next = (Data_errT *) calloc(sizeof(Data_errT),1);
      Data_err = (*Data_err).next;
      Data_errN++;*/
      e = 1;
   }
   else return   ((X*X)/(1+X));
  return X;
}

void DO(int M1=-1000,int M2=1000)
{
  init();
  check(M1,M2);
  RangeX   =   float(MaxX-MinX)/ScreenMaxX;
  ScreenRangeX  =  float(ScreenMaxX) / (MaxX-MinX);
//  GetF();
  ScreenRangeY  =  ScreenMaxY / (MaxY-MinY);
  MaxMinos  =  ScreenRangeY * MinY;
  DrawF();
//  DrawMinMax();
  close();
}
void main(void)
{
  DO(-15,15);
}