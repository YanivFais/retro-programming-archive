#ifndef __LOADS__H
#define __LOADS__H
#define UpLeft 0
#define Up 1
#define UpRight 2
#define Left  3
#define Right  4
#define DownLeft 5
#define Down 6
#define DownRight 7
//moves defs
#define Pass 8
#define Kick 9
#define Slide 10
#define Lie 11
//keyboard defs
#define ESC   1
#define HOME  71
#define UP    72
#define PGUP  73
#define LEFT  75
#define RIGHT 77
#define END   79
#define DOWN  80
#define PGDN  81
#define RELEASED 128
// load files defs
#define Team1FileDef "graphics\\srt1.imc"
#define Team2FileDef "graphics\\srt2.imc"
#define OtherFileDef "graphics\\others.imc"
#define Team1File 0
#define Team2File 1
#define OtherFile 2
#include <io.h>
#include <fcntl.h>
#include <alloc.h>
//this r the pointers to images [8] is for each side like Left & etc.
void * team1[8][14],* team2[8][14],* ball[3][2];
int numsize[8]= { 6,6,6,6,6,5,4,5 };
char *filenames[]={Team1FileDef,Team2FileDef,OtherFileDef};
unsigned fSizes[25] = { 0,0,2698,0,2753,0,2669,0,2684,0,2656,0,2297,0,2179,0,2282,0,3401,0,4740,0,3833,0,3400 };
void calc()
{
  unsigned size=0;
  for (int i=0;i<=12;i++) {
    size+=fSizes[i*2];
    fSizes[i*2+1]=size;
  }
}
int load(char fname,int direct,int num,unsigned size,unsigned seek)
{
  int file;
  if (fname==Team1File) {
    file=open(filenames[fname],O_BINARY|O_RDONLY);
    if (file==-1) return -1;
    team1[direct][num]=malloc(size);
    lseek(file,seek,0);
    read(file,team1[direct][num],size);
  }
  if (fname==Team2File) {
    file=open(filenames[fname],O_BINARY|O_RDONLY);
    if (file==-1) return -1;
    team2[direct][num]=malloc(size);
    lseek(file,seek,0);
    read(file,team2[direct][num],size);
  }
  if (fname==OtherFile) {
    file=open(filenames[fname],O_BINARY|O_RDONLY);
    if (file==-1) return -1;
    ball[direct][num]=malloc(size);
    lseek(file,seek,0);
    read(file,ball[direct][num],size);
  }
  close(file);
  return 0;
}
void loadUpLeft()
{
  unsigned Sizes[7] = {247,343,427,500,385,412,384};
  Sizes[0] = 247; //i dont know but if i dont put this line Sizes[0]==35592 ?...
  unsigned Size=0;
  for (int i=0;i< 7;i++)
  {
    load(Team1File,UpLeft,i,Sizes[i],fSizes[UpLeft*2+1]+Size);
    load(Team2File,UpLeft,i,Sizes[i],fSizes[UpLeft*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadUp()
{
  unsigned Sizes[7] = {358,357,427,427,427,399,358};
  unsigned Size=0;
  for (int i=0;i<7;i++)
  {
    load(Team1File,Up,i,Sizes[i],fSizes[Up*2+1]+Size);
    load(Team2File,Up,i,Sizes[i],fSizes[Up*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadUpRight()
{
  unsigned Sizes[7] = {247,343,427,471,385,412,385};
  unsigned Size=0;
  for (int i=0;i<7;i++)
  {
    load(Team1File,UpRight,i,Sizes[i],fSizes[UpRight*2+1]+Size);
    load(Team2File,UpRight,i,Sizes[i],fSizes[UpRight*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadLeft()
{
  unsigned Sizes[7] = {315,385,439,391,412,345,397};
  unsigned Size=0;
  for (int i=0;i< 7;i++)
  {
    load(Team1File,Left,i,Sizes[i],fSizes[Left*2+1]+Size);
    load(Team2File,Left,i,Sizes[i],fSizes[Left*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadRight()
{
  unsigned Sizes[7] = {287,385,439,391,412,345,397};
  unsigned Size=0;
  for (int i=0;i< 7;i++)
  {
    load(Team1File,Right,i,Sizes[i],fSizes[Right*2+1]+Size);
    load(Team2File,Right,i,Sizes[i],fSizes[Right*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadDownLeft()
{
  unsigned Sizes[6] = {331,384,355,472,412,343};
  unsigned Size=0;
  for (int i=0;i< 6;i++)
  {
    load(Team1File,DownLeft,i,Sizes[i],fSizes[DownLeft*2+1]+Size);
    load(Team2File,DownLeft,i,Sizes[i],fSizes[DownLeft*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadDown()
{
 unsigned Sizes[5] = {423,439,439,439,439};
  unsigned Size=0;
  for (int i=0;i<5;i++)
  {
    load(Team1File,Down,i,Sizes[i],fSizes[Down*2+1]+Size);
    load(Team2File,Down,i,Sizes[i],fSizes[Down*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadDownRight()
{
  unsigned Sizes[6] = {331,384,355,457,412,343};
  unsigned Size=0;
  for (int i=0;i< 6;i++)
  {
    load(Team1File,DownRight,i,Sizes[i],fSizes[DownRight*2+1]+Size);
    load(Team2File,DownRight,i,Sizes[i],fSizes[DownRight*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadPass()
{
  unsigned Sizes[8] = {413,371,455,413,442,471,423,413};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    load(Team1File,i,Pass,Sizes[i],fSizes[Pass*2+1]+Size);
    load(Team2File,i,Pass,Sizes[i],fSizes[Pass*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadKick()
{
  unsigned Sizes[8] = {616,367,616,761,761,616,471,532};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    load(Team1File,i,Kick,Sizes[i],fSizes[Kick*2+1]+Size);
    load(Team2File,i,Kick,Sizes[i],fSizes[Kick*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadSlide()
{
  unsigned Sizes[8] = {287,322,287,658,658,607,407,607};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    load(Team1File,i,Slide,Sizes[i],fSizes[Slide*2+1]+Size);
    load(Team2File,i,Slide,Sizes[i],fSizes[Slide*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadLie()
{
  unsigned Sizes[8] = {439,367,439,307,307,567,407,567};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    load(Team1File,i,Lie,Sizes[i],fSizes[Lie*2+1]+Size);
    load(Team2File,i,Lie,Sizes[i],fSizes[Lie*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadBall()
{
  unsigned Sizes[5] = {49,49,133,157,280};
  unsigned Size=0;
  load(OtherFile,0,0,Sizes[0],Size);
  Size+=Sizes[0];
  load(OtherFile,0,1,Sizes[1],Size);
  Size+=Sizes[1];
  load(OtherFile,1,0,Sizes[2],Size);
  Size+=Sizes[2];
  load(OtherFile,1,0,Sizes[3],Size);
  Size+=Sizes[3];
  load(OtherFile,2,0,Sizes[4],Size);
}
void loadimc()
{
  calc();
  loadPass ();
  loadKick ();
  loadSlide();
  loadLie  ();
  loadUp();
  loadDown();
  loadUpRight();
  loadUpLeft();
  loadDownRight();
  loadDownLeft();
  loadRight ();
  loadLeft ();
  loadBall();
}
void  stop(void)
{
  asm {
	  MOV   DX,3DAh
      }
Wait:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JZ    Wait
	  }
Retr:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JNZ   Retr
	  }
}

void clear()
{
  asm {
    mov ah,0ch
    mov al,00h
    int 21h
  }
}
#endif