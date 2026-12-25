#include  <alloc.h>
#include  <mem.h>
#include  <Dos.h>
#include  <Dir.h>
#include  <stdlib.h>
#include  <conio.h>
#include  <stdio.h>
#include  <string.h>
#define MAXFILES 16000
#define MAXDIRS  500
struct DIRS {
	 unsigned num;
	 char name[MAXPATH];
       };
struct ffblk2 {
	 char ff_name[13];
	 long ff_fsize;
       };
typedef ffblk2 * far POINTERS[MAXFILES];
unsigned long bytes,files=0,dirs=0,sf=0,comp=0;
char *argv1;
POINTERS ptrs;
DIRS dnnn[MAXDIRS];  //Directory Name aNd Number
FILE *out;

void scan_subs(char fullpath[MAXPATH])
{
  errno=0;
  ffblk DirInfo,FileInfo;
  unsigned char i;
  char p[MAXPATH],f[MAXPATH];
  strcpy(p,fullpath);
  strcpy(f,fullpath);
  strcat(p,"*.*");
  strcat(f,"*.*");
  findfirst(f,&FileInfo,FA_ARCH);
  while (errno==0)
  {
    gotoxy(37,2);
    printf("%lu",dirs);
    gotoxy(62,2);
    files++;
    bytes+=FileInfo.ff_fsize;
    ptrs[files]=(ffblk2 *) farmalloc(sizeof(ffblk2));
    if (ptrs[files]==NULL) exit(1);
    printf("%lu",files);
    for (i=0;i<13;i++)
	     ptrs[files]->ff_name[i]  = FileInfo.ff_name[i];
    ptrs[files]->ff_fsize = FileInfo.ff_fsize;
    findnext(&FileInfo);
  }
  errno=0;
  findfirst(p,&DirInfo,FA_DIREC);
   while (errno == 0)
   {
    if ((((DirInfo.ff_attrib)<<3)/128==1)&&((DirInfo.ff_name[0])!= ('.')))
      {
	dirs++;
	dnnn[dirs].num = files;
	strcpy(p,fullpath);
	strcat(p,DirInfo.ff_name);
	strcat(p,"\\");
	strcpy(dnnn[dirs].name,p);
	scan_subs(p);
       }
    errno=0;
    findnext(&DirInfo);
   }
}

void scan_files(void)
{
  gotoxy(20,3);
  printf("FILE NUMBER:");
  for (unsigned a=1;a<=files;a++) {
    gotoxy(32,3);
    printf("%u",a);
    for (unsigned b=1;b<=files;b++) {
      if (strcmp(ptrs[a]->ff_name,ptrs[b]->ff_name)==0) {
   //	|| (ptrs[a]->ff_fsize==ptrs[b]->ff_fsize)) {
	if (a-b!=0) {
	  for (unsigned c=0;a>=dnnn[c].num;c++);
	  c--;
	  fprintf(out,"%s%s,%lu ?=? ",dnnn[c].name,ptrs[a]->ff_name,ptrs[a]->ff_fsize);
	  for (c=0;b>=dnnn[c].num;c++);
	  c--;
	  fprintf(out,"%s%s,%lu\n",dnnn[c].name,ptrs[b]->ff_name,ptrs[b]->ff_fsize);
	}
      }
    }
  }
}
void Scan(void)
{
void scan_subs(char[MAXPATH]);
void scan_files(void);
  fprintf(out,"THE \"YANIV FAIS'S FIND SAME FILE UTILITY\"\n");
  fprintf(out,"=============================================\n");
  textbackground(0);
  char s[MAXPATH];
  clrscr();
  textcolor(15);
  textbackground(1);
  cprintf("The Y.F.F.S.F.U Program Version 1.0.\n\r");
  s[0]='A' + getdisk();
  s[1]=':';
  s[2]='\\';
  s[3]=0;
  textcolor(15);
  textbackground(0);
  cprintf("Searching files:\n\r");
  gotoxy(20,2);
  printf("DIRECTORY NUMBER:");
  gotoxy(50,2);
  printf("FILE NUMBER:");
  scan_subs(s);
  cprintf("\n\rComparing files:\n\r");
  scan_files();
  textcolor(15);
  textbackground(1);
  cprintf("\n\r%lu files containing ",files);
  cprintf("%lu bytes found by yaniv fais file finder\r\n",bytes);
  cprintf("in %lu directories.",dirs);
  textcolor(15);
  textbackground(0);
  cprintf("\r\n");
  for (;files>0;files--) farfree(ptrs[files]);
  fclose(out);
}



void main(int argc,char *argv[])
{
    out=fopen(argv[1],"w+");
    if (argc>0) Scan();
}