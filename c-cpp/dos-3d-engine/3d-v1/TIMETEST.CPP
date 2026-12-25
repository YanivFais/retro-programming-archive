#include "time.h"
#include <stdio.h>
void main(void)
{
  InitTime();
//  Wait(0);
  for (float f=0;f<9E9;f++)
    printf("%i %f\n",ClockTick,f);
  RestoreTime();
}