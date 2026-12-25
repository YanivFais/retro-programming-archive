#include <mcga.h>
#include <ximages2.h>
#include <dos.h>
#include <conio.h>
#include <kbhit2.h>
#include <yf.h>
#define  TRUE                    0
#define  FALSE                   1

  SCREEN screen(MCGA);
  YF soccer;
void main(void)
{
  XFPICTURE field("graphics\\field.pic");
  unsigned char  Key,SK;                   /* Variable used to check if a key has been pressed */
  int   X,Y;
  int xp=0,yp=0;
  if (field.error()==NOXMS)       /* if no XMS driver present then do not use XMS */
    return;
  loadcol("field.col");
  Y =  0;
  X =  0;
  do {
    if (kbhit()) {
      field.fullput(X,Y);
//    field.picput(30,30,X,Y,X+250,Y+130,2005);

     Key=inportb(0x60);
      switch (Key) {
	case 72:(--yp);break;
	case 75:(--xp);break;
	case 77:(++xp);break;
	case 80:(++yp);break;
      }
      X+=xp;
      Y+=yp;
      if (X<0) X=0;
      if (X>2005-320) X=2005-320;
      if (Y<0) Y=0;
      if (Y>508-200) Y=508-200;
    }
  } while (Key!=1);  /* exit the loop if a key has been pressed */
}
