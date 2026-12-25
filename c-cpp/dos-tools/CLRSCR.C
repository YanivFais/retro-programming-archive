void clrscr2(unsigned char color)
{
 // use this 4 text mode
 // it clears the screen with color
 asm {
   mov ax,0b800h
   mov es,ax
   mov di,0
   mov ah,[color]
   shl ah,4
   mov al,0
   mov cx,2000
   rep stosw
 }
}
void clrscr3(unsigned char color)
{
 // use this 4 graphics mode
 // it clears the screen with color
 asm {
   mov ax,0a000h
   mov es,ax
   mov di,0
   mov al,[color]
   mov cx,64000  // 64000 4 320*200*256 means maxx*maxy
   rep stosb
 }
}
void main(void)
{
  clrscr2(1);
}