#include <stdio.h>
#include <dos.h>
void main()
{
void clear();
  int key,oldkey=key;
  long z=0;
  while (key!=129) {
    if (z==90000) { printf("no key,%i,%c\n",key,key,oldkey); z=0; };
    z++;
    key=inportb(0x60);
    if (key<0x80) {
      oldkey=key;
      while (key==oldkey) {
	oldkey=key;
	key=inportb(0x60);
	clear();
	printf("key pressed=%i,%c\n",key,key);
      }
      z=90000;
    }
  }
}
void clear()
{
  asm {
    mov ah,0ch
    mov al,00h
    int 21h
  }
}