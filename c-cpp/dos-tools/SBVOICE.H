#if !defined(__SBVOICE_H)
#define __SBVOICE_H

#include <sbvol.h>
#include <alloc.h>
#include <dir.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
#pragma warn -rvl
     unsigned int sgSBDriver, ofSBDriver;
     void * SBDriver;
	      int init_ret;
     unsigned int statusword=0;


int setup_sb(void);
  //setups the sound blaster/
int initsb(void);
  //initilizes the sound system
int loaddriver(void);
/* Loads CT-VOICE.DRV into memory. */

void closedriver(void);
/* Clean up routine.  Not really necessary if your program is over.         */

int loadvoice(char *,unsigned int ,unsigned int ,void *);
/* Load 'f' into memory.  Start is the start of the area within
  'f' to load and size is the amount to load.  If you set size to 0
  then it will load the entire file.                                      */

int sb_getversion(void);
/* Get the version number of the CT-VOICE.DRV
  Returns the Version number                                              */

int sb_init(void);
/* Initialize the SoundBlaster.  Call this right after load driver, unless
  you have to change the BaseIOAddress or Interrupt number and haven't
  changed the CT-VOICE.DRV file itself.
  Returns:  0 - no problem
	    1 - sound card failiure
	    2 - I/O failiure
	    3 - DMA interrupt failiure                                    */

void sb_output(unsigned int ,unsigned int );
/* Output the digitized sound.  You must load the sound first!
  sg and os are the segment and offset of either SoundFile or whatever
  array you use to store the sound.  If you use a .VOC file then call
  with 26 added to the offset.                                            */

void sb_setstatusword(unsigned int ,unsigned int );
/* Sets the location of the status word.  This is the third thing you should
  do, after loading the driver and initializing it.
  The StatusWord will contain $0FFFF if input/output is in output, and
  0 when it's done.  It will also hold the values of the markers in voice
  files if any are encounterred, allowing you to coordinate output with
  your programs.                                                          */

void sb_speaker(unsigned int);
/* Set the speaker on/off.  Off is mode 0, and On is anything else.  This
  is the fourth thing you should do in your initialization.               */

void sb_uninstall(void);
/* Uninstall the driver from memory.   Used by CloseDriver.                */

void sb_setIOaddress(unsigned int);
/* Override the IOaddress found inside the CT-VOICE.DRV file.  Add is the
  new IO address.                                                         */

void sb_setinterruptnumber(unsigned int);
/* Allows you to override the Interrupt number in the driver.  IntNo is your
  new interrupt number (3, 5, 7 or 9).                                    */

void sb_stopoutput(void);
/* Stops the output in progress                                            */

int sb_pauseoutput(void);
/* Pauses the output in progress.
  Returns:  0 - success
	    1 - fail                                                      */

int sb_continueoutput(void);
/* Continues a paused output.
  Returns:  0 - success
	    1 - fail (nothing to continue)                                */

int sb_breakloop(unsigned int );
/* Breaks out of the currect output loop.
  Modes:  0 - continue round, stop when done
	  1 - stop immediately
  Returns:  0 - success
	    1 - not in loop                                               */

void sb_input(unsigned int ,unsigned int ,unsigned int ,unsigned int );
/* Input digitized sound.
  HighLength: The high byte of the length of the input buffer.
  LowLength:  The low byte of the length of the input buffer.
  SegInputBuff: The Segment of the start of the input buffer.
  OfsInputBuff: The Offset of the start of the input buffer.              */

void sb_setuserfunction(unsigned int ,unsigned int);
/* Sets up a user function that the SB calls when it encounters a new data
  block.  It must perform a FAR ret, preserve DS,DI,SI and flag register.
  Clear Carry flag if you want the driver to process the block, or set it
  if your routine will.  It must be clear if the block type is 0, that
  is the terminate block.
  SegAddress is the segment of your user function in memory.
  OfsAddress is the ofset of your user function in memory.                */

void sb_wait(void);

