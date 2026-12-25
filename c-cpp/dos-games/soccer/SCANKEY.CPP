#include <conio.h>
#include <stdio.h>
#include <dos.h>
void main()
{
/*char scankey(void);
  int key,oldkey=key;
  long z=0;
  while (key!=129) {
    if (z==90000) { printf("no key,%i,%c\n",key,key,oldkey); z=0; };
    z++;
    key=scankey();
    if (key<0x80) {
      oldkey=key;
      while (key==oldkey) {
	oldkey=key;
	key=scankey();
      }
      z=90000;
    }
  }*/
  int key,okey;
  while (key!=1) {
    if (kbhit()) {
      key=getch();
      printf("key=%i\n",key);
      okey=key;
    }
    if ((okey==13)) {
      printf("key = %i\n",key);
    }
  }
}
char scankey(void)
{
  char rvl;
  asm {
    mov ah,01h
    int 16h
    mov rvl,ah
    jz nopressed
  }
  pressed:{
   printf("key pressed=%i,%c\n",rvl,rvl); asm jmp exit };
  nopressed:printf("no key\n");
  exit:
  asm {
    mov ah,0ch
    mov al,00h
    int 21h
  }
  return rvl;
}
