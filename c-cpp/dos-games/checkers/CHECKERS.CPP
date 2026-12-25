// i don't feel like completing this game right now since checkers is a very
// anoying game to program...

/*
  This program plays against user a game of Checkers..
  The source code is very wasty but I don't see any point in optimizing it
  since this is only a game of Checkers
  Programmed by Yaniv Fais
*/
#include <dos.h>
#include <mcga.h>
#include <images2.h>
#include <mouse.h>
#include <stdio.h>
#include <conio.h>
#include <mem.h>
#include <float.h>
#include <stdlib.h>
#include <alloc.h>
//funcs
#define COPY(d,s) memcpy(d,s,sizeof(d))
#define NOT(Who) (WHITE(Who)) ? (BLACKs) : (WHITEs)
#define WHITE(x) ((x==WMAN)||(x==WKING)) ? (1) : (0)
#define BLACK(x) ((x==BMAN)||(x==BKING)) ? (1) : (0)
// images
#define BBRICK_Pic 0
#define WBRICK_Pic 1
#define BMAN_Pic 2
#define WMAN_Pic 3
#define BKING_Pic 4
#define WKING_Pic 5
// soldiers
#define BMAN 'b'
#define WMAN 'w'
#define BKING 'B'
#define WKING 'W'
#define WHITEs WMAN
#define BLACKs BMAN
// others
#define NON   ' '
#define DONT  0
#define OK    1
#define WEATEN -2
#define BEATEN +2
#define WKEATEN -10
#define BKEATEN +10
// board|screen related
#define BoardMaxX  8
#define BoardMaxY  8
#define ScreenMaxX  320
#define ScreenMaxY  200
#define BlockX 25//ScreenMaxX/BoardMaxX  -5
#define BlockY 20//ScreenMaxY/BoardMaxY  -5
#define StartX (ScreenMaxX-(BlockX*BoardMaxX))/2 //where starts board x
#define StartY (ScreenMaxY-(BlockY*BoardMaxY))/2 //where starts board y
#define EndX ScreenMaxX-StartX
#define EndY ScreenMaxY-StartY

// THE definition - how many turns 2 calculae ?
#define TURNS   5  // if to much then to much time been spent

typedef char GameBoard[BoardMaxY][BoardMaxX];
typedef struct {
		 char x,y;  //coords.
	       } POINT;
typedef struct OPTION {
		  struct OPTION * next;
		  char turn; //which turn ?
		  POINT from,to;   //where we did
		  char Who,eaten;  //who did ?
		 // float points;  // is it good ?
		  float avg; //the average of the nexts...
	       } ;                                                            //it's the name of the structure dummy.. how can I comment on it ?
struct MOVE {
	      POINT from,to; //coord..
	      char Who; //who
	      float score; // is it good ?
	    };

  class GRAPHICS {
     void * pics[6];
   public:
    GRAPHICS(void);
    ~GRAPHICS();
    void ShowScreen(void);
    void PutBrick(int,int);
    void Put(int x,int y,int What) { overputpic(x,y,0,pics[What]); }
  } ;


  SCREEN vga(MCGA);
  GRAPHICS gfx;
  GameBoard board;
  int plan=0,whites,blacks=whites=3*4;
  OPTION root;
  MOVE moves[TURNS],t_moves[TURNS];
  MOUSE mouse(2,1);

 void error(char * );
 int What(char );

