#ifndef __LOAD__H
#define __LOAD__H
#include "defs.h"
#include <io.h>
#include <fcntl.h>
#include <alloc.h>
//this r the pointers to images [8] is for each side like Left & etc.
void * team1images[8][14],* team2images[8][14],* ballsimages[6];
unsigned fSizes[25] = { 0,0,2698,0,2753,0,2669,0,2684,0,2656,0,2297,0,2179,0,2282,0,3401,0,4740,0,3833,0,3400 };

//makes better sence
unsigned char NumberMax[8];
char * filenames[3];

void calc()
{
  unsigned size=0;
  for (int i=0;i<=12;i++) {
    size+=fSizes[i*2];
    fSizes[i*2+1]=size;
  }
}
int loadf(char fname,int direct,int num,unsigned size,unsigned seek)
{
  int file;
  if (fname==Team1File) {
    file=open(filenames[fname],O_BINARY|O_RDONLY);
    if (file==-1) return -1;
    team1images[direct][num]=malloc(size);
    lseek(file,seek,0);
    read(file,team1images[direct][num],size);
  }
  if (fname==Team2File) {
    file=open(filenames[fname],O_BINARY|O_RDONLY);
    if (file==-1) return -1;
    team2images[direct][num]=malloc(size);
    lseek(file,seek,0);
    read(file,team2images[direct][num],size);
  }
  if (fname==OtherFile) {
    file=open(filenames[fname],O_BINARY|O_RDONLY);
    if (file==-1) return -1;
    ballsimages[direct]=malloc(size);
    lseek(file,seek,0);
    read(file,ballsimages[direct],size);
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
    loadf(Team1File,UpLeft,i,Sizes[i],fSizes[UpLeft*2+1]+Size);
    loadf(Team2File,UpLeft,i,Sizes[i],fSizes[UpLeft*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadUp()
{
  unsigned Sizes[7] = {358,357,427,427,427,399,358};
  unsigned Size=0;
  for (int i=0;i<7;i++)
  {
    loadf(Team1File,Up,i,Sizes[i],fSizes[Up*2+1]+Size);
    loadf(Team2File,Up,i,Sizes[i],fSizes[Up*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadUpRight()
{
  unsigned Sizes[7] = {247,343,427,471,385,412,385};
  unsigned Size=0;
  for (int i=0;i<7;i++)
  {
    loadf(Team1File,UpRight,i,Sizes[i],fSizes[UpRight*2+1]+Size);
    loadf(Team2File,UpRight,i,Sizes[i],fSizes[UpRight*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadLeft()
{
  unsigned Sizes[7] = {315,385,439,391,412,345,397};
  unsigned Size=0;
  for (int i=0;i< 7;i++)
  {
    loadf(Team1File,Left,i,Sizes[i],fSizes[Left*2+1]+Size);
    loadf(Team2File,Left,i,Sizes[i],fSizes[Left*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadRight()
{
  unsigned Sizes[7] = {287,385,439,391,412,345,397};
  unsigned Size=0;
  for (int i=0;i< 7;i++)
  {
    loadf(Team1File,Right,i,Sizes[i],fSizes[Right*2+1]+Size);
    loadf(Team2File,Right,i,Sizes[i],fSizes[Right*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadDownLeft()
{
  unsigned Sizes[6] = {331,384,355,472,412,343};
  unsigned Size=0;
  for (int i=0;i< 6;i++)
  {
    loadf(Team1File,DownLeft,i,Sizes[i],fSizes[DownLeft*2+1]+Size);
    loadf(Team2File,DownLeft,i,Sizes[i],fSizes[DownLeft*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadDown()
{
 unsigned Sizes[5] = {423,439,439,439,439};
  unsigned Size=0;
  for (int i=0;i<5;i++)
  {
    loadf(Team1File,Down,i,Sizes[i],fSizes[Down*2+1]+Size);
    loadf(Team2File,Down,i,Sizes[i],fSizes[Down*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadDownRight()
{
  unsigned Sizes[6] = {331,384,355,457,412,343};
  unsigned Size=0;
  for (int i=0;i< 6;i++)
  {
    loadf(Team1File,DownRight,i,Sizes[i],fSizes[DownRight*2+1]+Size);
    loadf(Team2File,DownRight,i,Sizes[i],fSizes[DownRight*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadPass()
{
  unsigned Sizes[8] = {413,371,455,413,442,471,423,413};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    loadf(Team1File,i,Pass,Sizes[i],fSizes[Pass*2+1]+Size);
    loadf(Team2File,i,Pass,Sizes[i],fSizes[Pass*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadKick()
{
  unsigned Sizes[8] = {616,367,616,761,761,616,471,532};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    loadf(Team1File,i,Kick,Sizes[i],fSizes[Kick*2+1]+Size);
    loadf(Team2File,i,Kick,Sizes[i],fSizes[Kick*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadSlide()
{
  unsigned Sizes[8] = {287,322,287,658,658,607,407,607};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    loadf(Team1File,i,Slide,Sizes[i],fSizes[Slide*2+1]+Size);
    loadf(Team2File,i,Slide,Sizes[i],fSizes[Slide*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadLie()
{
  unsigned Sizes[8] = {439,367,439,307,307,567,407,567};
  unsigned Size=0;
  for (int i=0;i< 8;i++)
  {
    loadf(Team1File,i,Lie,Sizes[i],fSizes[Lie*2+1]+Size);
    loadf(Team2File,i,Lie,Sizes[i],fSizes[Lie*2+1]+Size);
    Size+=Sizes[i];
  }
}
void loadBall()
{
  unsigned Sizes[6] = {22,49,49,56,43,43};
  unsigned Size=0;
  for (int i=0;i< 6;i++)
  {
    loadf(OtherFile,i,0,Sizes[i],Size);
    Size+=Sizes[i];
  }
}
class LOAD {
    public:
      LOAD();
      ~LOAD();
};

void LOAD::LOAD(void) {
  filenames[0]=(char *)malloc(20);
  filenames[1]=(char *)malloc(20);
  filenames[2]=(char *)malloc(20);
  filenames[0] = "GRAPHICS\\SRT1.IMC";
  filenames[1] = "GRAPHICS\\SRT2.IMC";
  filenames[2] = "GRAPHICS\\OTHERS.IMC";
  NumberMax[0]=6;
  NumberMax[1]=6;
  NumberMax[2]=6;
  NumberMax[3]=6;
  NumberMax[4]=6;
  NumberMax[5]=5;
  NumberMax[6]=4;
  NumberMax[7]=5;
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
void LOAD::~LOAD()
{
  int a,b;
  for (a=0;a<8;a++)
    for (b=0;b<14;b++) {
      free(team1images[a][b]);
      free(team2images[a][b]);
    }
  for (a=0;a<8;a++)
    free(ballsimages[a]);
  for (a=0;a<3;a++)
    free(filenames[a]);

}

LOAD init;

#endif