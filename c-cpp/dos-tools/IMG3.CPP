#include <grp.h>
#include <conio.h>
#include <alloc.h>
#include <stdlib.h>
#include <io.h>
#include <iostream.h>
#include <fstream.h>
#include <fcntl.h>
typedef struct {
	  unsigned char x[2005];
	} row;
typedef struct {
	  row far * col[528];
	} rows;

typedef struct {
	  unsigned char R,G,B;
	} RGB;
typedef struct {
	  RGB x[255];
	} PALETTE;
void main(void)
{
void LoadCOL(char *FileName);
void huge * p,huge * g;
rows pict;
 for (int y=0;y<528;y++) {
   pict.col[y] = (row far *) farmalloc(sizeof(row));
   if (pict.col[y]  == NULL )
     cout << "error - cannot malloc..." << farcoreleft() << "\n";
 }

 p=farmalloc(523000);
 g=farmalloc(8000);
 cout  << "\n" << farcoreleft() << "\n";
  initgrp(0x27);
  LoadCOL("picst0.col");
    unsigned int x,i;
    fstream File("field.pic",ios::in|ios::binary);
    File.read((unsigned char *)&x,7);
      for (y=0;y<528;y++) {
	File.read((unsigned char *)&p,2005);
	for (x=0;x<1024;x++)
	  putpxl(x,y,peekb(FP_SEG(&p),FP_OFF(&p)+x));
      }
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