class SB {
	 short int status;
       public:
	SB(void) { (initsb()==0) ? (setup_sb()==0) ? status=0 : status=-1 : status=-1; };
	~SB() { closedriver(); status=-1; };
	int get(void) { return status; };
};

class VOC {
       void * voc;
      public:
       VOC(void) {  };
       VOC(char * fname,unsigned fsize) { Load(fname,fsize); };
       VOC(char * fname) { Load(fname); };
       ~VOC() { free(voc); };
       int Load(char * );
       int Load(char * fname,unsigned fsize) { voc=malloc(fsize); return loadvoice(fname,0,0,voc); };
       int Load(char * fname,unsigned fsize,unsigned start,unsigned size) { voc=malloc(fsize); return loadvoice(fname,start,size,voc); };
       void Play(void) { sb_output(FP_SEG(voc),FP_OFF(voc)+26); };
       void Play(unsigned x) { sb_output(FP_SEG(voc),FP_OFF(voc)+x); };
       void Wait(void) { sb_wait(); };
};

int VOC::Load(char * fname)
{
  int f=open(fname,O_RDONLY | O_BINARY);
  unsigned fsize=filelength(f);
  voc=malloc(fsize);
  return loadvoice(fname,0,0,voc);
}

   char *sb_drv = "CT-VOICE.DRV";
   char *sb_env;

void Abort(char *s)
{
  char ch;
  printf("%s",s);
  exit(1);
}

int loaddriver(void)
{
    int k;
    int r=0;
    char t;
    int f=open("C:\\APPS\\COMPILE\\BORLANDC\\BIN\\TOOLS\\CT-VOICE.DRV", O_RDONLY | O_BINARY);
    if (f==-1) {
	    return 1;
    }
    k=read(f,SBDriver,filelength(f));
    close(f);
    for (k=0;k<8;k++) {
	char *membuf=(char *)MK_FP(sgSBDriver,ofSBDriver+k+3);
	t=*membuf;
	switch (k) {
	  case 0 : if (t!='C') r=-1;break;
	  case 1 : if (t!='T') r=-1;break;
	  case 2 : if (t!='-') r=-1;break;
	  case 3 : if (t!='V') r=-1;break;
	  case 4 : if (t!='O') r=-1;break;
	  case 5 : if (t!='I') r=-1;break;
	  case 6 : if (t!='C') r=-1;break;
	  case 7 : if (t!='E') r=-1;break;
	}
    }
    return r;
}



void closedriver(void)
{
   sb_uninstall();
}

int loadvoice(char *f,unsigned int start,unsigned int size,void *pp)
{
 int fi=open(f,O_RDONLY|O_BINARY);
 long size_file;
 char *pp1;

    pp1=(char *)pp;
    if (fi==-1) {
       return 1;
    }
    lseek(fi,start,SEEK_SET);
    size_file=filelength(fi);
    if ((size==0)&&(size_file>65000)) size=65000;
    if ((size==0)&&(size_file<=65000)) size=size_file;
    if (size>size_file) size=size_file;

    read(fi,(char *)pp1,size);
    close(fi);
    return 0;
}

void sb_wait(void)
{
  while (statusword!=0) ;
}
int sb_getversion(void)
{
asm {
   push  bp
   mov   bx,0
   call  SBDriver
   pop   bp
   }
}

void sb_setIOaddress(unsigned int A)
{
asm {
   push  bp
   mov   bx,1
   mov   ax,A
   call  SBDriver
   pop   bp
  }
}

void sb_setinterruptnumber(unsigned int intno)
{
asm {
   push  bp
   mov   bx,2
   mov   ax,intno
   call  SBDriver
   pop   bp
  }
}

void sb_stopoutput(void)
{
asm {
   push  bp
   mov   bx,8
   call  SBDriver
   pop   bp
  }
}

int sb_init(void)
{
 asm push  bp
 asm mov   bx, 3
 asm call  SBDriver
 asm pop   bp
}

