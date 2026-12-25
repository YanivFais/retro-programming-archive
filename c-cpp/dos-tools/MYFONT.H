#ifndef __MYFONT_H
#define __MYFONT_H

#if !defined(___MYMEM)
#include <mymem.h>
#endif

#include <string.h>
#include <fcntl.h>
#include <io.h>
#include <dos.h>

int Load(char *S,void *FontP,unsigned int& FSize);
void Printf(int x,int y,unsigned char *S,unsigned char C1,unsigned char C2,void *FontP);

typedef unsigned char BitsOfByte[8];

unsigned char NumberOfBits(unsigned char N)
{
  unsigned char Number;
  Number=1;
  do {
    N=N / 2;
    if (N!=0) Number=Number+1;
  } while (N!=0);
  return Number;
}

unsigned char GiveBits(unsigned char N,BitsOfByte& bits)
{
  unsigned char i,a;
  BitsOfByte BitsTemp;
  i=NumberOfBits(N);
  for (a=1;a<=8;a++) bits[a]=0;
  for (a=1;a<=i;a++) {
   bits[a]=N%2;
   N/=2;
  }
  BitsTemp[1]=bits[8];
  BitsTemp[2]=bits[7];
  BitsTemp[3]=bits[6];
  BitsTemp[4]=bits[5];
  BitsTemp[5]=bits[4];
  BitsTemp[6]=bits[3];
  BitsTemp[7]=bits[2];
  BitsTemp[8]=bits[1];
  return i;
}

unsigned char Bits2Byte(BitsOfByte Bits)
{
  unsigned char B,i;
  B=Bits[1];
  B=B+(Bits[2]*2);
  B=B+(Bits[3]*4);
  B=B+(Bits[4]*8);
  B=B+(Bits[5]*16);
  B=B+(Bits[6]*32);
  B=B+(Bits[7]*64);
  B=B+(Bits[8]*128);
  return B;
}

void Printf(int x,int y,unsigned char *S,unsigned char C1,unsigned char C2,void *FontP)
{
 unsigned char *FntP;
 int x1,y1,xb;
 unsigned char Max,xa,ya,bitCounter,B,a;
 unsigned int charofs,i,Sindex,fseg,fofs,bitsDone;
 BitsOfByte BitsR,BitsW1,BitsW2;

 fseg=FP_SEG(FontP);
 fofs=FP_OFF(FontP);
 Max=Mem(fseg,fofs);
 xb=0;
 x1=x;
 y1=y;
 for (Sindex=0;Sindex<strlen(S);Sindex++) {
   fseg=FP_SEG(FontP);
   fofs=FP_OFF(FontP);
   xb=xb+x1;
   charofs=513;
   i=0;
   while (i!=(S[Sindex])-1)
   {
     x1=Mem(fseg,fofs+(i*2)+1);
     y1=Mem(fseg,fofs+(i*2)+2);
     charofs=charofs+(((x1+1)*(y1+1))/ (8 / Max));
     if (((((x1+1)*(y1+1))%(8/Max))!=0)&&(x1!=0)&&(y1!=0)) charofs++;
     i++;
   }
   x1=Mem(fseg,fofs+(i*2)+1);
   y1=Mem(fseg,fofs+(i*2)+2);
   if (x1==0)  x1=-1;
   if (y1==0) y1=-1;
   bitCounter=9;
   ya=0;
   xa=0;
   for (a=1;a<=8;a++) BitsW2[a]=0;
   for (a=1;a<=8;a++) BitsW1[a]=0;
     bitsDone=0;
     while (bitsDone<((y1+1)*(x1+1)))
     {
       bitCounter-=8;
       if (bitCounter==0) bitCounter=1;
       B=Mem(fseg,fofs+charofs);
       GiveBits(B,BitsR);
       do {
	 for (a=1;a<=Max;a++)
	 {
	   if (bitCounter<=8) BitsW1[a]=BitsR[bitCounter];
	   else               BitsW2[a]=BitsR[bitCounter-8];
	   bitCounter++;
	 }
	 B=Bits2Byte(BitsW1);
	 if (B==0) Mem(0xA000,(ya+y)*320+xb+xa,C1);
	 else if (B==1) Mem(0xA000,(ya+y)*320+xb+xa,C2);
	      else Mem(0xA000,(ya+y)*320+xb+xa,B);
	 bitsDone++;
	 if (xa==x1)
	 {
	   ya++;
	   xa=0;
	 }
	 else xa++;
	} while ((bitCounter<=8) && (bitsDone<((x1+1)*(y1+1))));
       for (a=1;a<=8;a++) BitsW1[a]=BitsW2[a];
       charofs++;
     }
   }
 }


int Load(char *S,void *FontP,unsigned int& FSize)
{
  int F=open(S,O_RDONLY|O_BINARY);
  if (F==-1) return 1;
  else {
    FSize=filelength(F);
    read(F,FontP,FSize);
    close(F);
  }
  return 0;
}

#endif
