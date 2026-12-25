#include <stdio.h>
#include <io.h>
#include <fcntl.h>
int main(int argc,char *argv[])
{
  if (argc<3) {
    printf("MUST come with parameters!!! \n");
    printf("EXAMPLE: comp autoexec.bat autoexec.old\n");
    return -2;
  }
  else {
    int result=0;
    long times=0;
    int f1=open(argv[1],O_RDONLY|O_BINARY);
    int f2=open(argv[2],O_RDONLY|O_BINARY);
    if (f1==-1) printf("%s not found!! \n",argv[1]);
    if (f2==-1) printf("%s not found!! \n",argv[2]);
    printf("comparing %s and %s.\n",argv[1],argv[2]);
    unsigned char ch1,ch2;
    unsigned int ich1,ich2;
    while ((!eof(f1))&&!eof(f2)) {
      read(f1,(unsigned char *)&ch1,1);
      read(f2,(unsigned char *)&ch2,1);
      if (ch1!=ch2) {
	ich1=ch1;
	ich2=ch2;
	printf("non identical at %u ",tell(f2));
	printf("%s='%c':%u,%s='%c':%u.\n",argv[1],ch1,ich1,argv[2],ch2,ich2);
	lseek(f1,0,0);
	result=1;
	times++;
	if ((times%23)==0) getc(stdin);
      }
    }
    if (result==1) {
      printf("files aren't identical,discovered %u nonidentical places.\n",times);
    }
    if (result==0) {
      printf("files are identical.\n");
    }
    if ((filelength(f1))!=(filelength(f2))) {
      printf("warning:%s size is %u ",argv[1],filelength(f1));
      printf("and %s size is %u !!\n",argv[2],filelength(f2));
    }
    return result;
  }
}