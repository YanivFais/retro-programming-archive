#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <io.h>
#include <grp.h>
#include <mcga.h>
#include <bios.h>
void main(void)
{
  int i=open("graphics\\field.pic",O_RDONLY|O_BINARY);
  if (i==-1) return;
  unsigned char pxl;
  initgrp(g320x200x256);
  LoadCOL("colors.col");
  for (int y=0;y<508;y++)
    for (int x=0;(x<2008)&&(bioskey(1)==0);x++) {
      read(i,(unsigned char*)&pxl,1);
      if ((x>2008-320)&&(y>508-200)) putpxl(x-(2008-320),y-(508-200),pxl);
    }
  initgrp(3);
}