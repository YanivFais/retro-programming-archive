#include <iostream.h>
#include <dos.h>
#include <stdio.h>
#include <conio.h>
#include <joystick.h>
void main(void)
{
  int key,a,b;
  int xs,ys;
  char * str;
  clrscr();
  puts("move joy stick as far as he can go...(top-left&bottom-right)");
  calibrate_stick();
  while (!kbhit()) {
     key=key_stick(a,b);
     switch (key) {
       case 71:str="Up Left";break;
       case 72:str="Up";break;
       case 73:str="Up Right";break;
       case 75:str="Left";break;
       case 76:str="Middle";break;
       case 77:str="Right";break;
       case 79:str="Down Left";break;
       case 80:str="Down";break;
       case 81:str="Down Right";break;
     }
     gotoxy(1,1);
     cprintf("The JoyStick Is In The %s Bound & A Button=%i,B Button=%i                    ",str,a,b);
  }
}