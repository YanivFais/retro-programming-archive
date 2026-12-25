#include <mcga.h>
#include <conio.h>
void main (void)
{
  setgraphmode(0x13);
  PrintStr(10,10,"1234567890abcdefghijk",10,1);
  getch();
  setgraphmode(3);

}