void main()
{
 int Play(int);
 int finish(int);
 void init(void);
  int x=WHITE;
  mouse.show();
  do {
    x=Play(x);
  } while ((x=finish(x))!=OK);
}

  int Play(int WhoBegins)
  {
   void PlayBLACK(int,OPTION&);
   int PlayWHITE(void);
   void init(void);
    char /*x,y,*/buttons,turn=1,GameOver=DONT;
    int MaxX,MaxY,mbutton=0;
    plan=0;
    memset((void*)&moves,0,sizeof(moves));
    memset((void*)&board,NON,sizeof(board));
    init();
    //show
    mouse.hide();
    gfx.ShowScreen();
    mouse.show();
    //main loop
    while ((mbutton!=MLEFTB)&&(GameOver==DONT))
    {
      if (((WhoBegins==BLACKs)&&(turn%2==1))||((WhoBegins==WHITE)&&(turn%2==0))) {
	PlayBLACK(turn,root); //computer's turn
	mouse.hide();
	gfx.ShowScreen();  //reshow
	mouse.show();
	turn++;
	if (whites==0) GameOver=BLACKs; // is game over ?
      }
      mouse.get(MaxX,MaxY,mbutton);
//      x = MaxX/(BlockX);
  //    y = MaxY/(BlockY);
      if (mbutton==MRIGHTB) {
	if (PlayWHITE()) {
	  if (blacks==0) GameOver=WHITEs; //is game over ?
	  turn++;
	}
      }
    }
    return GameOver; //result
  }
  int PlayWHITE(void)
  {
   int CanMove(int,int,int,int);
    void * p;
    p=malloc(imagesize(0,0,BlockX,BlockY));
    if (p==NULL) error("error in memory allocation.");
    int x,y,b,ax,ay,rvl=0;
    mouse.get(x,y,b);
    if ((x>=StartX)&&(x<EndX)&&(y>StartY)&&(y<EndY)) {
      ax=(x-StartX)/BlockX;ay=(y-StartY)/BlockY;
      if (WHITE(board[ay][ax])) {
	mouse.hide();
	mouse.limit(StartX,StartY,EndX,EndY);
	gfx.PutBrick(ax,ay);
	while (b!=NOPRESS)
	{
	  mouse.get(x,y,b);
	  getpic(x,y,x+BlockX,y+BlockY,0,p);
	  gfx.Put(x,y,What(board[ay][ax]));
	  mouse.wait_move();
	  putpic(x,y,p);
	}
	x=(x-StartX+BlockX/2)/BlockX;y=(y-StartY+BlockY/2)/BlockY;
	if (CanMove(ax,ay,x,y)) {
	  board[y][x]=board[ay][ax];
	  board[ay][ax]=NON;
	  rvl=1;
	}
	else rvl=0;
	mouse.limit(0,0,ScreenMaxX-8,ScreenMaxY-8);
	gfx.ShowScreen();
	mouse.show();
      }
    }
    free(p);
    return rvl;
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
	case DONT  :PrintStr(75,35,"PLEASE DON'T GO !!!",random(256),random(0));break;
	case BMAN :PrintStr(72,35,"YOU LOST TO A COMPUTER !! HA-HA",random(256),random(0));break;
	case WMAN :PrintStr(75,35,"YOU WON !!   CONGRATULATIONS...",random(256),random(0));break;
      }
      Stop();
    }
    finish1=DONT; // after waiting 4 choice - what is that choice...
    switch (choosen) {
      case 1:finish1=WHITEs;break;
      case 2:finish1=BLACKs;break;
      case 3:finish1=OK;break;
    }
    mouse.setx(0,640);
    mouse.sety(0,200);
    mouse.wait();
    return finish1; //well,what did he choose ?
  }
  void PlayBLACK(int turn,OPTION&root) //computers play
  {
   float CheckMove(int turn,OPTION&base,int points,char Who,int&);
//   void MakeUpYourMind(OPTION&base,int turn);
   int Move(POINT ,POINT );
    int points=0;
    if (!plan) { //no plan yet
      memset((void*)&root,0,sizeof(root));
      CheckMove(turn,root,points,BLACKs,turn); //set plan
      if (turn!=1) plan=1; //in 1st turn don't have a plan 4 hole game yet...
    }
    if (plan) {  //there is a plan
	int mt=2;
	while ((mt<turn)&&(plan)) { // doe's the board matches plan ?
	  if ((board[moves[mt].to.y][moves[mt].to.x]!=moves[mt].Who)) plan=0;
	  mt++;
	}
	if (!plan) { // if not
	  points=0;
	  memset(&root,0,sizeof(root));
	  root.from.x=4;root.from.y=4;
	  CheckMove(turn,root,points,BLACKs,turn); // re plan
	  plan=1;
	}
     //	board[moves[turn].to.y][moves[turn].to.x]=BLACK; //set option (change)
	Move(moves[turn].from,moves[turn].to);
    }
  }
  float CheckMove(int turn,OPTION&base,int points,char Who,int&real_turn)
  {
   int Must(char Who,POINT&from,POINT&to);
  // void FreeAll(OPTION&base);
//   void MakeUpYourMind(OPTION&base,int turn);
   int CanMove(int,int,int,int);
   int  SetNext(POINT from,POINT to,char Who,int turn,OPTION*base);
    POINT from,to;
    char x,y,num=0,i;
    int DidIt=1;//,prev=1;
    float mpoints=0,temp;
    (Who==BLACKs) ? (i=1) : (i=0);
    if ((turn>1)&&(turn!=real_turn+TURNS)) {  // if turn!=real_turn+TURNS then no more thinking...
      if ((Must(Who,from,to)&&(DidIt)))  {// is there a threath ?
	 mpoints+=SetNext(from,to,Who,turn,&base);
	 mpoints+=temp=CheckMove(turn+1,*base.next,points+1,NOT(Who),real_turn); //check what might happen at next move...
	 num++;
	 if (temp>t_moves[turn].score) {
	   t_moves[turn].score=temp;
	   t_moves[turn].from=from;
	   t_moves[turn].to=to;
	   t_moves[turn].Who=Who;
	 }
	 DidIt=0;
	// if (turn==real_turn) MakeUpYourMind(base,turn); //2 save time (this frees mem)
      }
      else for (y=0;y<BoardMaxY;y++) {
	for (x=0;x<BoardMaxX;x++)
	  if ((BLACK(board[y][x])==BLACK(Who))&&(DidIt)&&(board[y][x]!=NON))     //need 2 rescan all
	    for (int y1=0;y1<BoardMaxY;y1++)
	      for (int x1=0;x1<BoardMaxX;x1++)
		if (CanMove(x,y,x1,y1))
		{
		   POINT from={x,y},to={x1,y1};
		   mpoints+=SetNext(from,to,Who,turn,&base); mpoints--;
		   mpoints+=temp=CheckMove(turn+1,*base.next,points+i,NOT(Who),real_turn); //check what might happen at next move..
		   num++;
		   if (temp>t_moves[turn].score)
		   {
		     t_moves[turn].score=temp;
		     t_moves[turn].from=from;
		     t_moves[turn].to=to;
		     t_moves[turn].Who=Who;
		   }
		   if (turn==real_turn+TURNS) DidIt=0;else DidIt=1; //if this is the end than don't do more
		   //if (turn==real_turn) MakeUpYourMind(base,turn); //2 save time - only at 1st free mem
		}
      }
    }
    if ((num)) base.avg=mpoints/num;else base.avg=0; //set data

    //something is missing - <=6 - remember ?
    if (turn>real_turn) { //return the move
       if (base.to.y>base.from.y) y=-1;else y=+1;
       if (base.to.x>base.from.x) x=-1;else x=+1;
	board[ base.from.y ][ base.from.x ] =board[ base.to.y ][ base.to.x ];
	board[ base.to.y ][ base.to.x ] = NON;
	if (base.eaten) board[ base.to.y + y ][ base.to.x + x ] = Who;
    }
    return base.avg; //is it good ?
  }
