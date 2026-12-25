/*
  This program plays against user a game of Tic-Tac-Toe..
  The source code is very wasty but I don't see any point in optimizing it
  since this is only a game of TicTacToe
  Programmed by Yaniv Fais
*/
#include <dos.h>
#include <mcga.h>
#include <mouse.h>
#include <stdio.h>
#include <conio.h>
#include <mem.h>
#include <float.h>
#include <stdlib.h>
#include <alloc.h>

#define COPY(d,s) memcpy(d,s,sizeof(d))
#define NOT(Who) (Who==USER) ? (CPU) : (USER)
#define USER 'X'
#define NON  ' '
#define CPU  'O'
#define DONT  0
#define OK    1
#define BoardMaxX  3
#define BoardMaxY  3
#define MaxOptions 9
#define ScreenMaxX  319
#define ScreenMaxY  199
#define BlockX ScreenMaxX/BoardMaxX
#define BlockY ScreenMaxY/BoardMaxY


typedef char GameBoard[BoardMaxY][BoardMaxX];
typedef struct {
		 char x,y;  //coords.
	       } POINT;
typedef struct OPTION {
		  struct OPTION *next[MaxOptions];  // what next ?
		  char turn; //which turn ?
		  POINT xy;   //where we did
		  char Who;  //who did ?
		 // float points;  // is it good ?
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
  MOVE moves[MaxOptions];
  MOUSE mouse(2,1);

void main(void)
{
 int Play(int);
 int finish(int);
  int x=USER;
  if (msstatus==0xFF) return;
  mouse.show();
  _control87 (MCW_EM, MCW_EM);
  _clear87();
  do {
    x=Play(x);
  } while ((x=finish(x))!=OK);
}

  int Play(int WhoBegins)
  {
   void PlayCPU(int,OPTION&);
   int Must(char,POINT&,GameBoard);
    char x,y,buttons,turn=1,GameOver=NON;
    int MaxX,MaxY,mbutton;
    //reset
    mouse_cursor_x_type();
    plan=0;
    memset((void*)&moves,0,sizeof(moves));
    memset((void*)&board,NON,sizeof(board));
    //show
    mouse.hide();
    gfx.ShowScreen();
    mouse.show();
    //main loop
    while ((mbutton!=MLEFTB)&&(turn<MaxOptions+1)&&(GameOver==NON))
    {
      if (((WhoBegins==CPU)&&(turn%2==1))||((WhoBegins==USER)&&(turn%2==0))) {
	PlayCPU(turn,root); //computer's turn
	mouse.hide();
	gfx.ShowScreen();  //reshow
	mouse.show();
	turn++;
	POINT pnt;
	if (Must(CPU,pnt,board)==3) GameOver=CPU; // is game over ?
      }
      mouse.get(MaxX,MaxY,mbutton);
      x = MaxX/(BlockX);
      y = MaxY/(BlockY);
      if (mbutton==MRIGHTB) { // if user presses...
	if (board[y][x]==NON) { // and it's ok...
	  (board[y][x]=USER);
	  mouse.hide();
	  gfx.ShowScreen(); //reshow
	  mouse.wait();
	  mouse.show();
	  POINT pnt;
	  if (Must(USER,pnt,board)==3) GameOver=USER; //is game over ?
	  turn++;
	}
      }
    }
    return GameOver; //result
  }
  int finish(int GameOver)
  {
    int MaxX,MaxY,mbutton,finish1;
    mouse_cursor_reg();
    mouse.hide();
    gfx.ShowScreen();  //show
    mouse.show();
    do mouse.get(MaxX,MaxY,mbutton); while (mbutton==0); //wait 4 click
    mouse.wait();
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
    finish1=DONT; // after waiting 4 choice - what is that choice...
    switch (choosen) {
      case 1:finish1=USER;break;
      case 2:finish1=CPU;break;
      case 3:finish1=OK;break;
    }
    mouse.setx(0,640);
    mouse.sety(0,200);
    mouse.wait();
    return finish1; //well,what did he choose ?
  }
  void PlayCPU(int turn,OPTION&root) //computers play
  {
    float CheckMove(int turn,OPTION&base,int points,char Who,GameBoard board,int&);
    void MakeUpYourCPU(OPTION&base,int turn);
    int points=0;
	{ // if not
	  points=0;
	  memset(&root,0,sizeof(root));
	  root.xy.x=4;root.xy.y=4;
	  CheckMove(turn,root,points,CPU,board,turn); // re plan
	  plan=1;
	}
	board[moves[turn].xy.y][moves[turn].xy.x]=CPU; //set option
/*    if (!plan) { //no plan yet
      memset((void*)&root,0,sizeof(root));
      CheckMove(turn,root,points,CPU,board,turn); //set plan
      if (turn!=1) plan=1; //in 1st turn don't have a plan 4 hole game yet...
    }
    if (plan) {  //there is a plan
	int mt=2;
	while ((mt<turn)&&(plan)) { // doe's the board matches plan ?
	  if ((board[moves[mt].xy.y][moves[mt].xy.x]!=moves[mt].Who)) plan=0;
	  mt++;
	}
	if (!plan) { // if not
	  points=0;
	  memset(&root,0,sizeof(root));
	  root.xy.x=4;root.xy.y=4;
	  CheckMove(turn,root,points,CPU,board,turn); // re plan
	  plan=1;
	}
	board[moves[turn].xy.y][moves[turn].xy.x]=CPU; //set option
    }*/
  }
  float CheckMove(int turn,OPTION&base,int points,char Who,GameBoard board,int&real_turn)
  {
   int Must(char Who,POINT&where,GameBoard board);
   void FreeAll(OPTION&base);
   void MakeUpYourCPU(OPTION&base,int turn);
   void SetNext(char x,char y,char Who,int turn,OPTION*base);
    POINT xy;
    char x,y,num=0,i;
    int DidIt=1,prev=1;
    float mpoints=0,temp;
    if (Who==CPU) i=1;else i=0;
    if (turn>1) {
      if ((Must(Who,xy,board)==2)&&(DidIt)) {  //hey,,,this means someone is winning...
	 x=xy.x;y=xy.y;
	 SetNext(x,y,Who,turn,&base);
	 points++;num++;
	 if (Must(CPU ,xy,board)==3) points=+21*points; //set points 4 win
	 if (Must(USER,xy,board)==3) points=-20*points; //set points 4 lose
	 mpoints=points; // return val
	 board[y][x]=NON;
	 DidIt=0;
	 /*if (turn==real_turn) */MakeUpYourCPU(base,turn); //only at 1st-2 save time
      }
      else if ((Must(NOT(Who),xy,board)==2)&&(DidIt))  {// is there a threath ?
	 SetNext(xy.x,xy.y,Who,turn,&base);
	 temp=CheckMove(turn+1,(*base.next[xy.y*3+xy.x]),points+1,NOT(Who),board,real_turn); //check what might happen at next move...
	/* if (temp!=0) */{ num++; mpoints+=temp; } //nothing happend
	 DidIt=0;
	/* if (turn==real_turn) */MakeUpYourCPU(base,turn); //2 save time (this frees mem)
      }
      else for (y=0;y<BoardMaxY;y++)
	for (x=0;x<BoardMaxX;x++) {
	  if ((board[y][x]==NON)&&(DidIt)) {    //need 2 rescan all
	     SetNext(x,y,Who,turn,&base);
	     temp=CheckMove(turn+1,(*base.next[y*3+x]),points+i,NOT(Who),board,real_turn); //check what might happen at next move...
	     if ((mpoints<0)&&(Who==CPU)) prev=0; //if we had "lost" before & that could have been prevented then it wasn't ment 2 b
	   /*  if (temp!=0)*/ { num++; mpoints+=temp; } // if nothing happend
	     if (turn==MaxOptions) DidIt=0;else DidIt=1; //if this is the end than don't do more
	     /*if (turn==real_turn)*/ MakeUpYourCPU(base,turn); //2 save time - only at 1st free mem
	   }
	 }
    }
    else {  //if turn=1 then random
      x=rand()%3;
      y=rand()%3;  //doing some random things at beginning,don't have any data what so ever...
      moves[turn].xy.y=y; //change ..!!
      moves[turn].xy.x=x; //change ..!!
    }
    if ((num)&&(prev)) base.avg=mpoints/num;else base.avg=0; //set data
    if ((base.xy.y+base.xy.x<=6)&&(turn>real_turn)) board[base.xy.y][base.xy.x]=NON; //erase
    return base.avg; //is it good ?
  }
  void FreeAll(OPTION&base) //frees mem of all the base and nexts
  {
    for (int i=0;i<MaxOptions;i++)
      if (base.next[i]) FreeAll((*base.next[i]));
    for (i=0;i<MaxOptions;i++)
      if (base.next[i]) { free(base.next[i]); base.next[i]=NULL; }
  }
  void MakeUpYourCPU(OPTION&base,int turn) //choose the best option
  {
    float rvl=-1E20;
    int num=0;
    for (int i=0;i<MaxOptions;i++)  //what is the best option ?
      if (base.next[i]!=NULL) if ((*base.next[i]).avg>=rvl) { rvl=(*base.next[i]).avg; num=1; };
    for (    i=0;i<MaxOptions;i++)
      if (base.next[i]!=NULL)
	if (((*base.next[i]).avg<rvl)||(num==0)) { //if this isn't the best
	  FreeAll(*base.next[i]); //then free
	  free((void *)base.next[i]);
	  base.next[i]=NULL;
	}
	else { // if it is the best then set the move
	  moves[turn].xy.x=(*base.next[i]).xy.x;
	  moves[turn].xy.y=(*base.next[i]).xy.y;
	  moves[turn].Who=(*base.next[i]).Who;
	  MakeUpYourCPU(*base.next[i],turn+1); //& choose from one of her nexts
	  FreeAll(*base.next[i]);
	  num=0;
	}
  }
  void SetNext(char x,char y,char Who,int turn,OPTION*base)
  {
    board[y][x]=Who; //sets the data of base.next[y][x] 2 ?!?
    if (((*base).next[y*3+x]=(OPTION*)calloc(1,sizeof(OPTION)))==NULL) exit(-1);
    (*(*base).next[y*3+x]).xy.x=x;
    (*(*base).next[y*3+x]).xy.y=y;//xy
    (*(*base).next[y*3+x]).turn = turn;
    (*(*base).next[y*3+x]).Who=Who;
  }
  int Must(char Who,POINT&where,GameBoard board)  //is there something that has 2 b done ?
  //(it returns 3 if someone won,2 if has 2 b done & 0 if not)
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
  void GRAPHICS::GRAPHICS(void)  //init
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
  void GRAPHICS::ShowScreen(void) //show screen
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
