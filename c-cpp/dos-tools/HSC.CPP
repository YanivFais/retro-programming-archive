#include <stdio.h>
#include <hsc.h>
void main(int argc,char * argv[])
{
  char * fname=(char *)malloc(50);
  if (argc<2) {
    puts("type in name of a .HSC file:");
    gets(fname);
  }
  else fname=argv[argc-1];
  HSC hsc(fname);
  if (hsc.error()<=0) return;
  puts("playing.\npress [ENTER] to continue...");
  hsc.play();
  gets(fname);
  puts("fading .\npress [ENTER] to continue...");
  hsc.fade();
  gets(fname);
  puts("done.");
  hsc.stop();
  free(fname);
}