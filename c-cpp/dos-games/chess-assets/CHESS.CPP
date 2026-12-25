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
/*#define Not(Who) (WHITE(Who)) ? (BLACKs) : (WHITEs)
#define White(x) (((x>='a')||(x<='z')) ? (1) : (0))
#define Black(x) (((x=>'A')||(x<='Z')) ? (1) : (0))*/
// images
#define BBRICK_Pic 0
#define WBRICK_Pic 1
#define B_PAWN_Pic 2
#define W_PAWN_Pic 3
#define B_BISHOP_Pic 4
#define W_BISHOP_Pic 5
#define B_HORSE_Pic 6
#define W_HORSE_Pic 7
#define B_TURET_Pic 8
#define W_TURET_Pic 9
#define B_QUEEN_Pic 10
#define W_QUEEN_Pic 11
#define B_KING_Pic 12
#define W_KING_Pic 13
#define NUM_IMAGES W_KING_Pic+1
// soldiers
#define BPAWN 'P'
#define BTURET 'T'
#define BBISHOP 'B'
#define BHORSE 'H'
#define BQUEEN 'Q'
#define BKING 'K'
#define WPAWN 'p'
#define WTURET 't'
#define WBISHOP 'b'
#define WHORSE 'h'
#define WQUEEN 'q'
#define WKING 'k'
#define WHITEs WPAWN
#define BLACKs BPAWN
//VALUES
#define PAWN     0.5
#define HORSE    1.5
#define TURET    5.5
#define BISHOP   5.0
#define QUEEN    20.5
#define KING     100.5
// others
#define NON   ' '
#define DONT  0
#define OK    32767
#define CANT  0
#define MARKER 0xFF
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

#pragma warn -inl

  typedef char GameBoard[BoardMaxY][BoardMaxX];
  typedef struct {
		   char x,y;  //coords.
		 } POINT;
  struct MOVE {
		POINT from,to; //coord..
		char Who,eaten; //who
		float score; // is it good ?
	      };

  class GRAPHICS {
     void * pics[NUM_IMAGES];
     int What(char);
    public:
    GRAPHICS(void);
    ~GRAPHICS() { for (int i=0;i<=NUM_IMAGES;i++) free(pics[i]); };
    void ShowScreen(void);
    void PutBrick(int,int);
    void Put(int x,int y,char T) { overputpic(x,y,0,pics[What(T)]); }
  } ;

  class CHESS {
     char *s;
     GameBoard board;
     int GameOver,turn,TURNS;
     float Value(char); // returns tool-value of char
     void PlayBLACK(void);  // computer's play
     int PlayWHITE(void); // user's play
     float CheckMove(MOVE&old_move,int turn,char Who,MOVE&move);
     float SetNext(int xF,int yF,int xT,int yT,char Who,MOVE&move);
     int CanMove(int xF,int yF,int xT,int yT);
     int Move(int xF,int yF,int xT,int yT);
     int Not(char Who) { if (White(Who)) return BLACKs; else return WHITEs; };
     int White(char x) { if ((x>='a')&&(x<='z'))  return 1; else return 0; };
     int Black(char x) { if ((x>='A')&&(x<='Z'))  return 1; else return 0; };
   public:
     CHESS(void);
    ~CHESS() { puts(s); };
     void Play(int);
     int Finish(void);
     void PlayGame(int Who,int T) { TURNS=T; do  Play(Who); while ((Who=Finish())!=OK); };
     void error(char * string) { s = string; exit(1); };
     char GetBoard(char y,char x) { return board[y][x]; };
  };

  MOUSE mouse(2,1);
  CHESS game;
  SCREEN vga(MCGA);
  GRAPHICS gfx;
  unsigned long  count=0;
