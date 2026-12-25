/*
  This program plays against user a game of Tic-Tac-Toe..
  The source code is very wasty but I don't see any point in optimizing him
  since this is only a game of TTT
*/
#include <dos.h>
#include <mcga.h>
#include <mouse.h>
#include <stdio.h>
#include <conio.h>
#include <mem.h>


#include <stdlib.h>
#include <alloc.h>

#define COPY(d,s) memcpy(d,s,sizeof(d))
#define NOT(Who) (Who==USER) ? (CPU) : (USER)
#define USER 'X'
#define NON  ' '
#define CPU  'O'
#define DONT  0
#define OK    1
#define NoCanDo  -10
#define BoardMaxX  3
#define BoardMaxY  3
#define ScreenMaxX  319
#define ScreenMaxY  199
#define BlockX ScreenMaxX/BoardMaxX
#define BlockY ScreenMaxY/BoardMaxY
typedef char GameBoard[BoardMaxY][BoardMaxX];
typedef struct {
		 char x,y;  //coords.
	       } POINT;
typedef struct OPTION {
		  struct OPTION *next[9];  // what next ?
		  char turn; //which turn ?
		  POINT xy;   //where we did
		  char Who;  //who did ?
		  int points;  // is it good ?
		  float avg; //the average of the nexts...
	       } ;                                                            //it's the name of the structure dummy.. how can I comment on it ?
struct MOVE {
	      POINT xy; //coord..
	      char Who; //who
	    };
  SCREEN vga(MCGA);
  GameBoard board;
  int plan=0;
  class GRAPHICS {
    struct { int x,y; } xy[4][4];
   public:
    GRAPHICS(void);
    void ShowScreen(void);
  } gfx;
 OPTION root;

void main(void)
{
 int Must(int,POINT&);
 void PlayCPU(int,OPTION&);
 MOUSE mouse(2,1);
 if (msstatus==0xFF) return;
 char x,y,buttons,turn=1,GameOver=NON,whobegins=USER,finish;
 int MaxX,MaxY,mbutton;
  mouse.show();
  whobegins=CPU;
  do {
    mouse_cursor_x_type();
    GameOver=NON;
    turn=1;
    for (y=0;y<BoardMaxY;y++)
      for (x=0;x<BoardMaxX;x++)
	board[y][x]=NON;
    mouse.hide();
    gfx.ShowScreen();
    mouse.show();
    while ((mbutton!=MLEFTB)&&(turn<9)&&(GameOver==NON))
    {
      if (((whobegins==CPU)&&(turn%2==0))||((whobegins==USER)&&(turn%2==1))) {
	PlayCPU(turn,root);
	mouse.hide();
	gfx.ShowScreen();
	mouse.show();
	turn++;
      }
      mouse.get(MaxX,MaxY,mbutton);
      x = MaxX/(BlockX);
      y = MaxY/(BlockY);
      if (mbutton==MRIGHTB) {
	if (board[y][x]==NON) {
	  (board[y][x]=USER);
	  mouse.hide();
	  gfx.ShowScreen();
          mouse.wait();
	  mouse.show();
	  turn++;
	}
      }
    }
    mouse_cursor_reg();
    mouse.hide();
    gfx.ShowScreen();
    mouse.show();
    getch();
    mouse.hide();
    bar(58,28,258,48,0); //winner bar
    bar(58,68,258,138,0);bar(60,70,260,140,15);  //big bar (with shadow)
    bar(68,73,248,88,0);bar(70,75,250,90,7); PrintStr(75,80,"NEW GAME  :  USER BEGINS",15,0);
    bar(68,93,248,108,0);bar(70,95,250,110,7); PrintStr(75,100,"NEW GAME  :  COMPUTER BEGINS",15,0);
    bar(68,113,248,128,0);bar(70,115,250,130,7); PrintStr(75,120,"QUIT",15,0);
    mouse.setx(140,500);
    mouse.sety(70,140);
    mouse.show();
    int choosen=0;
    while (choosen==0) {
      mouse.get(MaxX,MaxY,mbutton);
      if ((mbutton==MRIGHTB)&&(MaxX>70)&&(MaxX<250)&&(MaxY>75)&&(MaxY<90)) choosen=1;
      if ((mbutton==MRIGHTB)&&(MaxX>70)&&(MaxX<250)&&(MaxY>95)&&(MaxY<110)) choosen=2;
      if ((mbutton==MRIGHTB)&&(MaxX>70)&&(MaxX<250)&&(MaxY>115)&&(MaxY<130)) choosen=3;
      switch (GameOver) {
	case NON :PrintStr(75,35,"PLEASE DON'T GO !!!",random(256),random(0));break;
	case CPU :PrintStr(72,35,"YOU LOST TO A COMPUTER !! HA-HA",random(256),random(0));break;
	case USER:PrintStr(75,35,"YOU WON !!   CONGRATULATIONS...",random(256),random(0));break;
      }
      Stop();
    }
    finish=DONT;
    switch (choosen) {
      case 1:whobegins=USER;break;
      case 2:whobegins=CPU;break;
      case 3:finish=OK;break;
    }
    mouse.setx(0,640);
    mouse.sety(0,200);
    mouse.wait();
  } while (finish!=OK);
}
  // there is something here...
  MOVE moves[9];

