#include <alloc.h>
#include <mcga.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <fcntl.h>
void main(void)
{
  unsigned int y,x,i,t2;
  unsigned char p,t;
  if (errno==0) {
    setgraphmode(19);
    fstream spr("c:\\games\\fifa\\sprites\\champs.spr",ios::in|ios::binary);
    for (y=0;y<200;) {
      for (t2=x=0;x<320;x=i) {
	spr.read((unsigned char *)&p,1);
	spr.read((unsigned char *)&t,1);
	t+=t2;
	for (i=x;i<t;i++)	setpixel(i,y,p);
	t2=t;
      }
    }
    getch();
    setgraphmode(3);
  }

}
