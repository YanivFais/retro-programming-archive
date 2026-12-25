#define _DEBUG__GRAPH__3D__H
#define SUCCESS           -2
#define RIGHT             77
#define NO_RIGHT          205
#define UP                72
#define NO_UP             200
#define LEFT              75
#define NO_LEFT           203
#define DOWN              80
#define NO_DOWN           208
#define BREAK             76
#define NO_BREAK          204
#define ESC               129
#define ENTER             28
#define NO_ENTER          156
#define TAB               15
#define NO_TAB            143
#define DISTANT_CHECK     48L
#define MAX_DISTANCE	  2048
#define MIN_DISTANCE      10
#define MAX_HEIGHT	  1024
#define MIN_HEIGHT	  16
#define NOTHING           0
#define WALL_X            1
#define WALL_Y            2
#define NUM_BITMAPS       4
#define VIEW_Y            200
#define VIEW_X            320
#define VIEW_ANGLE        60
#define Deg2Rad(d)        ((float)(d)/57.29577)
#define ROUND             ((1L<<20)/2)
#define Deg6              (int)(6L*VIEW_X/VIEW_ANGLE)
#define Deg30   	  (int)(30L*VIEW_X/VIEW_ANGLE)
#define Deg45   	  (int)(45L*VIEW_X/VIEW_ANGLE)
#define Deg90   	  (int)(90L*VIEW_X/VIEW_ANGLE)
#define Deg135  	  (int)(135L*VIEW_X/VIEW_ANGLE)
#define Deg180  	  (int)(180L*VIEW_X/VIEW_ANGLE)
#define Deg225  	  (int)(225L*VIEW_X/VIEW_ANGLE)
#define Deg270  	  (int)(270L*VIEW_X/VIEW_ANGLE)
#define Deg315  	  (int)(315L*VIEW_X/VIEW_ANGLE)
#define Deg360  	  (int)(360L*VIEW_X/VIEW_ANGLE)

#define MAP_SIZE	  64
#define MAP_WIDTH	  64
#define MAP_HEIGHT	  64
#define MAP_MAX	          MAP_WIDTH*MAP_HEIGHT
#define MAP_XMAX	  MAP_WIDTH*MAP_SIZE
#define MAP_YMAX	  MAP_HEIGHT*MAP_SIZE
#define MAP_XMAXLONG	  (MAP_XMAX*(1L<<16))
#define MAP_YMAXLONG	  (MAP_YMAX*(1L<<16))
#define MAX_X             64
#define MAX_Y             64
#include <conio.h>
#include <grp.h>
#include <math.h>
#include <alloc.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <bios.h>
#include <limits.h>
#include "cmaze.h"
/**/
		typedef struct
		{
			unsigned char r,g,b;
		} RGB_t;

		typedef RGB_t Palette[256];
