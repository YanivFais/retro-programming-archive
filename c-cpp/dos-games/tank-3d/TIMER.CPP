#include <dos.h>
#include <stdio.h>
#include "timer.h"
TIMER T;
void main(void)
{
  T.reset();
  delay(4934);
  float f=T.Scheck();
  printf("\n%f\n",f);
}