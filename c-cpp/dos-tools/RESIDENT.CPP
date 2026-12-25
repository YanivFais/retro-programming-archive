extern unsigned _heaplen = 1700;
extern unsigned _stklen  = 1024;
#include "resident.h"
#include <dos.h>

void Tsr(void)
{
	     for (int i=0;i<100;i++)
	       poke(0xb800,i,140);
}

void main(void)
{
     res_init();
     if (run_res(&Tsr,print_scr_key,print_scr_key)==true)
	{
	     printf("captures 320*200*256C by pressing PrintScreen to file picst?.pic picst?.col");
	     keep(0, (_SS + (_SP/16) - _psp));
	}
}
