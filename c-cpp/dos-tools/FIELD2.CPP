#include <mcga.h>
#include <xms.h>
#include <images.h>
#include <dos.h>
#define  TRUE                    0
#define  FALSE                   1

  XFPICTURE field;
  SCREEN screen(MCGA);
void main(void)
{
  unsigned char  Key,SK;                   /* Variable used to check if a key has been pressed */
  unsigned int   X,Y;
  int xp=0,yp=0;
  if (field.NoXMS()==TRUE)       /* if no XMS driver present then do not use XMS */
    exit(1);
  else field.Load("field.pic");
  LoadCOL("field.col");
  Y = 0;
  X = 0;
  do {
//    field.fullput(X,Y,2005,160);
    field.picput(30,30,X,Y,X+250,Y+130,2005);
/*   do {
     if (Key!=SK) SK=Key;*/
     Key=inportb(0x60);
/*   } while (SK==Key);*/
    switch (Key) {
      case 72:(--yp);break;
      case 75:(--xp);break;
      case 77:(++xp);break;
      case 80:(++yp);break;
    }
    X+=xp;
    Y+=yp;
  } while (Key!=1);  /* exit the loop if a key has been pressed */
  setgraphmode(CO80);  /* get back to text mode */
}
