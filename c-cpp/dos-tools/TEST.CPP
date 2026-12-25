#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <mcga.h>
void main(void)
{
  for (int i=0x13;i<0x5f;i++) {
     setgraphmode(i);
     box(100,100,1000,800,200);
     for (int a=0;a<200;a++) setpixel(a,40,rand()%256);
     printf("%d",i);
     getch();
  }
}

