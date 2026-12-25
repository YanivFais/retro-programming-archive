#include <iostream.h>
#include <dos.h>
#include <conio.h>
#include <mouse.h>
#include <joystick.h>
void main(void)
{
  unsigned int x,y,btop,bbotom;
  int x1,y1,leftb,rightb,x2,y2;
  textbackground(0);
  x1=y1=1;
  clrscr();
  while (!kbhit())
  {
    read_stick(x,y,btop,bbotom);
    gotoxy(1,1);
    textcolor(15);
    textbackground(0);
    cprintf("                                                 \r");
    cout <<"JOYSTICK: x=" << x <<" y="<< y <<" top button="<< btop <<" botom button="<< bbotom << "\n";
    gotoxy(x1,y1);
    textcolor(0);
    textbackground(0);
    cprintf(" ");
    gotoxy(x2,y2);
    cprintf(" ");
    x1=(x/2)-9;
    y1=(y/6)-1;
    if (x1<=1) x1=1;
    if (y1<=1) y1=1;
    if (x1>=80) x1=80;
    if (y1>=24) y1=24;
    gotoxy(x1,y1);
    if (btop==1) textcolor(1);else textcolor(15);
    if (bbotom==1) textbackground(2);else textbackground(7);
    cprintf("J");
    read_mouse((int *)&x,(int *)&y,(int *)&btop);
    x/=8;
    y/=8;
    if (y==0) y=1;
    if (btop==1) leftb=1;else leftb=0;
    if (btop==2) rightb=1;else rightb=0;
    if (btop==3) { leftb=1; rightb=1;}
    textcolor(15);
    textbackground(0);
    gotoxy(1,2);
    cprintf("                                                 \r");
    cout <<"MOUSE:    x=" << x <<" y="<< y <<" left button="<< leftb <<" right button="<< rightb << "\n";
    if (leftb==1) textcolor(1);else textcolor(15);
    if (rightb==1) textbackground(2);else textbackground(7);
    x2=x+1;
    y2=y;
    gotoxy(x+1,y);
    cprintf("M");
  }
}
