/*****
                              _kbhit()

      This function reads a character from the keyboard--if one is
   ready--using interrupt 0x21. If a character is not ready, the
   function returns zero. Characters are not echoed to the screen. An
   extended key code is returned as the scan code plus 0x100. ASCII
   characters are returned.

      NOTE: THIS VERSION IS USED INSTEAD OF LISTING 3.5 IF INTDOS()
   DOES NOT RETURN FLAG REGISTER.

   Argument list:    void

   Return value:     int       0              no key pressed
                               1 < c < 128    ASCII character
                               c > 256        extended key code

      CAUTION: Depending on your compiler, you might need to change
   the following keyword "asm" to "_asm" or some other keyword. The
   following code is for the Borland compiler.

*****/

int _kbhit(void)
{
   unsigned  flag;
   unsigned char c;

   asm mov c, 0
   asm mov flag, 0
 loop1:
   asm mov dl,0ffh
   asm mov ah, 06h
   asm int 21h
   asm jz clear
   asm cmp al, 0
   asm jne good
   asm mov flag, 100h
   asm jmp loop1
 clear:
   asm mov al, 0
 good:
   asm mov c, al

   return (int) (c + flag);
}
