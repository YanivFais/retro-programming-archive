#include <dos.h> //for MK_FP

unsigned char Mem (unsigned int seg,unsigned int off);
void Mem (unsigned int seg,unsigned int off,unsigned char value);
unsigned int  MemW(unsigned int seg,unsigned int off);
void MemW(unsigned int seg,unsigned int off,unsigned int  value);
unsigned long MemL(unsigned int seg,unsigned int off);
void MemL(unsigned int seg,unsigned int off,unsigned long value);

unsigned char Mem(unsigned int seg,unsigned int off)
{
  unsigned char *memptr=(unsigned char *)MK_FP(seg,off);
  return *memptr;
}

void Mem(unsigned int seg,unsigned int off,unsigned char value)
{
  unsigned char *memptr=(unsigned char *)MK_FP(seg,off);
  *memptr=value;
}

unsigned int  MemW(unsigned int seg,unsigned int off)
{
  unsigned int *memptr=(unsigned int *)MK_FP(seg,off);
  return *memptr;
}

void Mem(unsigned int seg,unsigned int off,unsigned int value)
{
  unsigned int *memptr=(unsigned int *)MK_FP(seg,off);
  *memptr=value;
}

unsigned long MemL(unsigned int seg,unsigned int off)
{
  unsigned long *memptr=(unsigned long *)MK_FP(seg,off);
  return *memptr;
}

void Mem(unsigned int seg,unsigned int off,unsigned long value)
{
  unsigned long *memptr=(unsigned long *)MK_FP(seg,off);
  *memptr=value;
}


