#ifndef __FUNCS___H
#define __FUNCS___H
void  stop(void)
{
  asm {
	  MOV   DX,3DAh
      }
Wait:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JZ    Wait
	  }
Retr:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JNZ   Retr
	  }
}

#endif