int sb_pauseoutput(void)
{
asm {
   push  bp
   mov   bx,10
   call  SBDriver
   pop   bp
   }
}

int sb_continueoutput(void)
{
asm {
   push  bp
   mov   bx,11
   call  SBDriver
   pop   bp
   }
}

int sb_breakloop(unsigned int mode)
{
asm {
   push  bp
   mov   bx,12
   mov   ax,mode
   call  SBDriver
   pop   bp
   }
}

void sb_output(unsigned int sg,unsigned int os)
{
asm {
    push bp
    push di
    mov  bx,6
    mov  di,os             /* offset of voice  */
    mov  es,sg             /* segment of voice */
    call SBDriver
    pop  di
    pop  bp
   }
}

void sb_input(unsigned int highlength,unsigned int lowlength,unsigned int seginputbuff,unsigned int ofsinputbuff)
{
asm {
    push bp
    push di
    mov  bx,7
    mov  dx,highlength
    mov  cx,lowlength
    mov  es,seginputbuff
    mov  di,ofsinputbuff
    call SBDriver
    pop  di
    pop  bp
   }
}

void sb_setstatusword(unsigned int sg,unsigned int os)
{
asm {
    push bp
    push di
    mov  bx,5
    mov  di,os
    mov  es,sg
    call SBDriver
    pop  di
    pop  bp
   }
}

void sb_speaker(unsigned int mode)
{
asm {
   push  bp
   mov   bx,4
   mov   ax,mode
   call  SBDriver
   pop   bp
  }
}

void sb_uninstall(void)
{
asm {
   push  bp
   mov   bx,9
   call  SBDriver
   pop   bp
  }
}

void sb_setuserfunction(unsigned int segaddress,unsigned int ofsaddress)
{
asm {
   push  bp
   mov   dx,segaddress
   mov   ax,ofsaddress
   mov   bx,13
   call  SBDriver
   pop   bp
  }
}

/*-------------------------------------------------------------------------*/
/* SETUP_SB Returns integer with value that means ...
   0 ==> SoundBlaster Found Initalized And O.K (driver loaded)
  -1 ==> No SoundBlaster Found
  -2 ==> SoundBlaster Driver Error!
   1 ==> sound card failiure
   2 ==> I/O failiure
   3 ==> DMA interrupt failiure
*/
int setup_sb(void)
{
   unsigned int sb_addr,port_sb;
   char * sb_i;

     port_sb=sb_port();
     if (port_sb==0)
	     return -1;

     if (loaddriver()!=0)
	   return -2;

    init_ret=sb_init();
       if (init_ret!=0)
	  {
	     printf("SoundBlaster Initialization Error!\n");
	     if (init_ret==1) printf("sound card failiure\n");
	     if (init_ret==2) printf("I/O failiure\n");
	     if (init_ret==3) printf("DMA interrupt failiure\n");
	     return init_ret;
	  }

     sb_setstatusword(FP_SEG(&statusword),FP_OFF(&statusword));
     sb_speaker(1);

     sb_setIOaddress(port_sb);
     sb_env=getenv("BLASTER");
     sb_i=(strstr(sb_env,"I")+1);
     sb_addr=atoi(sb_i);
     sb_setinterruptnumber(sb_addr);
     sb_setstatusword(FP_SEG(&statusword),FP_OFF(&statusword));/* Check for end of VOC*/
     sb_ful_vol();
     return init_ret;
}
/*-------------------------------------------------------------------------*/
int initsb(void)
{

/*this set up for SB runs automaticly at begining of program ...*/
  if (sb_port()==1) return 1;   /*no sb*/

   allocmem(450,&sgSBDriver);
   SBDriver = MK_FP(sgSBDriver,0);
  if (SBDriver==NULL)
      Abort("Memory Allocation Error");
  ofSBDriver=FP_OFF(SBDriver);
  sgSBDriver=FP_SEG(SBDriver);

  return 0;
}
#endif  /* __SBVOICE_H */
