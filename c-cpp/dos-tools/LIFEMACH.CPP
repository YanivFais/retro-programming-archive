#include "scankey.h"
#include <stdio.h>
#include <conio.h>
#include <mcga.h>
unsigned char points[320],x;
int key,i;
void main(void)
{
  setgraphmode(0x13);
  for (i=0;i<=320;i++) {
    points[i]=100;
    setpixel(i,points[i],1);
  }
  while (key!=27) {
    if (key!=0) {
      switch (key) {
	case 72:x--;break;
	case 80:x++;break;
      }
      for (i=0;i<=320;i++) {
	setpixel(i,points[i],1);
      }
    }
    key=scankey();
  }

  setgraphmode(0x3);
}