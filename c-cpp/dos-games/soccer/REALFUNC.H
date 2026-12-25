#ifndef __REAL_FUNCTIONS__PASCAL____H
#define __REAL_FUNCTIONS__PASCAL____H
#include <stdlib.h>

long trunc(double real)
{
  char string[25];
  gcvt(real,25,string);
  return atof(string);
}

long round(double real)
{
  char string[25];
  long l;
  gcvt(real,25,string);
  l = atol(string);
  real-=l;
  if (real>0.5) return l+1;else return l;
}

#endif