#include <mouse1.h>
#include <dos.h>
#include <conio.h>
#include <stdio.h>
#include <twindows.h>
void main(void)
{
  int i,c;
  WINDOW win;
  mouse_vrange1(0,192);
  mouse_hrange1(0,632);
  textbackground(1);
  clrscr();
  for (i=0;i!=1999;i++,c++){
    textcolor(i%15);
    textbackground(i%7);
    cprintf("%c",219);
  }
  textcolor(15);
  textbackground(0);
  win(10,5,45,20,15,1,15,1,2,"just testing this if not enough room bla bla",38,13,((((1<<4)+1)<<8)+((unsigned char) ('Û'))));
  win.config(B11110);
  win.cls(1);
  win.fcolor(15);
  win.bcolor(2);
  char *s;
  s= (char *) malloc(2);
  s[0]=1;
  s[1]=0;
  for (i=0,c=1;i+c*50<500;i++){
    strset(s,(i%10)+48);
    win.write(i,c,3,4,s);
    if (i==50) {
      c++;
      i=0;
    }
  }
  free(s);
  mouse_cursor_on1();
/*  win.setmax(20,10);*/
  win.show();
  unsigned int x;
  unsigned char y,buttons;
  do  {
    read_mouse1(&y,&x,&buttons);
    x/=8;
    y/=8;
    gotoxy(70,24);
    cprintf("x=%d y=%d ",x,y);
  } while ((kbhit()==0)&&(win.go(x,y,buttons)!=-3));
  mouse_cursor_off1();
  textcolor(7);
  textbackground(0);
  clrscr();
}
