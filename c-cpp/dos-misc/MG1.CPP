#include <dos.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>
#include <string.h>

#define  MaxX        +150
#define  MinX        -150
#define  RangeX       (float(MaxX-MinX)/ScreenMaxX)
#define  ScreenMaxX   800
#define  ScreenMaxY   (600-25)
#define  Infinity  5E1
  struct Data_errT {
	   float where,I;
	   Data_errT * next ;
	 } ;
  Data_errT Data_errH, *Data_err = &Data_errH;
  int Data_errN = 0;
 float F(float,int);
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
  double Z,X,ScreenRangeX,ScreenRangeY,MaxY,MinY,MaxMinos;
  unsigned I;
  int InfMin,InfMax;
  char *s = (char *)calloc(15,1);
  char * DataS = (char *)calloc(100,1);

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
  for (I=0,X=MinX;(X<=MaxX+RangeX*2);I++,X=I*RangeX+MinX)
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
  for (X=MinX,I=1,Z=0;(X<MaxX);Z+=RangeX*ScreenRangeX,I++,X=I*RangeX+MinX)
  {
    if ((Data_errSrc(I))||(Data_errSrc(I-1)))
    {
      if (Data_errSrc(I))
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
    else line(Round((Z-RangeX*ScreenRangeX)),Round((MaxMinos+ScreenMaxY-(Data[I-1]*ScreenRangeY))),
	 Round((Z)),Round((MaxMinos+ScreenMaxY-(Data[I]*ScreenRangeY))));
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
float F(float X,int I)
{
   if ((X==0)) {
      (*Data_err).where = X;
      (*Data_err).I = I;
      (*Data_err).next = (Data_errT *) calloc(sizeof(Data_errT),1);
      Data_err = (*Data_err).next;
      Data_errN++;
   }
   else return   (1-X*X*X)/(X*X);
  return X;
}

void main(void)
{
  init();
  MinY = 9E30;
  ScreenRangeX  =  float(ScreenMaxX) / (MaxX-MinX);
  GetF();
  ScreenRangeY  =  ScreenMaxY / (MaxY-MinY);
  MaxMinos  =  ScreenRangeY * MinY;
  DrawF();
  DrawMinMax();
  close();
}