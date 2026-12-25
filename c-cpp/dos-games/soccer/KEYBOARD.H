#ifndef __KBRD___H
#define __KBRD___H
#include <bios.h>
#include <dos.h>
  class KEYBOARD {
    public:
     int get(void) { return bioskey(0); };
     int special(void) { return bioskey(2); };
     void clear(void);
     int scan(void) { return inportb(0x60); };
     int keypressed(void) { return bioskey(1); };
     void wait(void);
  };
void KEYBOARD::wait(void)
{
   unsigned char key=inportb(0x60);
   while (inportb(0x60)==key);
}
void KEYBOARD::clear(void)
{
  asm {
    mov ah,0ch
    mov al,00h
    int 21h
  }
}

 KEYBOARD keyboard;
#endif