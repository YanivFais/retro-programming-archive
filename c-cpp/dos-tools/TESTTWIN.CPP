//#include <twindows.h>
#include <dos.h>
#include <conio.h>
struct PointCRT {
  char CHAR;
  unsigned ForeGround:4;
  unsigned BackGround:3;
  unsigned Blink:1;
};
struct TEXT25x80x16 {
  PointCRT Data[25][80];
};
void main(void)
{
  clrscr();
  TEXT25x80x16  *t;
  t = (TEXT25x80x16*) MK_FP(0xB800,0);
  for (int i=0;i<20;i++) {
    (*t).Data[10][i].CHAR = 'a';
    (*t).Data[10][i].ForeGround = i + 7;
    (*t).Data[10][i].BackGround = i;
    delay(100);
  }
}