void PlayCPU(int turn,OPTION&root)
{
  float CheckMove(int turn,OPTION&base,int points,int Who,GameBoard board);
  void MakeUpYourCPU(OPTION&base,int turn);
  int points=0;
  if (!plan) {
    memset((void*)&root,0,sizeof(root));
    points=CheckMove(turn,root,points,NOT(CPU),board);
    MakeUpYourCPU(root,turn);
    plan=1;
  }
  if (plan) {
      int mt=2;
      while ((mt<turn)&&(plan)) {
	if ((board[moves[mt].xy.y][moves[mt].xy.x]!=moves[mt].Who)) plan=0;
	mt++;
      }
      if (!plan) {
	points=0;
	memset(&root,0,sizeof(root));
	root.xy.x=4;root.xy.y=4;
	CheckMove(turn,root,points,NOT(CPU),board);
	MakeUpYourCPU(root,turn);
	plan=1;
      }
      board[moves[turn].xy.y][moves[turn].xy.x]=CPU;
  }
  else {
  }
}
  void FreeAll(OPTION&base)
  {
    for (int i=0;i<9;i++)
      if (base.next[i]) FreeAll((*base.next[i]));
    for (i=0;i<9;i++)
      if (base.next[i]) { free(base.next[i]); base.next[i]=NULL; }
  }
  void MakeUpYourCPU(OPTION&base,int turn)
  {
    float rvl=-1e20;
    int num=0;
    for (int i=0;i<9;i++)
      if (base.next[i]!=NULL) if ((*base.next[i]).avg>=rvl) { rvl=(*base.next[i]).avg; num=1; };
    for (    i=0;i<9;i++)
      if (base.next[i]!=NULL)
	if (((*base.next[i]).avg<rvl)||(num==0)) {
	  FreeAll(*base.next[i]);
	  free((void *)base.next[i]);
	  base.next[i]=NULL;
	}
	else {
	  moves[turn].xy.x=(*base.next[i]).xy.x;
	  moves[turn].xy.y=(*base.next[i]).xy.y;
	  moves[turn].Who=(*base.next[i]).Who;
	  MakeUpYourCPU(*base.next[i],turn+1);
	  FreeAll(*base.next[i]);
	  free((void *)base.next[i]);
	  base.next[i]=NULL;
	  num=0;
	}
  }
  void SetNext(char x,char y,int Who,int points,int turn,OPTION*base)
  {
    (board[y][x]=NOT(Who));
    if (((*base).next[y*3+x]=(OPTION*)malloc(sizeof(OPTION)))==NULL) exit(-1);
    memset(((*base).next[y*3+x]),0,sizeof(OPTION));
    if (turn==2) {
      long i=coreleft();
      i++;
    }
    (*(*base).next[y*3+x]).xy.x=x;
    (*(*base).next[y*3+x]).xy.y=y;//xy
    (*(*base).next[y*3+x]).points = points;
    (*(*base).next[y*3+x]).turn = turn;
    (*(*base).next[y*3+x]).Who=NOT(Who);
  }
  float CheckMove(int turn,OPTION&base,int points,int Who,GameBoard board)
  {
    int Must(char Who,POINT&where,GameBoard board);
    POINT xy;
    char x,y,num=0;
    int DidIt=1;
    float mpoints=0;
    if (turn>1) {
      if ((Must(NOT(Who),xy,board)==2)&&(DidIt)) {  //hey,,,this means someone is winning...
	 x=xy.x;y=xy.y;
	 SetNext(x,y,Who,points,turn,&base);
	 if (Must(CPU,xy,board)==3) points+=2;
	 if (Must(USER,xy,board)==3) points=-1*(20-points);
	 points++;num++;
	 mpoints=points;
	 board[y][x]=NON;
	 DidIt=0;
      }
      else if ((Must(Who,xy,board)==2)&&(DidIt))  {// is there a threath ?
	 points++;num++;
	 SetNext(xy.x,xy.y,Who,points,turn,&base);
	 mpoints+=CheckMove(turn+1,(*base.next[xy.y*3+xy.x]),points,NOT(Who),board);
	 DidIt=0;
      }
      else for (y=0;y<BoardMaxY;y++)
	for (x=0;x<BoardMaxX;x++) {
	  if ((board[y][x]==NON)&&(DidIt)) {    //need 2 rescan all
	     if (Who==USER) points++;
	     SetNext(x,y,Who,points,turn,&base);
	     mpoints+=CheckMove(turn+1,(*base.next[y*3+x]),points,NOT(Who),board);
	     num++;
	     if (turn==9) DidIt=0;else DidIt=1;
	   }
	 }
    }
    else {
      x=rand()%3;
      y=rand()%3;  //doing some random things at beginning,don't have any data what so ever...
      board[y][x]=CPU;
    }
    if (num) base.avg=mpoints/num;else base.avg=0;
    if (base.xy.y+base.xy.x<=6) board[base.xy.y][base.xy.x]=NON;
    return mpoints;
  }
