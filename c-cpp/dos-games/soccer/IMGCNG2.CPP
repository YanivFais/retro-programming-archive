#include <dos.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <io.h>
#include <dir.h>
#include <strings.h>

int main(void)
{
  ffblk imgs;
  char *path=(char *)malloc(80);
  char *path2=(char *)malloc(80);
  path2="c:\\apps\\graphics\\draw\\pics\\r\\";
  strcpy(path,path2);
  strcat(path2,"*.img");
  findfirst(path2,&imgs,0x3f);
  int num=7;
  int c,c1;
  char * nm=(char*)malloc(10);
  do {
    char *fileDrive=(char *)malloc(80);
    char *fileDir=(char *)malloc(80);
    char *fileFile=(char *)malloc(80);
    char *fileExt=(char *)malloc(80);
    int done;
    strcpy(path2,path);
    strcat(path2,imgs.ff_name);
    FILE * imgf=fopen(path2,"rb");
    strcpy(path2,path);
    strcat(path2,imgs.ff_name);
    fnsplit(path2, fileDrive, fileDir, fileFile, fileExt);
    FILE * i;
    nm = strcat(fileDrive,fileDir);
    nm = strcat(fileDrive,fileFile);
    nm = strcat(fileDrive,".im");
    i = fopen(fileDrive, "w+b" );
    if (i==NULL)
    {
      printf("Error:%s\n",sys_errlist[errno]);
      return 1;
    }
    num++;
    fread((void *)nm,7,1,imgf);
    fwrite((void *)nm,7,1,imgf);
    for (c=0;c!=EOF;) {
      c=fgetc(imgf);
      c1=c+128;
      if (fputc(c1,i)==EOF) printf("erorr\n");
    }
    fclose(i);
    fclose(imgf);
    errno=0;
  } while (findnext(&imgs)==0);
  return 0;
}