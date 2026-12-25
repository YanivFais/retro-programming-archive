#ifndef P_CRT__H
#define P_CRT__H
#include <stdio.h>
#include <dos.h>
#include <conio.h>
#define ptrue 1
#define pfalse 0
/*int Extended;
typedef unsigned char BiosArrayB[64000];
BiosArrayB *KeyBuf= (BiosArrayB *)0x00400000;
unsigned KeyBufEnd=peek(0x40,0x40),KeyBufSta=peek(0x0040,0x41);*/
unsigned * CurCha = (unsigned int *)0x0040001A;
unsigned * NexOpe = (unsigned int *)0x0040001C;
/*char readkey(void)
{
  char rvl;

  if (Extended==ptrue)
  {
    rvl = *KeyBuf[*CurCha+1];
    Extended = pfalse;
    *CurCha+=2;
    if (*CurCha==KeyBufEnd)
      *CurCha = KeyBufSta;
  }
  else
    {
    while (*CurCha==*NexOpe) ;
    rvl = *KeyBuf[*CurCha];
    if (*KeyBuf[*CurCha]==0) {
      if (*KeyBuf[*CurCha+1]==0)
	  Extended = ptrue;
      }
    else
      {
      Extended = pfalse;
      (*CurCha+=2);
      if (*CurCha==KeyBufEnd)
	*CurCha = KeyBufSta;
      }
    }
  return rvl;
}
*/
int keypressed(void)
{
  if (*CurCha!=*NexOpe) return 0;else return 1;
}

void main()
{
  char ch, scan;
  while (ch!=1) {
  if (!keypressed()) {
    asm {
      mov ah,00h
      int 16h
      mov ch,al
      mov scan,ah
    }
//    ch = getch();
    printf("pressed=%i %c  %c %i,%c %i\n",scan,ch,*CurCha,*CurCha,*NexOpe,*NexOpe);
  }
  }
}
#endif