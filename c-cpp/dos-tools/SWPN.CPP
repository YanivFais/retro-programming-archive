
/* spawnl example
ßßßßßßßßßßßßßßßß*/

#include <process.h>
#include <stdio.h>
#include <conio.h>

void spawnl_example(void)
{
   int result;

   clrscr();
   result = spawnl(P_WAIT, "c:\\sbpro\\playcd\\cdplyr.exe", NULL);
   if (result == -1)
   {
      perror("Error from spawnl");
      exit(1);
   }
}


void spawnle_example(void)
{
   int result;

   clrscr();
   result = spawnle(P_WAIT, "c:\\sbpro\\playcd\\cdplyr.exe", NULL, NULL);
   if (result == -1)
   {
      perror("Error from spawnle");
      exit(1);
   }
}

int main(void)
{
  spawnl_example();
  spawnle_example();
  return 0;
}

