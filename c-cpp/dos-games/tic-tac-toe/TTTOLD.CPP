#include <dos.h>
#include <mcga.h>
#include <mouse.h>
#include <stdio.h>
#include <conio.h>
#define USER +1
#define NON   0
#define CPU  -1
#define DONT  0
#define OK    1
#define NoCanDo  -10
#define BoardMX  3
#define BoardMY  3
#define ScreenMX  319
#define ScreenMY  199
typedef int GameBoard[BoardMX][BoardMY];
int x,y,buttons,turn,GameOver=NON,whobegins=USER,finish,trick=0,m[2],sx,sy;
GameBoard board,tempboard;
typedef struct {
		 int x,y;
	       } point;
point xy[4][4] ;
void init(void)
{
   xy[0][0].x=0;xy[0][0].y=0;
   xy[0][1].x=ScreenMX/3;xy[0][1].y=0;
   xy[0][2].x=2*(ScreenMX/3);xy[0][2].y=0;
   xy[0][3].x=ScreenMX;xy[0][3].y=0;
   xy[1][0].x=0;xy[1][0].y=ScreenMY/3;
   xy[1][1].x=ScreenMX/3;xy[1][1].y=ScreenMY/3;
   xy[1][2].x=2*(ScreenMX/3);xy[1][2].y=ScreenMY/3;
   xy[1][3].x=ScreenMX;xy[1][3].y=ScreenMY/3;
   xy[2][0].x=0;xy[2][0].y=2*(ScreenMY/3);
   xy[2][1].x=ScreenMX/3;xy[2][1].y=2*(ScreenMY/3);
   xy[2][2].x=2*(ScreenMX/3);xy[2][2].y=2*(ScreenMY/3);
   xy[2][3].x=ScreenMX;xy[2][3].y=2*(ScreenMY/3);
   xy[3][0].x=0;xy[3][0].y=ScreenMY;
   xy[3][1].x=ScreenMX/3;xy[3][1].y=ScreenMY;
   xy[3][2].x=2*(ScreenMX/3);xy[3][2].y=ScreenMY;
   xy[3][3].x=ScreenMX;xy[3][3].y=ScreenMY;
}
void showscr(void)
{
  bar(0,0,ScreenMX,ScreenMY,1);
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
  for (int y=0;y<BoardMY;y++)
    for (int x=0;x<BoardMX;x++) {
      if (board[y][x]==USER) {
	line(xy[y][x].x,xy[y][x].y,xy[y+1][x+1].x,xy[y+1][x+1].y,15);
	line(xy[y+1][x].x,xy[y+1][x].y,xy[y][x+1].x,xy[y][x+1].y,15);
      }
      if (board[y][x]==CPU) {
/*	Line(xy[y][x].x+320/6,xy[y][x].y,xy[y+1][x+1].x,xy[y+1][x+1].y-200/6,14);
	Line(xy[y+1][x].x+320/6,xy[y+1][x].y,xy[y+1][x+1].x,xy[y+1][x+1].y-200/6,14);
	Line(xy[y][x].x,xy[y][x].y+200/6,xy[y+1][x+1].x-320/6,xy[y+1][x+1].y,14);
	Line(xy[y][x].x,xy[y][x].y+200/6,xy[y][x].x+320/6,xy[y][x].y,14);*/
	ellipse(xy[y][x].x+105/2,xy[y][x].y+66/2,105/2,66/2,14);
      }
    }

}
void check(void)
{
  int x,y,x1,y1,i,d,a,act=0; //defence or offence
  sx=sy=3;
  if ((turn==2)&&(board[1][1]==USER))  {//do the defence to special trick1 first
     tempboard[0][2]=CPU;
     return;
  }
  if ((turn==2)&&((board[0][0]==USER)||(board[0][2]==USER)||(board[2][0]==USER)||(board[2][2]==USER)))
  {    //defence against special trick 2
     if (board[0][0]==USER)  tempboard[0][2]=CPU;
     if (board[0][2]==USER)  tempboard[2][0]=CPU;
     if (board[2][0]==USER)  tempboard[0][2]=CPU;
     if (board[2][2]==USER)  tempboard[2][0]=CPU;
     return;
  }

  for (y=0;y<BoardMY;y++)
    for (x=0;x<BoardMX;x++) {

      for (i=d=a=0,y1=y;y1<3;y1++,i++) {
	if (board[y1][x]==USER) d++;   //check up-down
	if (board[y1][x]==CPU) d=NoCanDo;
	if (board[y1][x]==CPU) a++;
	if (board[y1][x]==USER) a=NoCanDo;
      }
      if ((i==3) && (a==2)) {
	for (i=0,y1=y;y1<3;y1++,i++)
	  if (board[y1][x]==NON)
	    tempboard[y1][x]=CPU;   //put up-down ,attack first
	  GameOver=CPU;
	  return;
      }
      else if ((i==3)&&(a==3)) {
	       GameOver=CPU;
	       return;
      }
      if ((i==3) && (d==2)&&(act==0)) {
	for (i=0,y1=y;y1<3;y1++,i++)
	  if (board[y1][x]==NON) {
	    tempboard[y1][x]=CPU;   //put up-down
	    sy=y1;
	    sx=x;
	    act=1;
	 }
      }
      else if ((i==3)&&(d==3)) {
	      GameOver=USER;
	      return;
	   }

      for (i=d=a=0,x1=x;x1<3;x1++,i++) {
	if (board[y][x1]==USER) d++;   //check left-right
	if (board[y][x1]==CPU) d=NoCanDo;
	if (board[y][x1]==CPU) a++;
	if (board[y][x1]==USER) a=NoCanDo;
      }
      if ((i==3) && (a==2)) {
	for (i=0,x1=x;x1<3;x1++,i++)
	  if (board[y][x1]==NON)
	    tempboard[y][x1]=CPU;   //put left-right ,attack first
	  GameOver=CPU;
	  return;
      }
      else if ((i==3)&&(a==3)) {
	       GameOver=CPU;
	       return;
      }
      if ((i==3) && (d==2)&&(act==0)) {
	for (i=0,x1=x;x1<3;x1++,i++)
	  if (board[y][x1]==NON) {
	    tempboard[y][x1]=CPU;   //put left-right
	    sy=y;
	    sx=x1;
	    act=1;
	  }
      }
      else if ((i==3)&&(d==3)) {
	      GameOver=USER;
	      return;
	   }

      for (i=d=a=0,x1=x,y1=y;(x1<3)&&(y1<3);x1++,y1++,i++) {
	if (board[y1][x1]==USER) d++;   //put alahson yamin
	if (board[y1][x1]==CPU) d=NoCanDo;
	if (board[y1][x1]==CPU) a++;
	if (board[y1][x1]==USER) a=NoCanDo;
      }
      if ((i==3) && (a==2)) {
	for (i=0,y1=y,x1=x;(y1<3)&&(x1<3);y1++,x1++,i++)
	  if (board[y1][x1]==NON)
	    tempboard[y1][x1]=CPU;   //put alahson yamin ,attack first
	  GameOver=CPU;
	  return;
      }
      else if ((i==3)&&(a==3)) {
	       GameOver=CPU;
	       return;
      }
      if ((i==3) && (d==2)&&(act==0)) {
	for (i=0,x1=x,y1=y;(x1<3)&&(y1<3);x1++,y1++,i++)
	  if (board[y1][x1]==NON) {
	    tempboard[y1][x1]=CPU;   //put alahson yamin
	    sy=y1;
	    sx=x1;
	    act=1;
	  }
      }
      else if ((i==3)&&(d==3)) {
	       GameOver=USER;
	       return;
	   }

      for (i=d=a=0,x1=x,y1=y;(x1<3)&&(y1>=0);x1++,y1--,i++) {
	if (board[y1][x1]==USER) d++;   //put alahson smol
	if (board[y1][x1]==CPU) d=NoCanDo;
	if (board[y1][x1]==CPU) a++;
	if (board[y1][x1]==USER) a=NoCanDo;
      }
      if ((i==3) && (a==2)) {
	for (i=0,y1=y,x1=x;(y1>=0)&&(x1<3);y1--,x1++,i++)
	  if (board[y1][x1]==NON)
	    tempboard[y1][x1]=CPU;   //put alahson ,attack first
	  GameOver=CPU;
	  act=1;
	  return;
      }
      else if ((i==3)&&(a==3)) {
	       GameOver=CPU;
	       return;
      }
      if ((i==3)&&(d==2)&&(act==0)) {
	for (i=d=a=0,x1=x,y1=y;(x1<3)&&(y1>=0);x1++,y1--,i++)
	  if (board[y1][x1]==NON) {
	    tempboard[y1][x1]=CPU;   //put alahson smol
	    sy=y1;
	    sx=x1;
	    act=1;
	  }
      }
      else if ((i==3)&&(d==3))  {
	      GameOver=USER;
	      return;
	   }
    }
    if (act==1) return;
    if (board[1][1]==NON) { tempboard[1][1]=CPU; return; }
    for (i=0,y=0;(y<BoardMY)&&(i==0);y++)
      for (x=0;(x<BoardMX)&&(i==0);x++)        //no defence or attack
	if (board[y][x]==NON) {
	  tempboard[y][x]=CPU;
	  i++;
	}

}

