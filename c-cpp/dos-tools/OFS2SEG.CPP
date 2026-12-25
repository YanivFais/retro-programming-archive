#include <dos.h>
#include <grp.h>
void main(void)
{
  unsigned of;
  unsigned ofs=of=0xA000;
  unsigned seg=0xA000;
  initgrp(0x13);
  for (int i=0;i<100;i++)
    pokeb(seg,of++,1);
  for (;ofs>16;seg++,ofs-=16) {
    pokeb(seg,ofs,2);
  }
  delay(1000);
  for (i=0,of=ofs;i<100;i++)
    pokeb(seg,of++,2);
  delay(2000);
  initgrp(3);

}