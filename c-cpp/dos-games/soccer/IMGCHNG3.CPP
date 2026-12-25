#include <dos.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <io.h>
#include <dir.h>
#include <strings.h>

int main(void)
{
    FILE * imgf=fopen("move.im2","rb");
    if (imgf==NULL)
    {
      printf("Error:%s\n",sys_errlist[errno]);
      return 1;
    }
    FILE * i;
    i = fopen("moves.imc", "w+b" );
    if (i==NULL)
    {
      printf("Error:%s\n",sys_errlist[errno]);
      return 1;
    }
    unsigned x,y,size,num;
    int c,chr,chw;
    chr=fgetc(imgf);
    fputc(chr,i);
    while (!feof(imgf)) {
/*      fread((unsigned *)&x,2,1,imgf);
      fread((unsigned *)&y,2,1,imgf);
      fread((unsigned *)&size,2,1,imgf);
      fread((unsigned char*)&c,1,1,imgf);
      fwrite((unsigned *)&x,2,1,i);
      fwrite((unsigned *)&y,2,1,i);
      fwrite((unsigned *)&size,2,1,i);
      fwrite((unsigned char*)&c,1,1,i);
      for (num= (x+1)*(y+1);num>0;num--) {*/
	chr=fgetc(imgf);
	switch (chr) {
	  case 4:chw=12;break;
	  case 5:chw=13;break;
	  case 6:chw=14;break;
	  case 7:chw=15;break;
	  default:chw=chr;
	}
	if (chr!=EOF) fputc(chw,i);
//      }
    }
    fseek(i,6845L,0);
    chw=7;
    fputc(chw,i);
    fseek(i,33586L+439L,0);
    chw=14;
    fputc(chw,i);
    fclose(i);
    fclose(imgf);
    errno=0;
  return 0;
}