/**/
#include "pcx.c"
void intro(void);
void init(void);
void close(void);
void Ray_Cast(int,int,int);
char RayY(int x,int y,int angle);
char RayX(int x,int y,int angle);
void Draw(void);
void NewMaze(void);
int  HitTest(int x1,int y1,int angle);
void SetSinCos(int angle);
static void interrupt newint9(...);
void borders(void);
void Bar (unsigned,unsigned,unsigned,unsigned,unsigned char);
long LongX2,LongY2,CosAngle,SinAngle;
long far Tan[Deg360],far invcos[Deg360],far invsin[Deg360],far invtan[Deg360],far xT[Deg360],far yT[Deg360];
long * Sin,* Cos,far Scale[MAX_DISTANCE];
int Height[MAX_DISTANCE];
unsigned char xW[(MAX_Y+1)*(MAX_X+1)],yW[(MAX_Y+1)*(MAX_X+1)];
char far virtual_screen[201][320];
char *bitmap[NUM_BITMAPS];
char *ScreenBuffer,*screen=(char*)MK_FP(0xA000,0);
unsigned virt,x2,y2,Speed=5;
int x=250,y=250,angle=0,longest;
int volatile ScanCode;
void static interrupt (*oldint9)(...);
struct A_RAY {
	  int  Distance,
	       Column,
	       BitMap;
			 } Rays[VIEW_X];
	void RunGame(void)
	{
		int Status;
		 do {
				Status = 0;
				while ((ScanCode!=ESC)&&(Status!=SUCCESS))
				{
				#pragma warn -pre
				int dx,dy,ang2,rv;
				switch (ScanCode) {
					case UP    : {
					 dx=(int)(CosAngle >> 12);
					 dy=(int)(SinAngle >> 12);
					 rv=HitTest(x,y,angle);
					 if(rv == WALL_X)
					 {
						 dx=0;
						 if(angle < Deg180) ang2=Deg90;else ang2=Deg270;
						 rv=HitTest(x,y,ang2);
						}
						if(rv == WALL_Y)
						{
							dy=0;
							if(angle>Deg270 || angle<Deg90) ang2=0;else ang2=Deg180;
							rv=HitTest(x,y,ang2);
							}
							if(rv==NOTHING)
							{
								x+=dx;
								y+=dy;
							}
					 }
					 break;
					case DOWN: {         // move backward
						dx=(int)(CosAngle >> 12);
						dy=(int)(SinAngle >> 12);
						ang2=angle+Deg180;
						if(ang2 >= Deg360)
							ang2-=Deg360;
						rv=HitTest(x,y,ang2);
						if(rv == WALL_X)
						{
							dx=0;
							if(ang2 < Deg180) ang2=Deg90;else ang2=Deg270;
							rv=HitTest(x,y,ang2);
							}
							if(rv == WALL_Y)
							{
								dy=0;
								if(ang2 > Deg270 || ang2 < Deg90) ang2=0;else ang2=Deg180;
								rv=HitTest(x,y,ang2);
							}
							if(rv == NOTHING)
							{
								 x-=dx;
								 y-=dy;
							}
						}
						break;
					case RIGHT : {
							 angle+=Deg6;
							 if(angle>Deg360) angle-=Deg360;
							 SetSinCos(angle);
						 }
						 break;  // turn right
					case LEFT  : {
						angle-=Deg6;
						if(angle<0) angle=Deg360+angle;
						SetSinCos(angle);
					 }
					 break;  //turn left
					case TAB : {
						 borders();
						 while ((ScanCode==NO_TAB)||(ScanCode==TAB)) ; //till keypressed...
					 }
					 break;
					case ENTER :NewMaze(); break;
					case BREAK :angle=angle; break;
				}
				Ray_Cast(x,y,angle);
				Draw();
				if ( ((x/64)==XMazeEnd) && ((y/64)==YMazeEnd-1)) Status = SUCCESS;
			}
			if (Status==SUCCESS)
			{
				SetMode(t80x25x16);
				intro();
				SetMode(g320x200x256);
			}
			if (ScanCode==ESC) Status=ESC;else Status=0;
		} while (Status!=ESC);
  }
void main()
{
  intro();
	init();
	RunGame();
  close();
}
/**/
		void ReadPalette(char *filename,Palette d)
		{
      FILE *f;

			f=fopen(filename,"rb");
      fread(d,sizeof(Palette),1,f);  // read in palette file
      fclose(f);
    }
    void SetAllRgbPalette(Palette d)
		{
			unsigned es;

			es=_ES;
			_ES=FP_SEG((void far*)d);
			_DX=FP_OFF((void far*)d);
      _AX=0x1012;
      _BX=0;
			_CX=256;
      asm int 10h;
      _ES=es;
    }
