
// _dos_keep example
//‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹‹

/* NOTE:
  This is an interrupt service routine.
  You can NOT compile this program with Test
  Stack Overflow turned on and get an
  executable file which will operate
  correctly.  Due to the nature of this
  function the formula used to compute
  the number of paragraphs may not
  necessarily work in all cases.  Use with
  care!  Terminate Stay Resident (TSR)
  programs are complex and no other support
  for them is provided.  Refer to the
  MS-DOS technical documentation
  for more information.  */

#include <stdlib.h>
#include <dos.h>
#include <stdio.h>
#include <conio.h>
/* The clock tick interrupt */
#define INTR 0x1C
/* Screen attribute (blue on grey) */
#define ATTR 0x7900

#ifdef __cplusplus
    #define __CPPARGS ...
#else
    #define __CPPARGS
#endif

/* reduce heaplength and stacklength to make a smaller program in memory */
extern unsigned _heaplen = 4096;
extern unsigned _stklen  = 4096;

void interrupt ( *oldhandler)(__CPPARGS);


long far *time1=(long far *)MK_FP(0x40,0x6c);
void interrupt handler(__CPPARGS)
{
    char * s = "here$";
/*   static int hour,min,sec;
   static char str1[2],str2[2],str3[3];
   div_t x;

/* For a color screen the video memory is at B800:0000.
   For a monochrome system use B000:000 */
 /*  hour=*time1 / 65520;                /*Calculate Hours. In Each Hour */
					   /*18.2 * 60 * 60 Pulses         */
/*   min=*time1%65520/1092;     /*Calculate Minutes. In Each    */

/*    sec=*time1 % 65520 % 1092;
    sec/=18.2;
    sec%=60;

    sec-=27;  /*fixing mistakes in previous alogrithem...*/
/*    if (sec<0) {
      min--;
      sec+=60;
    }


/* put the number on the screen */
 /*  itoa(hour,str1,10);
   if (hour<10) {
     str1[1]=str1[0];
     str1[0]='0';
   }
   itoa(min,str2,10);
   if (min<10) {
     str2[1]=str2[0];
     str2[0]='0';
   }
   itoa(sec,str3,10);
   if (sec<10) {
     str3[1]=str3[0];
     str3[0]='0';
   }*/
   int x1=wherex();
   int y1=wherey();
   gotoxy(1,1);
//   printf("%s:%s:%s","a","b","c");//,str1,str2,str3);
   asm {
     lds dx,[s]
     mov ah,9
     int 21h
   }


/* call the old interrupt handler */
   gotoxy(x1,y1);
   oldhandler();
}

int main(void)
{

/* get the address of the current clock
   tick interrupt */
oldhandler = _dos_getvect(INTR);

/* install the new interrupt handler */
_dos_setvect(INTR, handler);

/* _psp is the starting address of the
   program in memory.  The top of the stack
   is the end of the program.  Using _SS and
   _SP together we can get the end of the
   stack.  You may want to allow a bit of
   saftey space to insure that enough room
   is being allocated ie:
   (_SS + ((_SP + safety space)/16) - _psp)
*/
_dos_keep(0, (_SS + (_SP/16) - _psp));
return 0;
}

