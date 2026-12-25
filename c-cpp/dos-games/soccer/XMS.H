#if !defined(__XMS_H)
#define __XMS_H
#include <stdio.h>
#include <dos.h>
#include <stdlib.h>
void *  XMSEntryPoint;        /* Entry point of the XMS routine in memory ,outside the class because she is the same allways*/
unsigned char   XMSError = 0;                      /* Variable indicating the errornumber returned from the last XMS operation*/
class XMS {
	    struct XMSRecord {
	      unsigned int
	      BytesToMoveLo,              /* Low word of bytes to move. NB: Must be even! */
	      BytesToMoveHi,              /* High word of bytes to move */
	      SourceHandle,               /* Handle number of source (SH=0 => conventional memory) */
	      SourceOffsetLo,             /* Low word of source offset, or OFS if SH=0 */
	      SourceOffsetHi,             /* High word of source offset, or SEG if SH=0 */
	      DestinationHandle,          /* Handle number of destination (DH=0 => conventional memory) */
	      DestinationOffsetLo,        /* Low word of destination offset, or OFS if DH=0 */
	      DestinationOffsetHi; /* High word of destination offset, or SEG if DH=0 */
	    } RECORD;
	    unsigned char status;
	    void *  Buffer;                                        /* Pointer to the Framebuffer ,public so that can easily point to memory*/
	    void XMSMove(XMSRecord&);
	    void ExitDueToXMSError(void);
	    unsigned XMSGetMem(unsigned );
	    void XMSFreeMem(unsigned);
	    void GetBlock(void *,unsigned ,unsigned ,unsigned );  /*moves from xms to buffer,only under 0xffff*/
	    void PutBlock(void *,unsigned ,unsigned ,unsigned );       /*moves to xms from dource,only under 0xffff*/
	    void GetBlock(unsigned ,unsigned ,unsigned, unsigned, unsigned );  /*moves from xms to buffer,only under 0xffff*/
	    void PutBlock(unsigned ,unsigned ,unsigned, unsigned, unsigned );       /*moves to xms from dource,only under 0xffff*/
	   protected:
	    unsigned int BufferHandle;                                 /* Handle number returned from the XMS routine */
	   public:
	     XMS() { NoXMS()==0 ? status = 2 : status=0; };
	    ~XMS() { free(); };
	    void MK_P(unsigned seg,unsigned off) { Buffer = (void*)MK_FP(seg,off); };
	    void malloc(unsigned);
	    void free(void);
	    void poke(unsigned , unsigned ,unsigned);
	    void peek(unsigned , unsigned ,unsigned);
	    void poke(unsigned , unsigned ,unsigned, unsigned ,unsigned);
	    void peek(unsigned , unsigned ,unsigned, unsigned ,unsigned);
	    int NoXMS(void);
	    unsigned XMSMaxAvail(void);
	  };
#pragma warn -rvl

unsigned XMS::XMSGetMem(unsigned SizeInKB)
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

void XMS::XMSFreeMem(unsigned Handle)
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

void XMS::XMSMove(XMSRecord &RECORD)
{
 asm {
  push ds
  push es
  push ds
  pop  es
  mov  ah,0Bh                                    /* 'Move extended memory block' function */
  mov  XMSError,0                                /* clear error variable */
  lds  si,RECORD                                 /* DS:SI -> data to pass to the XMS routine */
  call [dword ptr es:XMSEntryPoint]
  or   ax,ax                                     /* check for error */
  jnz  JumpOver
  mov  XMSError,bl                               /* errornumber stored in BL */
 }
JumpOver:
  asm pop  es
  asm pop  ds
}

void  XMS::GetBlock(void *Destination,unsigned Size,unsigned Hi,unsigned Lo)
/* reads a specified numbers of data from a diskfile or XMS into a buffer */
{
    if ((Size % 2)==1)
      Size++;  /* one must allways ask for a EQUAL number of bytes */
    RECORD.BytesToMoveLo       = Size;
    RECORD.BytesToMoveHi       = 0;
    RECORD.SourceHandle        = BufferHandle;
    RECORD.SourceOffsetLo      = Lo;
    RECORD.SourceOffsetHi      = Hi;
    RECORD.DestinationHandle   = 0;
    RECORD.DestinationOffsetLo = FP_OFF(Destination);
    RECORD.DestinationOffsetHi = FP_SEG(Destination);
    XMSMove(RECORD);
    if (XMSError!=0)
      ExitDueToXMSError();
}

