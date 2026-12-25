#ifndef STRINGS__H
#define STRINGS__H
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
  char * long2str(long);
  char * int2str(int);
  int str2int(char *);
  long str2long(char *);
  char * concat(int num, ...);

char * long2str(long l)
{
  char  s[50];
  ltoa(l,s,10);
  return s;
}
char * int2str(int i)
{
  char  s[50];
  itoa(i,s,10);
  return s;
}
long str2long(char*s)
{
  return atol(s);
}
int str2int(char*s)
{
  return atoi(s);
}
char * concat(int num, ...)
{
   char a[100],*b;
   b=(char *)malloc(200);
   int i=1;
   va_list ap;
   int arg;
   va_start(ap, num);
   (b = va_arg(ap,char *));
   strcpy(a,b);
   while (i<num) {
     (b = va_arg(ap,char *));
     strcat(a,b);
     i++;
   }
   va_end(ap);
   free(b);
   return a;
}
#endif
