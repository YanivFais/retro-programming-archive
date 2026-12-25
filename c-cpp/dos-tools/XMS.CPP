#include <images.h>
#include <xms.h>
#include <fstream.h>
#include <io.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <dos.h>
#define  BUFFERSIZE              0xFFFC                  /* Size of the framebuffer, must be an even number */
#define  CO80                    0x3
#define  MCGA                    0x13
#define  TRUE                    0
#define  FALSE                   1
#define  MCGACheck               TRUE                   /* Variable for MCGA checking */
int             UseXMS         = TRUE;                /* Variable for XMS usage */
void InitMode(unsigned Mode)
/* uses BIOS interrupts to set a videomode */
{
  asm {
    mov  ax,Mode
    int  10h
  }
}

#pragma warn -rvl
int ModeSupport(unsigned Mode)
/* uses BIOS interrupts to check if a videomode is supported */
{
unsigned char DisplayInfo[64];   /* Array for storing functionality/state information */
 asm {
  push es

  mov  ah,1Bh                                    /* the functionality/state information request at int 10h */
  mov  bx,0                                      /* 0 = return functionality/state information */
  push ds                                        /* push DS on the stack and pop it into ES so ES:DI could be used to - */
  pop  es                                        /* - address DisplayInfo, as demanded of the interrupt function */
  mov  di,offset DisplayInfo
  int  10h

  les  di,[dword ptr es:di]                      /* The first dword in the buffer for state information is the address - */
						 /* - of static funtionality table */
  mov  cx,Mode                                   /* Can only check for the 0h-13h modes */
  cmp  cx,13h
  ja   No_Support                                /* Return 'no support' for modes > 13h */

  mov  ax,1                                      /* Shift the right byte the right - */
						 /* - times and test for the right - */
  cmp  cx,10h                                    /* - bit for knowing if the       - */
  jae  Last_Modes                                /* - videomode is supported       - */
						 /* -                                */
  shl  ax,cl                                     /* -                                */
  test ax,[word ptr es:di+0]                     /* -                                */
  jz   No_Support                                /* -                                */
  jmp  Supported                                 /* -                                */
 }
Last_Modes:                                      /* -                                */
 asm {
  sub  cx,10h                                    /* -                                */
  shl  ax,cl                                     /* -                                */
  test al,[byte ptr es:di+2]                     /* -                                */
  jz   No_Support                                /* -                                */
 }

Supported:
  asm mov  al,1                                      /* AL=1 makes the function return TRUE */
  asm jmp  Exit

No_Support:
  asm mov  al,0                                      /* AL=0 makes the function return TRUE */

Exit:
  asm pop  es
}


#pragma warn +rvl

void LoadCOL(char *FileName)
{
  unsigned char DAC[255][3];
  int I;
  fstream File(FileName,ios::in|ios::binary);
  File.read((unsigned char *)&DAC,768);
  File.close();
  for (I=0;I<=255;I++)
      {
	   outportb(0x3c8,I);
	   outportb(0x3c9,DAC[I][0]);
	   outportb(0x3c9,DAC[I][1]);
	   outportb(0x3c9,DAC[I][2]);
      }
}



void main(void)
{
unsigned char  Key;                   /* Variable used to check if a key has been pressed */
unsigned int   X,
	       Y,
	       Z,
	       C;
  void * Buffer = malloc(BUFFERSIZE);
  XMS field;
  int InputFile = open("field.pic",O_RDONLY|O_BINARY);
  if (InputFile==-1)  /* has an error occured during opening the file? */
      printf("f not found\n"); // file not found
  if (field.XMSMaxAvail()<=(filelength(InputFile)+1023-7) >> 10)  /* is there enough XMS (rounded up to nearest KB) availible? */
     printf("not enough xms"); //xms no mem
  field.Malloc((filelength(InputFile)+1023-7) >> 10);  /* allocate XMS for the whole file */
  unsigned BytesRead;
  long FileCounter=0;
  read(InputFile,Buffer,7);  /* read the header from the file */
  do {
    BytesRead = read(InputFile,Buffer,BUFFERSIZE);  /* read a part from the file */
    if (BytesRead!=0)
    {
	field.MK_P(FP_SEG(Buffer),FP_OFF(Buffer));
      field.put(BytesRead,FileCounter/0xffff,FileCounter%0xffff);
      FileCounter+=BytesRead;  /* update the offset into XMS where to put the next bytes */
      printf("%li,%u,%u,%u\n",FileCounter,BytesRead,FileCounter/0xffff,FileCounter%0xffff);
    }
  } while (BytesRead==BUFFERSIZE);  /* repeat until bytes read <> bytes tried to read => end of file */
  free(Buffer);

  if ((!MCGACheck) || ModeSupport(MCGA))
    InitMode(MCGA);
  else
  {
    printf("ERROR! Video mode 013h - 320x200x256 colors - is not supported.");
    exit(0);
  }
  LoadCOL("picst0.col");
  unsigned Lo,Hi;
  int b;
  long a;
  Y =0;
  X =0;
//  do {
     b=Y;
    do {
      a=b*2005+X;
      Lo=a % ((unsigned long)0xffff+1);
      Hi=a / ((unsigned long)0xffff+1);
      field.get(320,Hi,Lo,0xA000,(b-Y)*320);
      (b++);
    } while (b!=Y+200);
/*  do {
//  int b;
  for (int i=0,b=Y;i<200;i++,b++)
  {
    A = (b*2005)+X;
    Lo = A % ((unsigned long)0xffff+1);
    Hi = A / ((unsigned long)0xffff+1);
    field.get( 320, Hi, Lo, 0xA000, i*320);
  }
//    field.fullput(X,Y,2005); */
    Key=inportb(0x60);
    switch (Key) {
      case 72:(--Z);break;
      case 75:(--Z);break;
      case 77:(++Z);break;
      case 80:(++Z);break;
    }
    switch (Key) {
      case 72:(C=1);break;
      case 75:(C=0);break;
      case 77:(C=0);break;
      case 80:(C=1);break;
    }
    (C==0) ? X+=Z : Y+=Z;
  for (;Key!=0;Key=inportb(0x60));
//  } while (Key!=0);  /* exit the loop if a key has been pressed */
  InitMode(CO80);  /* get back to text mode */
}