void PlayCPU(void)
{
void trick1(void);
void trick2(void);
  int mx,my;
  for (my=0;my<BoardMY;my++)
    for (mx=0;mx<BoardMX;mx++)  //create a temporary board so changes will not be concidered as done before
      tempboard[my][mx]=board[my][mx];
  if (trick==1) trick1();
  else if (trick==2) trick2();
  else check();
  if (GameOver==CPU)  tempboard[sy][sx]=NON;
  for (y=0;y<BoardMY;y++)
    for (x=0;x<BoardMX;x++)   //copy temporary board to board
      board[y][x]=tempboard[y][x];
  turn++;
}

 SCREEN graphics(MCGA);
void main(void)
{
 MOUSE mouse(2,1);
 int mx,my,mbutton;
 if (msstatus==0xFF) return;
 init();
 mouse.show();
 whobegins=CPU;
 do {
   mouse_cursor_x_type();
   GameOver=NON;
   turn=1;
   trick=0;
   for (y=0;y<BoardMY;y++)
     for (x=0;x<BoardMX;x++)
       board[y][x]=NON;
   mouse.hide();
   showscr();
   mouse.show();
   if (whobegins==CPU) trick=rand()%2+1;
   while ((mbutton!=MLEFTB)&&(turn<10)&&(GameOver==NON))
   {
     if (((whobegins==CPU)&&(turn%2==1))||((whobegins==USER)&&(turn%2==0))) {
       PlayCPU();
       mouse.hide();
       showscr();
       mouse.show();
     }
     mouse.get(mx,my,mbutton);
     x = mx/(ScreenMX/3);
     y = my/(ScreenMY/3);
     if (mbutton==MRIGHTB) {
       if (board[y][x]==NON) {
	  (board[y][x]=USER);
	  turn++;
       }
     }
   }
   mouse_cursor_reg();
   mouse.hide();
   showscr();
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
     mouse.get(mx,my,mbutton);
     if ((mbutton==MRIGHTB)&&(mx>70)&&(mx<250)&&(my>75)&&(my<90)) choosen=1;
     if ((mbutton==MRIGHTB)&&(mx>70)&&(mx<250)&&(my>95)&&(my<110)) choosen=2;
     if ((mbutton==MRIGHTB)&&(mx>70)&&(mx<250)&&(my>115)&&(my<130)) choosen=3;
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

void trick1(void)
{
  if (turn==1) {
    tempboard[1][1]=CPU;   //if CPU goes first then he puts in middle
    return;
  }

  if (turn==3) {
    m[0]=0;
    if ((x==0)&&(y==0)) {
      tempboard[2][2]=CPU;
      m[0]=1;
      return;
    }
    if ((x==2)&&(y==0)) {
      tempboard[2][0]=CPU;
      m[0]=2;
      return;
    }
    if ((x==0)&&(y==2)) {
      tempboard[0][2]=CPU;
      m[0]=3;
      return;
    }
    if ((x==2)&&(y==2)) {
      tempboard[0][0]=CPU;
      m[0]=4;
      return;
    }
    if ((x==1)&&(y==0))
      tempboard[2][0]=CPU;
    if ((x==0)&&(y==1))
      tempboard[2][2]=CPU;
    if ((x==1)&&(y==2))
      tempboard[0][0]=CPU;
    if ((x==2)&&(y==1))
      tempboard[0][0]=CPU;
    trick=0;
  }

  if (turn==5) {
    m[1]=0;
    if (m[0]==1) {
      if ((x==1)&&(y==2)) {
	tempboard[0][2]=CPU;
	m[1]=1;
      }
      if ((x==2)&&(y==1)) {
	tempboard[2][0]=CPU;
	m[1]=2;
      }
    }

    if (m[0]==2) {
      if ((x==0)&&(y==1)) {
	tempboard[2][2]=CPU;
	m[1]=1;
      }
      if ((x==1)&&(y==2)) {
	tempboard[0][0]=CPU;
	m[1]=2;
      }
    }

    if (m[0]==3) {
      if ((x==1)&&(y==0)) {
	tempboard[2][2]=CPU;
	m[1]=1;
      }
      if ((x==2)&&(y==1)) {
	tempboard[0][0]=CPU;
	m[1]=2;
      }
    }

    if (m[0]==4) {
      if ((x==1)&&(y==0)) {
	tempboard[2][0]=CPU;
	m[1]=1;
      }
      if ((x==0)&&(y==1)) {
	tempboard[0][2]=CPU;
	m[1]=2;
      }
    }
    if (m[1]==0) {
      trick=0;
      check();
    }
  }

  if (turn==7) check();
}

void trick2(void)
{
  if (turn==1) tempboard[0][0]=CPU;
  if (turn==3) {
    if (board[1][1]==USER) {
      tempboard[2][2]=CPU;
    }
    if (board[2][2]==USER) {
      tempboard[0][2]=CPU;
      trick=0;
    }
    if (board[0][1]==USER) tempboard[0][2]=CPU;
    if (board[1][0]==USER) tempboard[2][0]=CPU;
    if (board[1][2]==USER) tempboard[2][1]=CPU;
    if (board[2][1]==USER) tempboard[0][2]=CPU;
    trick=0;  //after this every thing is normal
    if ((board[0][2]==USER)||(board[2][0]==USER)) {
      tempboard[2][2]=CPU;
      trick=2;
      m[0]=1;
    }
  }
  if (turn==5) {
    if (m[0]==1) {
      if (board[1][1]==NON) tempboard[1][1]=CPU;
      else { if (board[2][0]==USER) tempboard[0][2]=CPU;
	     else if (board[0][2]==USER) tempboard[2][0]=CPU;
/*	     GameOver=CPU;
	     sx=sy=3;*/
	   }
      trick=0;
    }
    else {
      trick = 0;
      if ((board[0][2]==USER)||(board[2][0]==USER)) trick=0;
      else check();
    }
  }
}