void main()
{
  mouse.show();
  game.PlayGame(WHITEs,3);
}

  void CHESS::Play(int WhoBegins)
  {
    char buttons;
    int MaxX,MaxY,mbutton=0;
    turn = 1;
    GameOver = DONT;
    //show
    gfx.ShowScreen();
    //main loop
    while ((mbutton!=MLEFTB)&&(GameOver==DONT))
    {
      if (((WhoBegins==BLACKs)&&(turn%2==1))||((WhoBegins==WHITEs)&&(turn%2==0)))
      {
	PlayBLACK(); //computer's turn
	gfx.ShowScreen();  //reshow
	turn++;
      }
      mouse.get(MaxX,MaxY,mbutton);
      if (mbutton==MRIGHTB) // white turn
	if (PlayWHITE())  turn++;
    }
  }

  int CHESS::PlayWHITE(void)
  {
    void * p;
    p=malloc(imagesize(0,0,BlockX,BlockY));
    if (p==NULL) error("error in memory allocation.");
    int x,y,b,ax,ay,rvl=0;
    mouse.get(x,y,b);
    if ((x>=StartX)&&(x<EndX)&&(y>StartY)&&(y<EndY)) {
      ax=(x-StartX)/BlockX;ay=(y-StartY)/BlockY;
      if (White(board[ay][ax])) {
	mouse.hide();
	mouse.limit(StartX,StartY,EndX,EndY);
	gfx.PutBrick(ax,ay);
	while (b!=NOPRESS)
	{
	  mouse.get(x,y,b);
	  getpic(x,y,x+BlockX,y+BlockY,0,p);
	  gfx.Put(x,y,board[ay][ax]);
	  mouse.wait_move();
	  putpic(x,y,p);
	}
	x=(x-StartX+BlockX/2)/BlockX;   y=(y-StartY+BlockY/2)/BlockY;
	if (CanMove(ax,ay,x,y)) {
	  if (board[y][x]==BKING) GameOver=WHITEs;
	  board[y][x]=board[ay][ax];
	  board[ay][ax]=NON;
	  rvl=1;
	}
	else rvl=0;
	mouse.limit(0,0,ScreenMaxX-8,ScreenMaxY-8);
	gfx.ShowScreen();
      }
    }
    free(p);
    return rvl;
  }
  int CHESS::Finish(void)
  {
    int MaxX,MaxY,mbutton,finish1;
    mouse_cursor_reg();
    gfx.ShowScreen();  //show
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
	case DONT   :PrintStr(75,35,"PLEASE DON'T GO !!!",random(256),random(0));break;
	case BLACKs :PrintStr(72,35,"YOU LOST TO A COMPUTER !! HA-HA",random(256),random(0));break;
	case WHITEs :PrintStr(75,35,"YOU WON !!   CONGRATULATIONS...",random(256),random(0));break;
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
  void CHESS::PlayBLACK(void) //computers play
  {
    MOVE old_move,move;
      move.score = -1E10;
      CheckMove(old_move,turn,BLACKs,move); //set plan
      if (board[move.to.y][move.to.x]==WKING) GameOver=BLACKs;
      Move(move.from.x,move.from.y,move.to.x,move.to.y);
  }

  float CHESS::CheckMove(MOVE&old_move,int sim_turn,char Who,MOVE&move)
  {
    count++;
    MOVE fw_move,test_move; fw_move.score = -1E10;
    char num=0;
    float temp,eaten;
    if (sim_turn!=turn+TURNS) {  // if turn!=real_turn+TURNS then no more thinking...
      for (char yF=0;yF<BoardMaxY;yF++) {
	for (char xF=0;xF<BoardMaxX;xF++)
	  if ((board[yF][xF]!=NON)&&(Black(board[yF][xF])==Black(Who))/*&&(DidIt)*/)     //need 2 rescan all
	    for (char yT=0;yT<BoardMaxY;yT++)
	      for (char xT=0;xT<BoardMaxX;xT++)
		if (CanMove(xF,yF,xT,yT))
		{
		   temp=0;
		   if (White(board[yT][xT])==Black(Who)) eaten=1;
		   else eaten=-1;
		   eaten*=SetNext(xF,yF,xT,yT,Who,test_move);
		   temp+=eaten; // add if we had eaten something,sub if got eaten...
		   temp+=CheckMove(test_move,sim_turn+1,Not(Who),fw_move); //check what might happen at next move..
		   num++;
		   if (temp>move.score)
		   {
		     move.score=temp;
		     move.from.x=xF;  move.from.y=yF;
		     move.to.x=xT;     move.to.y=yT;
		     move.Who=Who;
		   }
		}
      }
    }
    if (sim_turn>turn) { //return the move -> don't leave changes on board
	board[ old_move.from.y ][ old_move.from.x ] = board[ old_move.to.y ][ old_move.to.x ];
	if (old_move.eaten) board[ old_move.to.y ][ old_move.to.x ] = old_move.eaten;
	else           board[ old_move.to.y ][ old_move.to.x ] = NON;
    }
    if (num)
  /*    if (Black(Who)) return move.score; else */return move.score;
    else return 0;//is it good ?
  }
  float CHESS::SetNext(int xF,int yF,int xT,int yT,char Who,MOVE&move)
  {
   int rvl=Move(xF,yF,xT,yT);
    move.from.x=xF;move.from.y=yF;
    move.to.x=xT;move.to.y=yT;
    move.Who=Who;
    if ((rvl!=OK)&&(rvl!=CANT)) move.eaten=rvl; //something has been eaten
    return Value(rvl);
  }
  int CHESS::CanMove(int xF,int yF,int xT,int yT)
  {
    if (((xF==xT)&&(yF==yT))||(xF<0)||(xT<0)||(yF<0)||(yT<0)||(xF>=BoardMaxX)||(xT>=BoardMaxX)||(yF>=BoardMaxY)||(yT>=BoardMaxY)) return CANT;
    char from=board[yF][xF],to=board[yT][xT];
    if ((Black(from)==Black(to))&&(to!=NON)) return CANT;
    float value = Value(from);
    if (value==PAWN) {
      if ((abs(xF-xT)==1)&&(to!=NON)) {  //eating something
	if ((White(from))&&(yF==yT-1)) return to;
	if ((Black(from))&&(yF==yT+1)) return to;
      }
      if ((xF==xT)&&(to==NON)) { // moving forward,not eating
	if (White(from)) { //whites move down only !!
	 if (yF==yT-1) return to;  //regular
	 if ((yF==1)&&(yT==3)&&(board[2][xF]==NON)) return to;  // can move two if in home
	}
	else /*BLACK*/{ //blacks move up only !!
	 if (yF==yT+1) return to;  //regular
	 if ((yF==6)&&(yT==4)&&(board[5][xF]==NON)) return to;  // can move two if in home
	}
      }
    }
    if (value==HORSE)
      if ( ((abs(xF-xT)==2)&&(abs(yF-yT)==1))  || ((abs(xF-xT)==1)&&(abs(yF-yT)==2))  ) return to; // one forward,one alhson...
    if (value==BISHOP) {
      if ((abs(xF-xT)!=(abs(yF-yT)))) return CANT; // alhson main symptom..
      int Uy,Ux,rvl=OK;
      if (yF>yT) Uy=-1; else Uy =+1;
      if (xF>xT) Ux=-1; else Ux =+1;
      for (xF+=Ux,yF+=Uy;((xF!=xT)&&(yF!=yT));xF+=Ux,yF+=Uy)
	if (board[yF][xF]!=NON) rvl=CANT;
      if (rvl==OK) return to;
    }
    if (value==TURET) {
      if ((xF!=xT)&&(yF!=yT)) return CANT;
      int Ux=0,Uy=0,rvl=OK;
      if (yF==yT) Uy=0;
      else  if (yF>yT) Uy=-1; else Uy=+1;
      if (xF==xT) Ux=0;
      else if (xF>xT) Ux=-1 ; else Ux=+1;
      for (xF+=Ux,yF+=Uy;((xF!=xT)||(yF!=yT));xF+=Ux,yF+=Uy)
	if (board[yF][xF]!=NON) rvl=CANT;
      if (rvl==OK) return to; else return CANT;
    }
    if (value==QUEEN) {
      if ( (xF==xT) || (yF==yT) || (abs(xF-xT)==abs(yF-yT)) ) {  // forward,sides,alhson
       int Ux=0,Uy=0,rvl=OK;
      if (yF==yT) Uy=0;
      else  if (yF>yT) Uy=-1; else  Uy=+1;
      if (xF==xT)  Ux=0;
      else if (xF>xT) Ux=-1; else Ux=+1;
       for (xF+=Ux,yF+=Uy;((xF!=xT)||(yF!=yT));xF+=Ux,yF+=Uy)
	 if (board[yF][xF]!=NON) rvl=CANT;
       if (rvl==OK) return to;
      }
    }
    if (value==KING)
      if ( (abs(xF-xT)<=1) && (abs(yF-yT)<=1) ) return to;
    return CANT;
  }
  int CHESS::Move(int xF,int yF,int xT,int yT)
  {
    int eaten;
    if ((eaten=CanMove(xF,yF,xT,yT))!=0) {
      board[yT][xT]=board[yF][xF];
      board[yF][xF]=NON;
    }
    return eaten;
  }
  float CHESS::Value(char xy)
  {
    switch (xy) {
      case BPAWN   :
      case WPAWN   :return PAWN;
      case BBISHOP :
      case WBISHOP :return BISHOP;
      case BHORSE  :
      case WHORSE  :return HORSE;
      case BTURET  :
      case WTURET  :return TURET;
      case BQUEEN  :
      case WQUEEN  :return QUEEN;
      case BKING   :
      case WKING   :return KING;
      default      :return DONT;
    }
  }

  void CHESS::CHESS(void)
  {
    s = "This game was programmed by Yaniv Fais.";
    if (msstatus==0xFF) error("sorry,you have to use mouse in this game,load your mouse driver.");
    _control87 (MCW_EM, MCW_EM);
    _clear87();
    memset(board,NON,sizeof(board));
    board[0][0]=WTURET;board[0][1]=WHORSE;board[0][2]=WBISHOP;board[0][3]=WKING;
    board[0][4]=WQUEEN;board[0][5]=WBISHOP;board[0][6]=WHORSE;board[0][7]=WTURET;
    board[7][0]=BTURET;board[7][1]=BHORSE;board[7][2]=BBISHOP;board[7][3]=BKING;
    board[7][4]=BQUEEN;board[7][5]=BBISHOP;board[7][6]=BHORSE;board[7][7]=BTURET;

    for (int x=0;x<BoardMaxX;x++) {
      board[1][x] = WPAWN;
      board[6][x] = BPAWN;
    }
  }
  void GRAPHICS::GRAPHICS(void)  //init
  {
    for (int i=0;i<NUM_IMAGES;i++) if ((pics[i] = malloc(21*26+7))==NULL) game.error("not enough memory");
    char *fname[] = { "bbrick.img","wbrick.img","pawn-b.img","pawn-w.img","bishopb.img","bishopw.img",
		      "horse-b.img","horse-w.img","turet-b.img","turet-w.img","queen-b.img","queen-w.img",
		       "king-b.img","king-w.img" };
    char s[50];
    for (i=0;i<NUM_IMAGES;i++)
      if (load(fname[i],pics[i])==NOFILE) {
	sprintf(s,"missing file %s.",fname[i]);
	game.error(s);
      }
    if (loadcol("chess.col")==NOFILE) game.error("missing file chess.col.");
  }
  void GRAPHICS::PutBrick(int x,int y)
  {
    if((x+y)%2==1) putpic(StartX+x*BlockX,StartY+y*BlockY,pics[BBRICK_Pic]);
    else           putpic(StartX+x*BlockX,StartY+y*BlockY,pics[WBRICK_Pic]);
  }

  void GRAPHICS::ShowScreen(void) //show screen
  {
    mouse.hide();
    bar(0,0,ScreenMaxX,ScreenMaxY,1);
    rectangle(StartX-1,StartY-1,EndX+1,EndY+1,15);
    rectangle(0,0,ScreenMaxX-1,ScreenMaxY-1,15);
    for (int y=0;y<BoardMaxY;y++)
      for (int x=0;x<BoardMaxX;x++) {
	if ((x+y)%2==0) putpic(StartX+x*BlockX,StartY+y*BlockY,pics[WBRICK_Pic]);
	else            putpic(StartX+x*BlockX,StartY+y*BlockY,pics[BBRICK_Pic]);
	int i = (game.GetBoard(y,x));
	switch (i)
	{
	  case BPAWN    : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[B_PAWN_Pic]);break;
	  case WPAWN    : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[W_PAWN_Pic]);break;
	  case BHORSE   : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[B_HORSE_Pic]);break;
	  case WHORSE   : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[W_HORSE_Pic]);break;
	  case BBISHOP  : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[B_BISHOP_Pic]);break;
	  case WBISHOP  : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[W_BISHOP_Pic]);break;
	  case BTURET   : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[B_TURET_Pic]);break;
	  case WTURET   : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[W_TURET_Pic]);break;
	  case BQUEEN   : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[B_QUEEN_Pic]);break;
	  case WQUEEN   : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[W_QUEEN_Pic]);break;
	  case BKING    : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[B_KING_Pic]);break;
	  case WKING    : overputpic(StartX+x*BlockX,StartY+y*BlockY,0,pics[W_KING_Pic]);break;
	  default       : break;
	}
      }
    mouse.show();
  }

  int GRAPHICS::What(char x)
  {
    switch (x) {
      case BPAWN  : return B_PAWN_Pic;
      case WPAWN  : return W_PAWN_Pic;
      case BBISHOP: return B_BISHOP_Pic;
      case WBISHOP: return W_BISHOP_Pic;
      case BHORSE : return B_HORSE_Pic;
      case WHORSE : return W_HORSE_Pic;
      case BTURET : return B_TURET_Pic;
      case WTURET : return W_TURET_Pic;
      case BQUEEN : return B_QUEEN_Pic;
      case WQUEEN : return W_QUEEN_Pic;
      case BKING  : return B_KING_Pic;
      case WKING  : return W_KING_Pic;
    }
    return DONT;
  }