/**/
	void intro(void)
	{
		puts("\n\n\n\n\n\n\n\n***************************************************************************\n\n");
		puts("                                MAZE 3D by yaniv fais.\n\n");
		puts("use arrow keys to move in maze.");
		puts("ENTER to start \ restart maze.");
		puts("TAB to show map.");
		puts("ESC to quit.");
		puts("Enjoy !!!  \n\n\n\n\n\n\n\n\n***************************************************************************\n");
		getc(stdin);
	}
	void init(void)
	{
		oldint9=getvect(0x09);
		setvect(0x09,newint9);
		SetMode(g320x200x256);
		int i=0,l;
		int ViewWidth=VIEW_X;
		float t,f;
		l=360/VIEW_ANGLE*ViewWidth/4;
		f=Deg2Rad((float)VIEW_ANGLE/ViewWidth);
		t=0;
		Sin=(long *)malloc((sizeof(long)*Deg360)/4+sizeof(long));
		Cos=(long *)malloc(sizeof(long)*VIEW_X);
		for(i=0;i<=l;i++)
		{
			 Sin[i]=((long)(sin(t)*(1L<<16)));
			 t+=f;
		}
		l<<=2;
		t=0;
		for(i=0;i<l;i++)
		{
			if(t==M_PI_2 || t==(3*M_PI_2))
				Tan[i]=LONG_MAX;
			else
				Tan[i]=((long)(tan(t)*(1L<<16)));
			if(Tan[i]==0)
				invtan[i]=LONG_MAX;
			else
				invtan[i]=((long)(1/tan(t)*(1L<<16)));
			if(t==0 || t==M_PI)
				invsin[i]=LONG_MAX;
			else
				invsin[i]=((long)(1/sin(t)*(1L<<20)));
			if(t==M_PI_2 || t==(3*M_PI_2))
				invcos[i]=LONG_MAX;
			else
				invcos[i]=((long)(1/cos(t)*(1L<<20)));
			t+=f;
		}
		t=Deg2Rad(-30.0);
		for (i=0;i<ViewWidth;i++)
		{
			Cos[i]=((long)(cos(t)*(1L<<14)));
			t+=f;
		}
		for(i=0;i<1920;i++)
		{
			 yT[i]=MAP_SIZE*Tan[i];     // pre-calc 64*tan
			 xT[i]=MAP_SIZE*invtan[i];  // pre-calc 64/tan
		}
		Height[0]=0;
		Scale[0]=0;
		int HS=10000;
		for(i=1;i<MAX_DISTANCE;i++)
		{
			Height[i]=(HS/i)&0xfffe;
			Scale[i]=64*65536L/Height[i];
			if(Height[i] > MAX_HEIGHT)
				Height[i]=MAX_HEIGHT;
		}
		Palette pal;
		PcxImage pcx;

		ReadPalette("A.Pal",pal);
		SetAllRgbPalette(pal);

		PcxLoadImage("A0.PCX",&pcx);
		TransposeBitmap(pcx.bitmap,pcx.width,pcx.height);
		bitmap[1]=pcx.bitmap;
		PcxLoadImage("A1.PCX",&pcx);
		TransposeBitmap(pcx.bitmap,pcx.width,pcx.height);
		bitmap[2]=pcx.bitmap;
		PcxLoadImage("A2.PCX",&pcx);
		TransposeBitmap(pcx.bitmap,pcx.width,pcx.height);
		bitmap[3]=pcx.bitmap;

		ScreenBuffer=(char *)MK_FP(FP_SEG(virtual_screen),FP_OFF(virtual_screen));//(char *)malloc((long)VIEW_X*VIEW_Y);
		assert(ScreenBuffer!=NULL);
		directvideo=0;
		virt = FP_SEG(ScreenBuffer)+1;
		NewMaze();
		SetSinCos(angle);
		Ray_Cast(x,y,angle);
		Draw();
	}
	void NewMaze(void)
	{
		char MapCode;
		int i,j,pos;
		for(i=0;i<sizeof(xW);xW[i] = 0,yW[i]=0,i++);
		CreateMazeFile("world0.map");
		LoadMazeFile("world0.map");
		x = (XMazeBegin) * 64 + 20;
		y = (YMazeBegin+1) * 64 + 20;
		for(i=0;i<MAP_HEIGHT;i++)
			for(j=0;j<MAP_WIDTH;j++)
			{
				pos=(i*MAP_WIDTH)+j;
				MapCode=Maze[i][j];
				if (MapCode)
				{
					xW[pos]=MapCode;
					xW[pos+1]=MapCode;
					yW[pos]=MapCode;
					yW[pos+MAP_WIDTH]=MapCode;
				}
			}
		}
	void close(void)
	{
		SetMode(t80x25x16);
		setvect(0x09,oldint9);
		free(Sin);
		free(Cos);
		free(ScreenBuffer);
		for (int i=0;i<NUM_BITMAPS;i++)
			free(bitmap[i]);
	}

	void Ray_Cast(int x1,int y1,int alpha)
	{
		long Ray,yRay,dx,dy;
		int BM,BMy;
		unsigned int Colmn,yColmn;
		alpha-=Deg30;
		longest = 0;
		for (int i=0;i<VIEW_X;i++,alpha++)
		{
			if (alpha<0) alpha+=Deg360;
			alpha%=Deg360;
			Ray=LONG_MAX;
			if(alpha!=Deg90 && alpha!=Deg270)
			{
				BM=RayX(x1,y1,alpha);
				if(BM)  // a wall?
				{
					 Colmn=(unsigned)(LongY2>>16)&0x3F;
					 if (x2 < x1)
							Colmn=63-Colmn;
					 dx=((long)x2-x1);
					Ray=((unsigned long)dx*invcos[alpha]) >> 14;
				 }
			 }
			 if(alpha!=0 && alpha!=Deg180)
			 {
					BMy=RayY(x1,y1,alpha);  //y's bit map..
					if(BMy)	                          // a wall?
					{
						yColmn=(unsigned)(LongX2 >> 16)&0x3F;
						if (y2 > y1)
							yColmn=63-yColmn;
						dy=((long)y2-y1);
						yRay=((unsigned long)dy*invsin[alpha]) >> 14;
						if(yRay < Ray)
						{
							Ray=yRay;
							BM=BMy;
							Colmn=yColmn;
						}
					}
				}

				if(Colmn < 64)
				{
					Ray*=Cos[i];
					Ray+=ROUND;
					int distance=(int)(Ray>>20);
					if(distance < MIN_DISTANCE)
					distance=MIN_DISTANCE;
					if(distance >= MAX_DISTANCE)
					distance=MAX_DISTANCE-1;
/*      unsigned char Sy=Height[distance];
			if (Sy==0) Sy=15;
			if (200-Sy<0) Sy=0;
			else Sy=(200-Sy)/2;
			if (!stat) DrawLineV(i,Sy,200-Sy,Color,virt);*/
					Rays[i].Distance=distance;
					Rays[i].BitMap=(BM&0x3F);
					Rays[i].Column=Colmn;
					if(distance > longest)
					longest=distance;
				}
			}
		}

	char RayX(int x,int y,int angle)
	{
		 char S;
		 int  I;
		 int  xL,dx;
		 long yL;
		 long dy;

		 xL=x&0xFFC0;
		 dy=yT[angle];
		 if(angle>Deg270 || angle<Deg90)
		 {
			 xL+=MAP_SIZE;
			 dx=MAP_SIZE;
		 }
		 else
		 {
				dx=-MAP_SIZE;
				dy=-dy;
		 }
		 yL=(((long)xL-(long)x)*Tan[angle])+((long)y<<16);
		 while(1)
		 {
			 if(xL<0 || xL>MAP_XMAX ||
					yL<0 || yL>MAP_YMAXLONG)
						 break;
			 I=((yL>>16)&0xffc0)+(xL>>6);  // y/64*64+x/64
			 if((xW[I])!=0) // a wall?
			 {
				 x2=xL;
				 LongY2=yL;
				 return xW[I];
			 }
			 xL+=dx;	// next x (fixed at +64 or -64)
			 yL+=dy;
		 }
		 return NOTHING;   // Return that no wall was found
	}

	char RayY(int x,int y,int angle)
	{
		 char    S;
		 int     I;
		 int     yL,dy;
		 long    xL;
		 long    dx;

		 yL=y&0xFFC0;
		 dx=xT[angle];
		 if(angle<Deg180)
		 {
				yL+=MAP_SIZE;
				dy=MAP_SIZE;
		 }
		 else
		 {
			 dy=-MAP_SIZE;
			 dx=-dx;
		 }
		 xL=(((long)yL-(long)y)*invtan[angle])+((long)x<<16);
		 while(1)
		 {
			 if(xL<0 || xL>MAP_XMAXLONG ||
					yL<0 || yL>MAP_YMAX)
							break;
			 I=(yL&0xFFC0)+(xL >> (16+6));  // Y/64*64+X/64
			 if((yW[I])!=0)  // a wall?
			 {
				 LongX2=xL;
				 y2=yL;
				 return yW[I];
			 }
			 xL+=dx;
			 yL+=dy;
		 }
		 return NOTHING;
	}
	void Draw(void)
	{
		unsigned ceiling;
		long scaler,bmpofs;
		char *Display,*A,*bmp;
		int i,k,hgt,row;
		hgt=Height[longest];
		if(hgt < VIEW_Y)
		{
			 row=(VIEW_Y-hgt)>>1;
			 ceiling=320*(row+hgt);//+(320-VIEW_X)/2; (zero here...)
			 Display=ScreenBuffer;//(char *)MK_FP(virt,0);
			 for(i=0;i<row;i++)
			 {
				 memset(Display,8,VIEW_X);
				 memset(Display+ceiling,154,VIEW_X);
				 Display+=VIEW_X;
				}
			}
			for(i=0;i<VIEW_X;i++)
			{
				Display=ScreenBuffer+i;
				bmp=bitmap[Rays[i].BitMap];
				bmp+=(Rays[i].Column<<6);
				hgt=Height[Rays[i].Distance];
				row=(VIEW_Y-hgt)>>1;
				bmpofs=0;
				scaler=Scale[Rays[i].Distance];
				if (row < 0)
				{
					hgt+=row<<1;
					for(k=row;k<0;k++)
					bmpofs+=scaler;
				}
				else
					Display+=320*row; // make it 320 (actualy the start of the line)
				for(k=0;k<hgt;k++)
				{
					*Display=*(bmp+(unsigned)(((0xffff0000L&bmpofs)>>(16))));
					Display+=VIEW_X;
					bmpofs+=scaler;
				}
			}

			Display=ScreenBuffer;//(char *)MK_FP(virt,0);
			A=screen;
			for(i=0;i<VIEW_Y;i++)
			{
				memcpy(A,Display,VIEW_X);
				A+=320;
				Display+=VIEW_X;
			}
		}

	int HitTest(int x1,int y1,int angle)
	{
	 int rvl;
   unsigned long distance,ydistance;
   int dx,dy;
		 distance=LONG_MAX;
		 if(angle==Deg45 || angle==Deg135 ||
				angle==Deg225 || angle==Deg315)
					 angle++;
		 if(angle!=Deg90 && angle!=Deg270)
		 {
			 if(RayX(x1,y1,angle))
			 {
					dx=(x2-x1);
					distance=((unsigned long)dx*invcos[angle])>>14;
					rvl=WALL_X;
			 }
		 }
		 if(angle!=0 && angle!=Deg180)
		 {
			 if(RayY(x1,y1,angle))
			 {
					dy=(y2-y1);
					ydistance=((unsigned long)dy*invsin[angle])>>14;
					if(ydistance < distance)
					{
						distance=ydistance;
						rvl=WALL_Y;
					}
			 }
		 }

		 if(rvl)
		 {
			 distance*=Cos[VIEW_X/2];
			 distance+=ROUND;
			 distance>>=20;
			 if(distance > DISTANT_CHECK)
					rvl=NOTHING;
		 }
		 return rvl;
	}
	void SetSinCos(int angle)
	{
		if (angle > Deg270)
		{
			SinAngle=(- *(Sin-angle+Deg360));
			CosAngle=(*(Sin+angle-Deg270));
		}
		else if (angle > Deg180)
		{
			SinAngle=(- *(Sin+angle-Deg180));
			CosAngle=(- *(Sin-angle+Deg270));
		}
		else if (angle > Deg90)
		{
			SinAngle=(*(Sin-angle+Deg180));
			CosAngle=(- *(Sin+angle-Deg90));
		}
		else
		{
			 SinAngle=(*(Sin+angle));
			 CosAngle=(*(Sin-angle+Deg90));
		}
	}

	void borders(void)
	{
		for (unsigned i=0;i<=((unsigned)320*200);i+=2)
			poke(0xA000,i,0);//Bar(0,0,320,200,0);
		int X = x/64,Y = y/64;
		for (int a=0,y=0;a<MAX_Y;a++,y+=(200/(MAX_Y)))
			for (int b=0,x=0;b<MAX_X;b++,x+=(320/(MAX_X))) {
				int Color;
				switch (Maze[a][b]) {
						case Path : Color = 0;   break;
						case Wall : Color = 200; break;
						case Begin: Color = 30;  break;
						case End  : Color = 175; break;
				}
				if ((a==Y)&&(b==X)) Color = 250;
					Bar(x,y,x+(320/(MAX_X)),y+(200/(MAX_Y)),Color);
			}
	}
	void Bar (unsigned x1,unsigned y1,unsigned x2,unsigned y2,unsigned char Color)
	{
		for (;y1<=y2;y1++)
			for (int x=x1;x<=x2;x++)
				pokeb(0xA000,x+y1*320,Color);
	}
	static void interrupt newint9(...)
	{
		 register char ch;
		 ScanCode=inp(0x60);
		 ch=inp(0x61);
		 outp(0x61,(ch|0x80));
		 outp(0x61,ch);
		 outp(0x20,0x20);
		 if(ScanCode == NO_RIGHT || ScanCode == NO_LEFT ||
				ScanCode == NO_UP || ScanCode == NO_DOWN ||
				ScanCode == NO_BREAK || ScanCode == NO_ENTER || ScanCode==NO_TAB)
					ScanCode=0;
	}

