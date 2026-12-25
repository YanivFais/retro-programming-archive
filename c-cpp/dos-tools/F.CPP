#include  <Dos.h>
#include  <Dir.h>
#include  <stdlib.h>
#include  <conio.h>
#include  <stdio.h>
#include  <string.h>

unsigned long bytes,files=0,dirs=0;
char *argv1;

void chrupr(char *c)
{
  for (int x=0;c[x];x++)
    if ((c[x]>96)&&(c[x]<123))
      c[x]-=32;
}

void search_subs(char fullpath[MAXPATH])
{
  errno=0;
  ffblk DirInfo,FileInfo;
  char p[MAXPATH],f[MAXPATH];
  strcpy(p,fullpath);
  strcpy(f,fullpath);
  strcat(p,"*.*");
  strcat(f,argv1);
  findfirst(f,&FileInfo,FA_ARCH);
  while (errno==0)
  {
    files++;
    bytes+=FileInfo.ff_fsize;
    printf("%s%s %lu\n",fullpath,FileInfo.ff_name,FileInfo.ff_fsize);
    findnext(&FileInfo);
  }
  errno=0;
  findfirst(p,&DirInfo,FA_DIREC);
   while (errno == 0)
   {
    if ((((DirInfo.ff_attrib)<<3)/128==1)&&((DirInfo.ff_name[0])!= ('.')))
      {
	dirs++;
	strcpy(p,fullpath);
	strcat(p,DirInfo.ff_name);
	strcat(p,"\\");
	search_subs(p);
       }
    errno=0;
    findnext(&DirInfo);
   }
}

void Rescan_Dirs(void)
{
void search_subs(char[MAXPATH]);
  textbackground(0);
  char s[MAXPATH];
  clrscr();
  textcolor(15);
  textbackground(1);
  cprintf("%s\n\r","The Y.F.F.F. Program Version 1.0.");
  s[0]='A' + getdisk();
  s[1]=':';
  s[2]='\\';
  s[3]=0;
  textcolor(15);
  textbackground(0);
  if (_argc==3) {
    char * s1;
    if (_argv[2][0]=='.') { getcurdir(0,s1); strcat(s,s1); strcat(s,"\\"); }
    else { s1=_argv[2]; strcpy(s,s1); }
  }
  search_subs(s);
  textcolor(15);
  textbackground(1);
  cprintf("%lu files containing ",files);
  cprintf("%lu bytes found by yaniv fais file finder\r\n",bytes);
  cprintf("in %lu directories.",dirs);
  textcolor(15);
  textbackground(0);
  cprintf("\r\n");
}



void main(int argc,char *argv[])
{
    argv1=argv[1];
    if (argc>1) Rescan_Dirs();
}