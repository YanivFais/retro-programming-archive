#include <dos.h>
#include <stdio.h>
#include <bios.h>
#include <ctype.h>
#include "funcs.h"

#define RIGHT  0x01
#define LEFT   0x02
#define CTRL   0x04
#define ALT    0x08

int main(void)
{
   int key, modifiers;

   /* function 1 returns 0 until a key is pressed */
// while (bioskey(1) == 0);

   /* function 0 returns the key that is waiting */
   while (key!=1) {
     if (bioskey(1)!=0) {
       key=inportb(0x60);
       while (inportb(0x60)==key) ;
       printf("[\n");
       asm {
	 mov ah,0ch
	 mov al,00h
	 int 21h
       }
     }
   }
   return 0;
}

/*#include <stdio.h>
#include <bios.h>
void main()
{
  int i;
  while (i!=1) {
    i=bioskey(0);
    printf("key=%i\n",i);
  }
} */