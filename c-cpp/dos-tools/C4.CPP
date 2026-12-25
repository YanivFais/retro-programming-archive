#include  <Dos.h>
#include  <Dir.h>
#include  <stdlib.h>
#include  <stdio.h>
#include  <string.h>

FILE *dirsfile;
char *DIRSFILE;
unsigned int dirs=0;


void chrupr(char *c)
{
  for (int x=0;c[x];x++)
    if ((c[x]>96)&&(c[x]<123))
      c[x]-=32;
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

  if ((argv[1][0]=='/'))
  {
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