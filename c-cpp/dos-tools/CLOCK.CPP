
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
extern unsigned _heaplen = 1024;
extern unsigned _stklen  = 512;

void interrupt ( *oldhandler)(__CPPARGS);

typedef unsigned int (far *s_arrayptr);

long far *time1=(long far *)MK_FP(0x40,0x6c);
void interrupt handler(__CPPARGS)
{
   s_arrayptr screen[80];
   static int hour,min,sec;
   static char str[10];
   div_t x;

/* For a color screen the video memory is at B800:0000.
   For a monochrome system use B000:000 */
   screen[0] = (s_arrayptr) MK_FP(0xB800,0);

/* increase the counter and keep it within 0 to 9 */
/*      Hour:=Time Div 65520;                { Calculate Hours. In Each Hour }
					   { 18.2 * 60 * 60 Pulses         }
      Minute:=Time Mod 65520 Div 1092;     { Calculate Minutes. In Each    }
					   { Minute 18.2 * 60 Pulses       }
      Sec:=Round((Time Mod 65520 Mod 1092) / 18.2) Mod 60; { Seconds       } */
      hour=*time1 / 65520;                /*Calculate Hours. In Each Hour */
					   /*18.2 * 60 * 60 Pulses         */
      min=*time1%65520/1092;     /*Calculate Minutes. In Each    */

      sec=*time1 % 65520 % 1092;
      sec/=18.2;
      sec%=60;

      sec-=27;  /*fixing mistakes in previous alogrithem...*/
      if (sec<0) {
	min--;
	sec+=60;
      }


/* put the number on the screen */
   itoa(hour,str,10);
   if (hour<10) {
     str[1]=str[0];
     str[0]='0';
   }
   screen[0][72] = str[0] + ATTR;
   screen[0][73] = str[1] + ATTR;
   screen[0][74] = ':' + ATTR;
   itoa(min,str,10);
   if (min<10) {
     str[1]=str[0];
     str[0]='0';
   }
   screen[0][75] = str[0] + ATTR;
   screen[0][76] = str[1] + ATTR;
   screen[0][77] = ':' + ATTR;
   itoa(sec,str,10);
   if (sec<10) {
     str[1]=str[0];
     str[0]='0';
   }
   screen[0][78] = str[0] + ATTR;
   screen[0][79] = str[1] + ATTR;

/* call the old interrupt handler */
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