int Must(char Who,POINT&where,GameBoard board)
{
  char count,x,y;
  for (y=0;y<BoardMaxY;y++) {
    for (count = 0,x=0;x<BoardMaxX;x++) if (board[y][x]==Who) count++;
    if (count==3) return count;
  }
  for (x=0;x<BoardMaxX;x++) {
    for (count=y=0;y<BoardMaxY;y++) if (board[y][x]==Who) count++;
    if (count==3) return count;
  }
  for (x=y=count=0;x<BoardMaxX;x++,y++) if (board[y][x]==Who) count++;
  if (count==3) return count;
  for (y=count=0,x=2;y<BoardMaxX;x--,y++) if (board[y][x]==Who) count++;
  if (count==3) return count;
  for (y=0;y<BoardMaxY;y++) {
    for (count = 0,x=0;x<BoardMaxX;x++) if (board[y][x]==Who) count++;else { where.x=x;where.y=y;};
    if ((count==2)&&(board[where.y][where.x]==NON)) return count;
  }
  for (x=0;x<BoardMaxX;x++) {
    for (count=y=0;y<BoardMaxY;y++) if (board[y][x]==Who) count++;else { where.x=x;where.y=y;};
    if ((count==2)&&(board[where.y][where.x]==NON)) return count;
  }
  for (x=y=count=0;x<BoardMaxX;x++,y++) if (board[y][x]==Who) count++;else { where.x=x;where.y=y;};
  if ((count==2)&&(board[where.y][where.x]==NON)) return count;
  for (y=count=0,x=2;y<BoardMaxX;x--,y++) if (board[y][x]==Who) count++;else { where.x=x;where.y=y;};
  if ((count==2)&&(board[where.y][where.x]==NON)) return count;

  return 0;
}
void GRAPHICS::GRAPHICS(void)
{
   xy[0][0].x=0;xy[0][0].y=0;
   xy[0][1].x=BlockX;xy[0][1].y=0;
   xy[0][2].x=2*(BlockX);xy[0][2].y=0;
   xy[0][3].x=ScreenMaxX;xy[0][3].y=0;
   xy[1][0].x=0;xy[1][0].y=BlockY;
   xy[1][1].x=BlockX;xy[1][1].y=BlockY;
   xy[1][2].x=2*(BlockX);xy[1][2].y=BlockY;
   xy[1][3].x=ScreenMaxX;xy[1][3].y=BlockY;
   xy[2][0].x=0;xy[2][0].y=2*(BlockY);
   xy[2][1].x=BlockX;xy[2][1].y=2*(BlockY);
   xy[2][2].x=2*(BlockX);xy[2][2].y=2*(BlockY);
   xy[2][3].x=ScreenMaxX;xy[2][3].y=2*(BlockY);
   xy[3][0].x=0;xy[3][0].y=ScreenMaxY;
   xy[3][1].x=BlockX;xy[3][1].y=ScreenMaxY;
   xy[3][2].x=2*(BlockX);xy[3][2].y=ScreenMaxY;
   xy[3][3].x=ScreenMaxX;xy[3][3].y=ScreenMaxY;
}
void GRAPHICS::ShowScreen(void)
{
  bar(0,0,ScreenMaxX,ScreenMaxY,1);
     //  ------ lines
  line(xy[0][0].x,xy[0][0].y,xy[0][3].x,xy[0][3].y,15);
  line(xy[1][0].x,xy[1][0].y,xy[1][3].x,xy[1][3].y,15);
  line(xy[2][0].x,xy[2][0].y,xy[2][3].x,xy[2][3].y,15);
  line(xy[3][0].x,xy[3][0].y,xy[3][3].x,xy[3][3].y,15);
    // ||||| lines
  line(xy[0][0].x,xy[0][0].y,xy[3][0].x,xy[3][0].y,15);
  line(xy[0][1].x,xy[0][1].y,xy[3][1].x,xy[3][1].y,15);
  line(xy[0][2].x,xy[0][2].y,xy[3][2].x,xy[3][2].y,15);
  line(xy[0][3].x,xy[0][3].y,xy[3][3].x,xy[3][3].y,15);
  for (char y=0;y<BoardMaxY;y++)
    for (char x=0;x<BoardMaxX;x++) {
      if (board[y][x]==USER) {
	line(xy[y][x].x,xy[y][x].y,xy[y+1][x+1].x,xy[y+1][x+1].y,15);
	line(xy[y+1][x].x,xy[y+1][x].y,xy[y][x+1].x,xy[y][x+1].y,15);
      }
      if (board[y][x]==CPU) ellipse(xy[y][x].x+BlockX/2,xy[y][x].y+BlockY/2,BlockX/2,BlockY/2,14);
    }
}
