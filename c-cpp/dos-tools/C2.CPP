#include  <Dos.h>
#include  <Dir.h>
#include  <stdlib.h>
#include  <fstream.h>
#include  <string.h>

fstream dirsfile;
char *DIRSFILE;
unsigned int dirs=0;



void main(int argc,char *argv[])
{
void Rescan_Dirs(void);
void Change_Dirs(char argv[MAXPATH]);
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
    cout << "MUST COME WITH PARAMETERS!!!";
    cout <<"EXAMPLE:""C.EXE /R"" OR ""C.EXE D""";
    cout <<"A Yaniv Fais's Software.";
    strnset(DIRSFILE,0,strlen(DIRSFILE));
    free(DIRSFILE);
    exit(1);
  }

  if (argc==2) Change_Dirs(argv[1]);

  strnset(DIRSFILE,0,strlen(DIRSFILE));
  free(DIRSFILE);

}

void chrupr(char *c)
{
  for (int x=0;c[x];x++)
    if ((c[x]>96)&&(c[x]<123))
      c[x]-=32;
}

void search_subs(char dir[MAXPATH],char fullpath[MAXPATH])
{
  errno=0;
  ffblk DirInfo;
  char p[MAXPATH];
  strcpy(p,dir);
  strcat(p,"\n");
  dirsfile << p;
  strcpy(p,fullpath);
  p[strlen(p)-1]='\n';
  dirsfile << p;
  cout << p;
  strcpy(p,fullpath);
  strcat(p,"*.*");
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
  dirsfile.open(DIRSFILE,ios::out);
  ltoa(10,s,10);
  int x,y;
  for (x=strlen(s),y=0;y<=x;y++){
       (s[9-x+y])=(s[y]);
  }
  for (y=0;y!=9-x;s[y]='0',y++);
  s[10]=0;
  dirsfile << s << "\n";
  cout << "The Y.F.D.C. Program Version 4.0.\n";
  s[0]='A' + getdisk();
  s[1]=':';
  s[2]='\\';
  s[3]=0;
  search_subs(s,s);
  cout << dirs << " directories found by yaniv fais directories changer.\n";
  dirsfile.close();
}

void Change_Dirs(char argv[MAXPATH])
{
void chrupr(char *c);
  int a,b=0,c=0;
  long pos=1;
  char s[MAXPATH],s1[MAXPATH],s2[MAXPATH];
  dirsfile.open(DIRSFILE,ios::in|ios::nocreate);
  if (dirsfile!=NULL)
  {
    dirsfile >> s;
    pos=atol(s);
    dirsfile.seekp(pos);
    strcpy(s,argv);
    chrupr(s);
    for (;(!dirsfile.eof()&&(c==0));b=0)
    {
      dirsfile >> s1;
      dirsfile >> s2;
      if (dirsfile.eof())
	 dirsfile.seekp(10L);
      if (dirsfile.tellp()==pos)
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
	    cout << "DIR CHANGED TO " << s2 << "\n.";
	    cout << "BY Yaniv Fais Directories Changer Version 4.0.";
	    pos = dirsfile.tellp();
	    ltoa(pos,s,10);
	    for (a=strlen(s),b=0;b<=a;b++){
		(s1[9-a+b])=(s[b]);
	    }
	    for (b=0;b!=9-a;s1[b]='0',b++);
	    s1[10]=0;
	    dirsfile.seekp(0L);
	    dirsfile << s1 << "\n";
	    dirsfile.close();
	    free(DIRSFILE);
	    exit(1);
	  }
	}
      }
    }
    if (c==1)
      cout << "NO MATCH FOUND,SORRY...\n";
    dirsfile.close();
  }
  else
    cout << "YOU SHOULD USE THIS FISRT:\"C.EXE /r \"\n";
}

