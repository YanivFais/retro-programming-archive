#include <io.h>
#include <stdio.h>
#include <fcntl.h>
void main(void)
{
  int handle;
  int f=open("test.rel",O_BINARY|O_CREAT);
  float z=2000e45;
  write(f,(float*)&z,sizeof(z));
  printf("%f\n",z);
  unsigned char i[sizeof(z)];
  lseek(f,0,0);
  for (int x=0;x<sizeof(z);x++) {
    read(f,(unsigned char *)&i[x],1);
    printf("%c=%i=%X ",i[x],i[x],i[x]);
  }
  printf("\n0x");
  for (x=0;x<sizeof(z);x++)
    printf("%X",i[x]);
  puts("");
  close(f);
}