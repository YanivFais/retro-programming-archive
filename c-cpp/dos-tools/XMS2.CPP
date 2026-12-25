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
unsigned char   XMSError       = 0;                      /* Variable indicating the errornumber returned from the last XMS operation */
typedef struct EMMStructure {
		 unsigned int
		 BytesToMoveLo,              /* Low word of bytes to move. NB: Must be even! */
		 BytesToMoveHi,              /* High word of bytes to move */
		 SourceHandle,               /* Handle number of source (SH=0 => conventional memory) */
		 SourceOffsetLo,             /* Low word of source offset, or OFS if SH=0 */
		 SourceOffsetHi,             /* High word of source offset, or SEG if SH=0 */
		 DestinationHandle,          /* Handle number of destination (DH=0 => conventional memory) */
		 DestinationOffsetLo,        /* Low word of destination offset, or OFS if DH=0 */
		 DestinationOffsetHi; /* High word of destination offset, or SEG if DH=0 */
	       };

unsigned char  Key;                   /* Variable used to check if a key has been pressed */
EMMStructure   XMSRecord;           /* Variable for passing values to the XMS routine */
int            InputFile;                   /* Variable for the incomming .FLI file */
long           FileCounter,FSize,A,B,C;                                /* Variable telling the point to read from in the file stored in XMS */
void *         Buffer;                                        /* Pointer to the Framebuffer */
void *         XMSEntryPoint;        /* Entry point of the XMS routine in memory */
char *         FileName;             /* String holding the name of the .FLI-file */
unsigned int   BufferHandle,                                  /* Handle number returned from the XMS routine */
	       BytesRead,
	       X,
	       Y,
	       Z,
	       Lo,
	       Hi;                   /* Variable telling the numbers of bytes read from the .FLI file */
void InitMode(unsigned Mode)
/* uses BIOS interrupts to set a videomode */
{
  asm {
    mov  ax,Mode
    int  10h
  }
}

#pragma warn -rvl
#pragma asm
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


int  NoXMS(void)
/* checks out if there is a XMS driver installed, and in case it initialize the
  XMSEntryPoint Variable */
{
 asm {
  push es

  mov  ax,4300h                                  /* AX = 4300h => INSTALLATION CHECK */
  int  2Fh                                       /* use int 2Fh EXTENDED MEMORY SPECIFICATION (XMS) */
  mov  bl,1                                      /* use BL as a flag to indicate success */
  cmp  al,80h                                    /* is a XMS driver installed? */
  jne  JumpOver
  mov  ax,4310h                                  /* AX = 4310h => GET DRIVER ADDRESS */
  int  2Fh
  mov  [word ptr XMSEntryPoint+0],BX             /* initialize low word of XMSEntryPoint */
  mov  [word ptr XMSEntryPoint+2],ES             /* initialize high word of XMSEntryPoint */
  mov  bl,0                                      /* indicate success */
 }
JumpOver:
  asm mov  al,bl                                     /* make the function return TRUE (AH=1) or FALSE (AH=0) */

  asm pop  es
}


unsigned XMSMaxAvail(void)
/* returns size of largest contiguous block of XMS in kilo (1024) bytes */
{
 asm {
  mov  ah,08h                                    /* 'Query free extended memory' function */
  mov  XMSError,0                                /* clear error variable */
  call [dword ptr XMSEntryPoint]
  or   ax,ax                                     /* check for error */
  jnz  JumpOver
  mov  XMSError,bl                               /* errornumber stored in BL */
 }
JumpOver:                                        /* AX=largest contiguous block of XMS */
}


unsigned XMSGetMem(unsigned SizeInKB)
/* allocates specified numbers of kilo (1024) bytes of XMS and return a handle
  to this XMS block */
{
 asm {
  mov  ah,09h                                    /* 'Allocate extended memory block' function */
  mov  dx,SizeInKB                               /* number of KB requested */
  mov  XMSError,0                                /* clear error variable */
  call [dword ptr XMSEntryPoint]
  or   ax,ax                                     /* check for error */
  jnz  JumpOver
  mov  XMSError,bl                               /* errornumber stored in BL */
 }
JumpOver:
  asm mov  ax,dx                                     /* return handle number to XMS block */
}


void XMSFreeMem(unsigned Handle)
{
 asm {
  mov  ah,0Ah                                    /* 'Free extended memory block' function */
  mov  dx,Handle                                 /* XMS's handle number to free */
  mov  XMSError,0                                /* clear error variable */
  call [dword ptr XMSEntryPoint]
  or   ax,ax                                     /* check for error */
  jnz  JumpOver
  mov  XMSError,bl                               /* errornumber stored in BL */
 }
JumpOver:
}


