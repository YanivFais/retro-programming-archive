#include <fcntl.h>
#include <io.h>
#include <grp.h>
#include <conio.h>
void main()
{
  int file;
  file = open("field.pic",O_RDONLY);
  initgrp(g800x600x256);
  unsigned char ch;
  loadcol("colors.col");
  read(file,(unsigned char *)&ch,1);
  read(file,(unsigned char *)&ch,1);
  read(file,(unsigned char *)&ch,1);
  read(file,(unsigned char *)&ch,1);
  read(file,(unsigned char *)&ch,1);
  read(file,(unsigned char *)&ch,1);
  read(file,(unsigned char *)&ch,1);
  for (int y=0;y<508;y++)
    for (int x=0;x<2005;x++) {
      read(file,(unsigned char *)&ch,1);
      putpxl(x,y,ch);
    }
  initgrp(3);

}
