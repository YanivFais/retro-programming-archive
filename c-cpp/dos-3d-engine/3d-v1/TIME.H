#ifndef __TIME_INT___H
#define __TIME_INT___H

#ifndef __cplusplus
	 #error TIME TO USE C++
#endif


#include <stdio.h>
#include <dos.h>

	void interrupt NewTimeInt(...);
	void interrupt ( *OldTimeInt)(...);
	void InitTime(void);
	void RestoreTime(void);
	void Wait(unsigned char time2wait);
  unsigned char ClockTick;

void interrupt NewTimeInt(...)
{
  OldTimeInt();
  ClockTick++;
}

void InitTime(void)
{
   OldTimeInt = getvect(0x1C);
   setvect(0x1C, (NewTimeInt));
   asm sti;
}

void RestoreTime(void)
{
	setvect(0x1C, OldTimeInt);
	asm sti;
}

void Wait(unsigned char time2wait)
{
  do { } while (ClockTick <= time2wait);
  ClockTick = 0;
}

#endif