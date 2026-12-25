#include <myfont.h>
#include <mcga.h>
#include <stdio.h>
void main(void)
{
  void *fontp=malloc(1880);
  int fsize;
  setgraphmode(19);
  unsigned char *S;
  sprintf(S,"%c%c%c%c%c%c%c%c%c%c%c%c%c%c",1,2,3,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,0);
  if (Load("new.fnt",fontp,fsize)==0)
    Printf(100,100,S,12,150,fontp);
  free(fontp);
}