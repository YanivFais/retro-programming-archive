# include "ximages2.h"
# include  <mcga.h>
# include  <stdlib.h>
# include  <alloc.h>
void main(void)
{
  initgraph(0x13);
  for (int x,y=200,i=0;y>0;y--,i++)
    Line(0,0,320,y,i);
  for (x=0,i=0;x<320;x++,i++)
    Line(0,0,x,70,i*2);
  void far * p=farcalloc(1000,1);
  getpic(60,15,93,48,1,p);
  bar(0,0,320,200,2);
  fullcheckoverputpic(100,-10,0,p);
  fullcheckoverputpic(100,100,0,p);
  fullcheckoverputpic(300,100,0,p);
  fullcheckoverputpic(100,180,0,p);
  fullcheckoverputpic(300,180,0,p);
  fullcheckoverputpic(-10,60,0,p);
  fullcheckoverputpic(-10,-10,0,p);
  fullcheckoverputpic(300,-10,0,p);
  fullcheckoverputpic(-10,180,0,p);
  farfree(p);
  initgraph(3);
}