void XMSMove(EMMStructure &EMMParamBlock)
{
 asm {
  push ds
  push es
  push ds
  pop  es
  mov  ah,0Bh                                    /* 'Move extended memory block' function */
  mov  XMSError,0                                /* clear error variable */
  lds  si,EMMParamBlock                          /* DS:SI -> data to pass to the XMS routine */
  call [dword ptr es:XMSEntryPoint]
  or   ax,ax                                     /* check for error */
  jnz  JumpOver
  mov  XMSError,bl                               /* errornumber stored in BL */
 }
JumpOver:
  asm pop  es
  asm pop  ds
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

void  ExitDueToXMSError(void)
{
  InitMode(CO80);
  printf("ERROR! XMS routine has reported error %d",XMSError);
  XMSFreeMem(BufferHandle);
  exit(0);
}


void  GetBlock(void *Buffer,unsigned Size,unsigned hi,unsigned lo)
/* reads a specified numbers of data from a diskfile or XMS into a buffer */
{
  EMMStructure XMSRecord;
  unsigned NumberOfBytes;
/*    NumberOfBytes:=Size;
    if Size MOD 2=1 THEN
      Inc(NumberOfBytes);  /* one must allways ask for a EQUAL number of bytes */
    XMSRecord.BytesToMoveLo       =Size;
    XMSRecord.BytesToMoveHi       =0;
    XMSRecord.SourceHandle        =BufferHandle;
    XMSRecord.SourceOffsetLo      =lo;
    XMSRecord.SourceOffsetHi      =hi;
    XMSRecord.DestinationHandle   =0;
    XMSRecord.DestinationOffsetLo =FP_OFF(Buffer);
    XMSRecord.DestinationOffsetHi =FP_SEG(Buffer);
    XMSMove(XMSRecord);
    if (XMSError!=0)
      ExitDueToXMSError();
}

void FieldPut(void *P)
{
 asm {
    push ds
    lds  si, [P]               /* DS:SI point to where P is pointing */
    mov  ax, 0A000h
    mov  es, ax              /* ES - $A000 */
    mov  ax, 0               /*it's 0*320+0 anyway...*/
    mov  di, ax              /* ES:DI point to the location of the Screen */
    mov  cx, 64000           /* moving 32000 words - moving 320*200 bytes*/
/*    inc  cl*/
    rep movsb                     /* Put row */
    pop  ds
  }
} /* My Improved Version of PutImage - Works with GetPic */

void      MainInit(void)
{
  printf("\n");
  FileName=(char *)malloc(20);
  FileName="field.pic";
  Buffer = malloc(BUFFERSIZE);
  if (Buffer==NULL) exit(1);
  InputFile = open(FileName,O_RDONLY|O_BINARY);
  if (InputFile==0)  /* has an error occured during opening the file? */
  {
    printf("ERROR! Can not open file %s.",FileName);
    exit(0);
  }

  read(InputFile,Buffer,7);  /* read the .FLI main header */

  if (NoXMS()==TRUE)       /* if no XMS driver present then do not use XMS */
    UseXMS=FALSE;

  if (UseXMS==TRUE)
  {
    FSize=filelength(InputFile)-7;
    if (XMSMaxAvail()<=(FSize+1023) >> 10)  /* is there enough XMS (rounded up to nearest KB) availible? */
    {
      printf("ERROR! Not enough XMS for the file\n");
      exit(0);
    }
    else
    {
      printf("xms=%li\n",XMSMaxAvail());
      lseek(InputFile,0,0);  /* skip back to start of .FLI-file to put it all into XMS */
      BufferHandle=XMSGetMem((FSize+1023) >> 10);  /* allocate XMS for the whole .FLI file */
      FileCounter=0;
      FSize=0;
      do {
	BytesRead = read(InputFile,Buffer,BUFFERSIZE);  /* read a part from the .FLI file */
	if (BytesRead % 2==1)  /* since BUFFERSIZE shoud be an even number, the only time this triggers is the last part */
	  (++BytesRead);          /* must be done because the XMS routine demands an even number of bytes to be moved */
	(FSize++);
	if (BytesRead!=0)
	{
	  XMSRecord.BytesToMoveLo       =BytesRead;
	  XMSRecord.BytesToMoveHi       =0;
	  XMSRecord.SourceHandle        =0;
	  XMSRecord.SourceOffsetLo      =FP_OFF(Buffer);
	  XMSRecord.SourceOffsetHi      =FP_SEG(Buffer);
	  XMSRecord.DestinationHandle   =BufferHandle;
	  XMSRecord.DestinationOffsetLo =FileCounter % 65536;
	  XMSRecord.DestinationOffsetHi =FileCounter / 65536;
	  XMSMove(XMSRecord);   /* move bytes to XMS */
	  if (XMSError!=0)    /* have any XMS errors occured? */
	    ExitDueToXMSError();
	  FileCounter+=BytesRead;  /* update the offset into XMS where to put the next bytes */
	}
      } while (BytesRead==BUFFERSIZE);  /* repeat until bytes read <> bytes tried to read => end of file */
    }
  }
  if ((!MCGACheck) || ModeSupport(MCGA))
    InitMode(MCGA);
  else
  {
    printf("ERROR! Video mode 013h - 320x200x256 colors - is not supported.");
    exit(0);
  }
  LoadCOL("picst0.col");
}

void main(void)
{
  MainInit();
  Y =0;
  X =0;
  do {
    B=Y;
    do {
      A=B*2005+X;
      Lo=A % ((unsigned long)0xffff+1);
      Hi=A / ((unsigned long)0xffff+1);
/*      GetBlock(Mem[Seg(Buffer^):Ofs(Buffer^)+((b-y)*320)],320,hi,lo);  /* read the frame into the framebuffer */
      Buffer=MK_FP(0xa000,(B-Y)*320);
      GetBlock(Buffer,320,Hi,Lo);  /* read the frame into the framebuffer */
      (++B);
    } while (B!=Y+200);  /* exit the loop if a key has been pressed */
/*    Repeat
    Until KeyPressed;*/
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
    if (C==0) X+=Z;
    else Y+=Z;
/*    FieldPut(Buffer);*/
  } while (Key!=1);  /* exit the loop if a key has been pressed */

  InitMode(CO80);  /* get back to text mode */
  close(InputFile);            /* be a kind boy and close the file before we end the program */
  free(Buffer);  /* and free the framebuffer */
  XMSFreeMem(BufferHandle);
}
