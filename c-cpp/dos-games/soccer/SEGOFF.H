#ifndef SEGOFF__H
#define SEGOFF__H
#include <dos.h>
void segoff(unsigned& seg,unsigned& off)
{

  _AX = off;
  _DX = seg;
Do:asm {
    cmp ax,16
    jl  Exit
    sub ax,16
    inc dx
    jmp Do
  }
Exit:
  off = _AX;
  seg = _DX;
}
void segoff(unsigned& seg,unsigned long& off)
{
  for (;off>16;off-=16,seg++);
}

void segoff(void * P)
{
  unsigned seg=FP_SEG(P),off=FP_OFF(P);
  segoff(seg,off);
  P = MK_FP(seg,off);
}
#endif