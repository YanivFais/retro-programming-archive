#include <graph.h>
#include <gif.h>
#include <pcx.h>
#include <stdio.h>
void main(void)
{
  initgraph(D800x600);
  PCX pic("lakers.pcx");
  pic.put(0,0);
  pic.setpalette();
  char * a;
  pic.toraw();
  pic.put(0,0);
  gets(a);
  closegraph();
}
