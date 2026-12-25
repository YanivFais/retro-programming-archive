# ifndef ___TIMER_H
# define ___TIMER_H

#define TIMER_NOT_INITED 0
#define TIMER_RUNNING 1

#include <sys/timeb.h>

class TIMER {
   timeb t0,t;
   int status:4;
  public:
   TIMER(void) { status = TIMER_NOT_INITED;};
   void reset(void) { ftime(&t0); status = TIMER_RUNNING; };
   float Scheck(void); // returns secons(+100) passed
};

float TIMER :: Scheck(void)
{
  if (status==TIMER_RUNNING) {
    ftime(&t);
    return ((float)(1000-t0.millitm+t.millitm)/1000) + (t.time - t0.time) -1;
  }
  return TIMER_NOT_INITED;
}

# endif