#include <conio.h>
#include <stdio.h>
#pragma warn -rvl
unsigned char  GetScanKey(void)
  {
   unsigned char Scan;
   asm {
      mov ah, 10h
      int 16h
      mov byte ptr Scan, ah;
    }
  } /* Uses DOS function to retreive scan code rather than ASCII code */
#pragma warn +rvl
void main()
{
  unsigned char key;
  do {
      if (kbhit()) {
	key = GetScanKey();
	printf("key pressed : %c %i\n",key,key);
      }
  } while (key!=1);
}
