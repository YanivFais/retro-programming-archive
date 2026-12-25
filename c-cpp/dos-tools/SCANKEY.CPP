
#include <conio.h>
#include <stdio.h>

int main(void)
{
  int c;
  int extended = 0;
  c = getch();
  if (!c)
    extended = getch();
  if (extended)
    printf("The character is extended %c %i \n",extended,extended);
  else
    printf("The character isn't extended %c \n",c);

  return 0;
}