/*  void FreeAll(OPTION&base) //frees mem of all the base and nexts
  {
    for (int i=0;i<TURNS;i++)
      if (base.next) FreeAll((*base.next));
    for (i=0;i<TURNS;i++)
      if (base.next) { free(base.next); base.next=NULL; }
  }*/
/*  void MakeUpYourMind(OPTION&base,int turn) //choose the best option
  {
    float rvl=-1E20;
    int num=0;
    for (int i=0;i<TURNS;i++)  //what is the best option ?
      if (base.next!=NULL) if ((*base.next).avg>=rvl) { rvl=(*base.next).avg; num=1; };
    for (    i=0;i<TURNS;i++)
      if (base.next!=NULL)
	if (((*base.next).avg<rvl)||(num==0)) { //if this isn't the best
	  FreeAll(*base.next); //then free
	  free((void *)base.next);
	  base.next=NULL;
	}
	else { // if it is the best then set the move
	  moves[turn].xy.x=(*base.next).xy.x;
	  moves[turn].xy.y=(*base.next).xy.y;
	  moves[turn].Who=(*base.next).Who;
	  MakeUpYourMind(*base.next,turn+1); //& choose from one of her nexts
	  FreeAll(*base.next);
	  num=0;
	}
  }*/
  int  SetNext(POINT from,POINT to,char Who,int turn,OPTION*base)
  {
   int Move(POINT from,POINT to);
    int rvl=Move(from,to);
    if (((*base).next=(OPTION*)calloc(1,sizeof(OPTION)))==NULL) error("error in memory allocation (calloc).");
    (*(*base).next).from=from;
    (*(*base).next).to=to;
    (*(*base).next).turn = turn;
    (*(*base).next).Who=Who;
    if ((rvl!=OK)&&(rvl!=DONT)) (*(*base).next).eaten=rvl; //something has been eaten
    return rvl;
  }
  int Must(char Who,POINT&from,POINT&to)  //is there something that has 2 b done ?
  //(it returns how many times
  {
   int CanMove(int,int,int,int);
    char count=0,x,y;
    for (y=0;y<BoardMaxY;y++)
      for (x=0;x<BoardMaxX;x++)  //need 2 b fixed...
	if (BLACK(board[y][x])==BLACK(Who)) {
	  if ( (WHITE(Who)) &&((CanMove(x,y,x-2,y+2))||(CanMove(x,y,x+2,y+2))) )
	     { count++; from.x=x; from.y=y; (CanMove(x,y,x-2,y+2)) ? (to.x=x-2) : (to.x=x+2); to.y=y+2; }
	  if ( (BLACK(Who)) &&((CanMove(x,y,x-2,y-2))||(CanMove(x,y,x+2,y-2))) )
	     { count++; from.x=x; from.y=y; (CanMove(x,y,x-2,y-2)) ? (to.x=x-2) : (to.x=x+2); to.y=y-2; }
	}
    return count;
  }
 int CanMove(int x1,int y1,int x2,int y2)
 {
   int EATEN(int,int);
   if (((x1==x2)&&(y1==y2))||(x1<0)||(x2<0)||(y1<0)||(y2<0)||(x1>=BoardMaxX)||(x2>=BoardMaxX)||(y1>=BoardMaxY)||(y2>=BoardMaxY)) return DONT;
   char from=board[y1][x1],to=board[y2][x2],rvl=0;
   if ((from!=NON)&&(to==NON)) {
     if ((WHITE(from))&&(y2>y1)) { //can't move backwards (if not king)
       if ((y2-1==y1)&&(abs(x2-x1)==1)) return OK; //one move
       if ((y2-2==y1)&&(abs(x2-x1)==2)&&(BLACK(board[y1+1][(x2+x1)/2]))) return EATEN((x1+x2)/2,(y2+y1)/2); //"eating"
     }
     if ((BLACK(from))&&(y2<y1)) { //can't move backwards (if not king)
       if ((y1-1==y2)&&(abs(x2-x1)==1)) return OK; //one move
       if ((y1-2==y2)&&(abs(x2-x1)==2)&&(WHITE(board[y1-1][(x2+x1)/2]))) return EATEN((x2+x1)/2,(y2+y1)/2); //"eating"
     }
     if ((from==BKING)&&(from==WKING)&&(abs(x2-x1)==abs(y2-y1))) {  // hey, I'm the KING!!
       int xx,yy;
       if (y2>y1) yy=+1;else yy=-1;
       if (x2>x1) xx=+1;else xx=-1;
       for (;y1<y2;y1++)
	 for (;x1<x2;x1++) {
	   if ((WHITE(board[y1][x1]))&&(BLACK(from))) rvl++;
	   if ((BLACK(board[y1][x1]))&&(WHITE(from))) rvl++;
	 }
       if (rvl>1) return DONT;
       if ((rvl==1)&&(board[y2+yy][x2+xx])==NOT(from)) return EATEN(x2+xx,y2+yy);
       if (!rvl) return OK;
     }
   }
   return DONT;
 }
 int Move(POINT from,POINT to)
 {
   int eaten;
   if ((eaten=CanMove(from.x,from.y,to.x,to.y))!=0) {
     if (eaten==OK) {
       board[to.y][to.x]=board[from.y][from.x];
       board[from.y][from.x]=NON;
     }
     else { // something has been eaten...
       int xx,yy;
       if (to.y>from.y) yy=-1;else yy=+1;
       if (to.x>from.x) xx=-1;else xx=+1;
       board[to.y][to.x]=board[from.y][from.x];
       board[from.y][from.x]=NON;
       board[to.y+yy][to.x+xx]=NON;
     }
   }
   return eaten;
 }
 int EATEN(int x,int y)
 {
   switch (board[y][x]) {
     case BKING : return BKEATEN;
     case WKING : return WKEATEN;
     case BMAN  : return BEATEN;
     case WMAN  : return WEATEN;
   }
   return DONT;
 }
 void init(void)
 {
    _control87 (MCW_EM, MCW_EM);
    _clear87();
    for (int y=0;y<BoardMaxY;y++)
      for (int x=0;x<BoardMaxX;x++) {
	if (((x+y)%2==0)&&(y<=2)) board[y][x]=WMAN;
	else if (((x+y)%2==0)&&(y>=5)) board[y][x]=BMAN;
	else board[y][x]=NON;
      }
 }
  void GRAPHICS::GRAPHICS(void)  //init
  {
    for (int i=0;i<6;i++) pics[i] = malloc(21*26+7);
    if (  (!pics[BBRICK_Pic])||(!pics[WBRICK_Pic])||(!pics[BMAN_Pic])
	||(!pics[WMAN_Pic])||(!pics[BKING_Pic])||(!pics[WKING_Pic]) ) error("not enough memory.");
    if (load("bbrick.img",pics[BBRICK_Pic])==NOFILE) error("missing file bbrick.img.");
    if (load("wbrick.img",pics[WBRICK_Pic])==NOFILE) error("missing file wbrick.img.");
    if (load("bman.img",pics[BMAN_Pic])==NOFILE) error("missing file bman.img.");
    if (load("wman.img",pics[WMAN_Pic])==NOFILE) error("missing file wman.img.");
    if (load("bking.img",pics[BKING_Pic])==NOFILE) error("missing file bking.img.");
    if (load("wking.img",pics[WKING_Pic])==NOFILE) error("missing file wking.img.");
    if (loadcol("checkers.col")==NOFILE) error("missing file chekers.col.");
  }
  GRAPHICS::~GRAPHICS()
  {
    for (int i=0;i<6;i++) free(pics[i]);
  }
  void GRAPHICS::PutBrick(int x,int y)
  {
    if((x+y)%2==1) putpic(StartX+x*BlockX,StartY+y*BlockY,pics[BBRICK_Pic]);
    else           putpic(StartX+x*BlockX,StartY+y*BlockY,pics[WBRICK_Pic]);
  }

  void GRAPHICS::ShowScreen(void) //show screen
  {
    bar(0,0,ScreenMaxX,ScreenMaxY,1);
    rectangle(StartX-1,StartY-1,EndX+1,EndY+1,15);
    rectangle(0,0,ScreenMaxX-1,ScreenMaxY-1,15);
    for (int y=0;y<BoardMaxY;y++)
      for (int x=0;x<BoardMaxX;x++) {
	if ((x+y)%2==0) putpic(StartX+x*BlockX,StartY+y*BlockY,pics[WBRICK_Pic]);
	else            putpic(StartX+x*BlockX,StartY+y*BlockY,pics[BBRICK_Pic]);
	switch (board[y][x])
	{
	  case BMAN  : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[BMAN_Pic]);break;
	  case WMAN  : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[WMAN_Pic]);break;
	  case BKING : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[BKING_Pic]);break;
	  case WKING : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[WKING_Pic]);break;
	  default    : break;
	}
      }
  }
  void error(char * string)
  {
    perror(string);
    exit(-1);
  }
  int What(char x)
  {
    switch (x) {
      case BMAN : return BMAN_Pic;
      case WMAN : return WMAN_Pic;
      case BKING: return BKING_Pic;
      case WKING: return WKING_Pic;
    }
    return DONT;
  }
