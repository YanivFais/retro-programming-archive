#include  <Dos.h>
#include  <Dir.h>
#include  <stdlib.h>
#include  <conio.h>
#include  <stdio.h>
#include  <string.h>

FILE *dirsfile;
char *DIRSFILE;
unsigned int dirs=0;
unsigned char y=2,z=1;
unsigned long FSize=0;


void chrupr(char *c)
{
  for (int x=0;c[x];x++)
    if ((c[x]>96)&&(c[x]<123))
      c[x]-=32;
}

unsigned long getsize(char p[MAXPATH])
{
  unsigned long size=0;
  strcat(p,"*.*");
  ffblk DirInfo;
  findfirst(p,&DirInfo,0x3f);
  while (errno==0)
  {
    size+=DirInfo.ff_fsize;
    findnext(&DirInfo);
  }
  return size;
}

void search_subs(char dir[MAXPATH],char fullpath[MAXPATH])
{
  errno=0;
  ffblk DirInfo;
  char p[MAXPATH];
  strcpy(p,dir);
  strcat(p,"\n");
  fprintf(dirsfile ,"%s",p);
  strcpy(p,fullpath);
  fprintf(dirsfile ,"%s\n",p);
  if (y==21) {
    gotoxy(1,2);
    delline();
  }
  if ((z==1)&&(y==21))  {
    y--;
    z=1;
  }
  gotoxy(1,y);
  cprintf("%s ",p);
  FSize+=getsize(p);
  ultoa(getsize(p),p,10);
  gotoxy(70,y);
  cprintf("%s \n",p);
  gotoxy(34,1);
  textbackground(1);
  cprintf(" %d directories found...\n",dirs);
  textbackground(0);
  y++;
  if (y==22) y=21;
  strcpy(p,fullpath);
  strcat(p,"*.*");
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
	search_subs(DirInfo.ff_name,p);
       }
    errno=0;
    findnext(&DirInfo);
   }
}

void Rescan_Dirs(void)
{
void search_subs(char[MAXPATH],char[MAXPATH]);
  char s[MAXPATH];
  long dsize;
  dfree free;

  textbackground(0);
  clrscr();
  ltoa(10,s,10);
  int x,y;
  for (x=strlen(s),y=0;y<=x;y++){
       (s[9-x+y])=(s[y]);
  }
  for (y=0;y!=9-x;s[y]='0',y++);
  s[10]=0;
  fprintf(dirsfile,"%s\n",s);
  textcolor(15);
  textbackground(1);
  cprintf("%s\n\r","The Y.F.D.C. Program Version 5.0");
  s[0]='A' + getdisk();
  s[1]=':';
  s[2]='\\';
  s[3]=0;
  textcolor(15);
  textbackground(0);
  search_subs(s,s);
  gotoxy(1,22);
  textbackground(1);
  cprintf("%d directories found by Yaniv Fais Directories Changer.\r\n",dirs);
  getdfree(getdisk(),&free);
  dsize =  (long) free.df_avail
	 * (long) free.df_bsec
	 * (long) free.df_sclus;
  ltoa(dsize,s,10);
  cprintf("%u Bytes of disk size.\r\n",dsize);
  dsize =  (long) free.df_total
	 * (long) free.df_bsec
	 * (long) free.df_sclus;
  ltoa(dsize,s,10);
  cprintf("%u Bytes of disk is available.\r\n",dsize);
  ltoa(FSize,s,10);
  cprintf("%u Bytes of files found.\r\n",FSize);
  textbackground(0);
  cprintf("\r\n");
  fclose(dirsfile);
}

void Change_Dirs(char argv[MAXPATH])
{
void chrupr(char *c);
  int a,b=0,c=0;
  long pos=1;
  char s[MAXPATH],s1[MAXPATH],s2[MAXPATH];
  dirsfile=fopen(DIRSFILE,"r+");
  if (dirsfile!=NULL)
  {
    fscanf(dirsfile,"%s",&s);
    pos=atol(s);
    fseek(dirsfile,pos,0);
    strcpy(s,argv);
    chrupr(s);
    for (;(!feof(dirsfile)&&(c==0));b=0)
    {
      fscanf(dirsfile,"%s",s1);
      fscanf(dirsfile,"%s",s2);
      if (feof(dirsfile))
	 fseek(dirsfile,10L,0);
      if (ftell(dirsfile)==pos)
	c=1;
      if (s[0]==s1[0])
      {
	for (a=1;((a<strlen(s))&&(b==0));a++)
	{
	  if (s[a]==s1[a]) b=0;
	  else {
	    b=1;
	    a=1;
	  }
	}
	if (b == 0)
	{
	  if (chdir(s2)==0) {
	    textcolor(15);
	    textbackground(1);
	    cprintf("DIR CHANGED TO %s \r\n",s2,".");
	    textcolor(a+1);
	    cprintf("BY Yaniv Fais Directories Changer Version 4.0.");
	    textbackground(0);
	    textcolor(15);
	    cprintf("\n\r");
	    pos = ftell(dirsfile);
	    ltoa(pos,s,10);
	    for (a=strlen(s),b=0;b<=a;b++){
		(s1[9-a+b])=(s[b]);
	    }
	    for (b=0;b!=9-a;s1[b]='0',b++);
	    s1[10]=0;
	    fseek(dirsfile,0L,0);
	    fprintf(dirsfile,"%s\n",s1);
	    fclose(dirsfile);
	    free(DIRSFILE);
	    exit(1);
	  }
	}
      }
    }
    if (c==1)
      printf("NO MATCH FOUND,SORRY...\r\n");
    textcolor(15);
    fclose(dirsfile);
  }
  else printf("YOU SHOULD USE THIS FISRT:\"C.EXE /r \"\n");
}


void main(int argc,char *argv[])
{
  int x;
  DIRSFILE = (char *)malloc(13);
  for (x=strlen(argv[0]);argv[0][x]!='\\';x--);
  for (DIRSFILE[x+1]=0;x>=0;x--) DIRSFILE[x]=(argv[0][x]);
  strcat(DIRSFILE,"DIRSFILE.DAT");
  directvideo=1;
  if ((argv[1][0]=='/')) {
    Rescan_Dirs();
    strnset(DIRSFILE,0,strlen(DIRSFILE));
    free(DIRSFILE);
    exit(1);
  }

  if ((argv==0)||(argv[1]=="/?")||(argv[1]=="?")||(argv[1]=="/H")||(argv[1]=="/h"))
  {
    printf("%s","MUST COME WITH PARAMETERS!!!");
    printf("%s","EXAMPLE:""C.EXE /R"" OR ""C.EXE D""");
    printf("%s","A Yaniv Fais's Software.");
    strnset(DIRSFILE,0,strlen(DIRSFILE));
    free(DIRSFILE);
    exit(1);
  }

  if (argc==2) Change_Dirs(argv[1]);

  strnset(DIRSFILE,0,strlen(DIRSFILE));
  free(DIRSFILE);

}