void  XMS::PutBlock(void *Source,unsigned Size,unsigned Hi,unsigned Lo)
/* put the source pointer into xms */
{
    if ((Size % 2)==1)
      Size++;  /* one must allways ask for a EQUAL number of bytes */
    RECORD.BytesToMoveLo       = Size;
    RECORD.BytesToMoveHi       = 0;
    RECORD.SourceHandle        = 0;
    RECORD.SourceOffsetLo      = FP_OFF(Source);
    RECORD.SourceOffsetHi      = FP_SEG(Source);;
    RECORD.DestinationHandle   = BufferHandle;
    RECORD.DestinationOffsetLo = Lo;
    RECORD.DestinationOffsetHi = Hi;
    XMSMove(RECORD);
    if (XMSError!=0)
      ExitDueToXMSError();
}
void  XMS::GetBlock(unsigned Size,unsigned SHi,unsigned SLo,unsigned DHi,unsigned DLo)
/* reads a specified numbers of data from a diskfile or XMS into a buffer */
{
    if ((Size % 2)==1)
      Size++;  /* one must allways ask for a EQUAL number of bytes */
    RECORD.BytesToMoveLo       = Size;
    RECORD.BytesToMoveHi       = 0;
    RECORD.SourceHandle        = BufferHandle;
    RECORD.SourceOffsetLo      = SLo;
    RECORD.SourceOffsetHi      = SHi;
    RECORD.DestinationHandle   = 0;
    RECORD.DestinationOffsetLo = DLo;
    RECORD.DestinationOffsetHi = DHi;
    XMSMove(RECORD);
    if (XMSError!=0)
      ExitDueToXMSError();
}

void  XMS::PutBlock(unsigned Size,unsigned DHi,unsigned DLo,unsigned SHi,unsigned SLo)
/* put the source pointer into xms */
{
    if ((Size % 2)==1)
      Size++;  /* one must allways ask for a EQUAL number of bytes */
    RECORD.BytesToMoveLo       = Size;
    RECORD.BytesToMoveHi       = 0;
    RECORD.SourceHandle        = 0;
    RECORD.SourceOffsetLo      = SLo;
    RECORD.SourceOffsetHi      = SHi;
    RECORD.DestinationHandle   = BufferHandle;
    RECORD.DestinationOffsetLo = DLo;
    RECORD.DestinationOffsetHi = DHi;
    XMSMove(RECORD);
    if (XMSError!=0)
      ExitDueToXMSError();
}

void  XMS::ExitDueToXMSError(void)
{
  XMSFreeMem(BufferHandle);
  exit(0);
}

int  XMS::NoXMS(void)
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


unsigned XMS::XMSMaxAvail(void)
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



void XMS::malloc(unsigned SizeInKB)
{
 if (status==0) {
    BufferHandle = XMSGetMem(SizeInKB);
    status = 1;
 }
}

void XMS::free(void)
{
 if (status==1) {
    XMSFreeMem(BufferHandle);
    status = 0;
 }
}

void XMS::poke(unsigned Size,unsigned Hi ,unsigned Lo)
{
 if (status==1) PutBlock(Buffer,Size,Hi,Lo);
}
void XMS::peek(unsigned Size,unsigned Hi ,unsigned Lo)
{
 if (status==1)  GetBlock(Buffer,Size,Hi,Lo);
}
void XMS::poke(unsigned Size,unsigned DHi ,unsigned DLo, unsigned SHi, unsigned SLo)
{
 if (status==1)  PutBlock(Size,DHi,DLo,SHi,SLo);

}
void XMS::peek(unsigned Size,unsigned SHi ,unsigned SLo, unsigned DHi, unsigned DLo)
{
 if (status==1)  GetBlock(Size,SHi,SLo,DHi,DLo);
}

#endif //__XMS_H