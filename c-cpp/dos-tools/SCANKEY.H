
#include <conio.h>
#include <stdio.h>

int scankey(void)
{
  int c;
  int extended = 0;
  c = getch();
  if (!c)
    extended = getch();
  if (extended)
    return extended;
  else
    return c;
}

