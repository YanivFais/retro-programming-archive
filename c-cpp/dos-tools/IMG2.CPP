#include <conio.h>
#include <mcga.h>
#include <images.h>
#include <alloc.h>
void main(void)
{
 setgraphmode(0x13);
 while (!kbhit())
   box(rand()%320,rand()%200,rand()%320,rand()%200,rand()%256);
 void far *P;
 P=farmalloc(getsize(0,0,319,199));
 GetPic(0,0,319,199,0,P);
 clearscreen(0);
 getch();
 getch();
 FastPutPic(0,0,P);
 getch();
 farfree(P);
 setgraphmode(0x3);
}