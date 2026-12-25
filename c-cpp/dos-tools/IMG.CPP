#include <grp.h>
#include <conio.h>
//#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <fstream.h>
#include <fcntl.h>
typedef struct {
	  unsigned char x[2008];
	} row;
typedef struct {
	  row y[16];
	} row16;
typedef unsigned char rows16[16][2008];
typedef struct {
	  unsigned char R,G,B;
	} RGB;
typedef struct {
	  RGB x[255];
	} PALETTE;
void main(void)
{
void LoadCOL(char *FileName);
rows16 r1;
  initgrp(19);
//  LoadCOL(col);
    unsigned int x,y,i;
    fstream File("field.pic",ios::in|ios::binary);
    File.read((unsigned char *)&x,7);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=0;y<16;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y][x]);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=16;y<32;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y-16][x]);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=32;y<48;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y-32][x]);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=48;y<64;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y-48][x]);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=64;y<80;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y-64][x]);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=80;y<96;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y-80][x]);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=96;y<112;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y-96][x]);
      File.read((unsigned char *)&r1,sizeof(r1));
      for (y=112;y<128;y++)
	for (x=0;x<320;x++)
	  putpxl(x,y,r1[y-112][x]);
    LoadCOL("field.col");
    getch();
    initgrp(3);
}

void LoadCOL(char *FileName)
{
  PALETTE DAC;
  int I;
  fstream File(FileName,ios::in|ios::binary);
  File.read((unsigned char *)&DAC,768);
  File.close();
  for (I=0;I<=255;I++)
      {
	   outportb(0x3c8,I);
	   outportb(0x3c9,DAC.x[I].R);
	   outportb(0x3c9,DAC.x[I].G);
	   outportb(0x3c9,DAC.x[I].B);
      }
}


