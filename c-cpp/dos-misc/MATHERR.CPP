/*#include <signal.h>

int main(void)
{
   int a, b;

   a = 10;
   b = 0;
   if (b == 0)
   /* preempt divide by zero error */
 /*     raise(SIGFPE);
   a = a / b;
   return 0;
} */


/* This example installs a signal handler routine for SIGFPE,
   catches an integer overflow condition, makes an adjustment
   to AX register, and returns.  This example program MAY cause
   your computer to crash, and will produce runtime errors
   depending on which memory model is used.
*/

//#pragma inline
#include <stdio.h>
#include <signal.h>

   typedef void (*fptr)(int);


void Catcher(int *reglist)
{
   printf("Caught it!\n"); //*(reglist + 8) = 3; /* make return AX = 3 */
}

int main(void)
{
   signal(SIGFPE, (fptr)Catcher);  /* cast Catcher to appropriate type */
   float a=2,b=0,c;
   c = 0 / 0;
   raise(SIGFPE);
   return 0;
}
/*#include <math.h>
#include <string.h>
#include <stdio.h>

int matherr (struct exception *a)
{
  if (a->type == DOMAIN)
    if (!strcmp(a->name,"/")) {
      a->retval = sqrt ((a->arg1)+1);
    return 1;
    }
  return 0;
}

int main(void)
{
  double x = -2.0, y;
  y = sqrt(x) + 0;
  printf("Matherr corrected value: %lf\n",y);
  return 0;
}


  */