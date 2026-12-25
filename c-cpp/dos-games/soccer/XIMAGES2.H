#ifndef __ximages2_H
#define __ximages2_H

#include "xms.h"
#include <fcntl.h>
#include <stdlib.h>
#include <alloc.h>
#include <io.h>
#include <dos.h>
#include "segoff.h"
#include <stdio.h>
#ifndef BUFFERSIZE
#define BUFFERSIZE 0xFFF8
#endif

#ifndef images__H
#ifndef images2__H
#ifndef ximages__H

#ifndef __Mcga_H
extern unsigned int ScreenWide=320;
#endif
extern unsigned int ScreenHeight=200;
extern unsigned int ScreenColors=256;
void setscreenwidth(void);
void backputpic (unsigned int ,unsigned int ,void*);
void overputpic (unsigned int ,unsigned int ,unsigned char ,void*);
void darkextputpic (unsigned int ,unsigned int,void*,void *);
void baseextputpic (unsigned int ,unsigned int,void*,void *);
void darkputpic (unsigned int ,unsigned int,void *);
void putpic (unsigned int ,unsigned int,void * );
void getpic (unsigned int ,unsigned int,unsigned int ,unsigned int , unsigned char ,void *);
unsigned imagesize (unsigned int ,unsigned int ,unsigned int ,unsigned int );
void partputpic(unsigned,unsigned,unsigned ,unsigned ,unsigned ,unsigned ,void * );
int load(char *,void * );
int loadcol(char *);
#define NOFILE -1
#define NON     0
#define PIC     1
#define GetPIC     10
class PICTURE {
       protected:
	void far * P;
	int status;
       public:
	~PICTURE() { free(); };
	PICTURE() { status=NON; };
	void operator = (void far * p);
	void operator () (unsigned seg,unsigned off) { P = (void far*)MK_FP(seg,off); status=PIC;};
	void free(void) { farfree(P); };
	void malloc(int x1,int y1,int x2,int y2) { P = farmalloc(imagesize(x1,y1,x2,y2)); };
	void partput(unsigned ,unsigned ,unsigned ,unsigned ,unsigned ,unsigned);
	void backput (unsigned int ,unsigned int);
	void overput (unsigned int ,unsigned int ,unsigned char );
	void darkextput (unsigned int ,unsigned int,void*);
	void baseput (unsigned int ,unsigned int,void*);
	void darkbasput (unsigned int ,unsigned int,void*);
	void extput (unsigned int ,unsigned int,void*);
	void darkput (unsigned int ,unsigned int);
	void put (unsigned int ,unsigned int);
	void get (unsigned int ,unsigned int,unsigned int ,unsigned int , unsigned char,int what=PIC);
	unsigned long imagesize (unsigned X1,unsigned Y1 ,unsigned X2,unsigned Y2) {return  (Y2 - Y1 + 1) * (X2 - X1 + 1) + 7; };
	int error(void) { return status; };
	unsigned x(void) { return peek(FP_SEG(P),FP_OFF(P)); };
	unsigned y(void) { return peek(FP_SEG(P),FP_OFF(P)+2); };
 };

void PICTURE::partput(unsigned x,unsigned y,unsigned Fx,unsigned Fy,unsigned Tx,unsigned Ty) { if (status==1) partputpic(x,y,Fx,Fy,Tx,Ty,P); }
void PICTURE::backput (unsigned int x,unsigned int y) { if(status==PIC) backputpic(x,y,P); }
void PICTURE::overput (unsigned int x,unsigned int y,unsigned char c) { if(status==PIC) overputpic(x,y,c,P); }
void PICTURE::darkput (unsigned int x,unsigned int y) { if(status==PIC) darkputpic(x,y,P); }
void PICTURE::put (unsigned int x,unsigned int y) { if (status==PIC) putpic(x,y,P);  }
void PICTURE::get (unsigned int x1,unsigned int y1,unsigned int x2,unsigned int y2, unsigned char c,int what) { if (status==NON) malloc(x1,y1,x2,y2); if (what==PIC) { getpic(x1,y1,x2,y2,c,P); status=PIC; }  }
void PICTURE::darkextput (unsigned int x,unsigned int y,void* e) { if(status==PIC) darkextputpic(x,y,e,P); }
void PICTURE::baseput (unsigned int x,unsigned int y,void* e)    { if(status==PIC) baseextputpic(x,y,P,e); }
void PICTURE::darkbasput(unsigned int x,unsigned int y,void* e) { if(status==PIC) darkextputpic(x,y,P,e); }
void PICTURE::extput (unsigned int x,unsigned int y,void* e)     { if(status==PIC) baseextputpic(x,y,e,P); }

void PICTURE::operator = (void far * p)
{
  free();
  unsigned x = peek(FP_SEG(p),FP_OFF(p)), y =peek(FP_SEG(p),FP_OFF(p)+2);
  unsigned long size = (x+1)*(y+1)+7;
  P = farmalloc(size);
  char far * Pc=(char far *)MK_FP(FP_SEG(P),FP_OFF(P)),far * pc=(char far *)MK_FP(FP_SEG(p),FP_OFF(p));
  for (;size>0;segoff(Pc),segoff(pc))
    for (unsigned l=0;(l<64500)&&(size>0);l++,size--)
      *(Pc++) = *(pc++);
  status = PIC;
}

class FPICTURE:public PICTURE {
       public:
	FPICTURE(char * fname,int what=PIC) { load(fname,what); };
	FPICTURE(void) { };
	int  load(char *,int what=PIC);
	void operator = (void far * );
	int error(void) { return status; };
 };

void FPICTURE::operator = (void far * p)
{
  free();
  unsigned x = peek(FP_SEG(p),FP_OFF(p)), y =peek(FP_SEG(p),FP_OFF(p)+2);
  unsigned long size = (x+1)*(y+1)+7;
  P = farmalloc(size);
  char * Pc=(char *)MK_FP(FP_SEG(P),FP_OFF(P)),* pc=(char *)MK_FP(FP_SEG(p),FP_OFF(p));
  for (;size>0;segoff(Pc),segoff(pc))
    for (unsigned l=0;(l<64500)&&(size>0);l++,size--)
      *(Pc++) = *(pc++);
}

int FPICTURE::load(char * fname,int what)
{
  free();
  int file=open(fname,O_BINARY|O_RDONLY);
  if (file==NOFILE) {
    status = NOFILE;
    return NOFILE;
  }
  P = farmalloc(filelength(file));
  read(file,P,filelength(file));
  close(file);
  P=MK_FP(FP_SEG(P),FP_OFF(P));
  status = what;
  return 0;
}
#endif
#endif
#endif

#ifndef ximages__H
#define NOXMS -1
#define NOERROR 0
#define XMSNOMEM 2
class XPICTURE : protected XMS {
       protected:
	unsigned maxx,maxy;
	int status;
       public:
	XPICTURE(void) { (NoXMS()==0) ? status = NOXMS : status = 0; };
	void put(unsigned,unsigned);
	void get(unsigned,unsigned,unsigned,unsigned);
	void fullput(unsigned,unsigned);
	void partput(unsigned,unsigned,unsigned ,unsigned ,unsigned,unsigned);
	void operator = (void *);
	int error(void) { return status; };
};

void XPICTURE::fullput(unsigned int X,unsigned int Y)
{
    long A;
    unsigned Lo,Hi;
    for (register unsigned int i=0;i<200;i++) {
      A=(long)(Y+i)*maxx+X;
      Lo=A % ((unsigned long)0xffff+1);
      Hi=A / ((unsigned long)0xffff+1);
      XMS::peek(320,Hi,Lo,0xA000,i*320);  /* read the frame into the framebuffer */
    }
}
void XPICTURE::put(unsigned int X,unsigned int Y)
{
  if (status==NOXMS) return;
    long A;
    unsigned Lo,Hi,num;
    if (ScreenWide>maxx) num=maxx;
    else                 num=ScreenWide;
    void * yp = ::malloc(maxy+5);
    ::getpic(X+maxx,Y,X+maxx,Y+maxy,0,yp);
    for (register unsigned int i=0;i<=maxy;i++) {
      A = i*maxx;
      Lo=A % ((unsigned long)0xffff+1);
      Hi=A / ((unsigned long)0xffff+1);
      XMS::peek(num,Hi,Lo,0xA000,(i+Y)*ScreenWide+X);  /* read the frame into the framebuffer */
    }
    ::putpic(X+maxx,Y,yp);  //this is because only i%2==0 can be moved to xms
}

void XPICTURE::partput(unsigned x,unsigned y,unsigned Fx,unsigned Fy,unsigned Tx,unsigned Ty)
{
  if (status==NOXMS) return;
  unsigned Lo,Hi;
  long A;
  for (register unsigned int i=Fy;i<Ty;i++)
  {
    A=(long)i*maxx+Fx;
    Lo=A % ((unsigned long)0xffff+1);
    Hi=A / ((unsigned long)0xffff+1);
    XMS::peek(Tx-Fx,Hi,Lo,0xA000,((y+(i-Fy))*320)+x);
  }
}

void XPICTURE::get(unsigned x1,unsigned y1,unsigned x2,unsigned y2)
{
  if (status!=NOERROR) return;
  maxx = x2-x1;
  maxy = y2-y1;
  unsigned long pos=0,s = imagesize(x1,y1,x2,y2);
  unsigned DHi=0xA000,DLo=y1*ScreenWide+x1;
  if (XMSMaxAvail()<=((imagesize(x1,y1,x2,y2))+1023-4) >> 10) {/* is there enough XMS (rounded up to nearest KB) availible? */
      status=2; //xms no mem
      return;
  }
  malloc(((imagesize(x1,y1,x2,y2))+1023-4) >> 10);  /* allocate XMS for the whole file */
  s = x2-x1;
  for (int i=y1;i<=y2;i++) {
     DHi=0xA000;
     DLo=i*ScreenWide+x1;
     segoff(DHi,DLo);
     XMS::poke(s+1,pos/65535,pos%65535,DHi,DLo);
     pos+=maxx;
  }
  status = 1;
}

void XPICTURE::operator = (void far * p)
{
  if (status==NOXMS) return;
  free();
  unsigned x = ::peek(FP_SEG(p),FP_OFF(p)), y = ::peek(FP_SEG(p),FP_OFF(p)+2);
  maxx = x+1;
  maxy = y;
  unsigned long size = (x+1)*(y+1)+7;
 if (XMSMaxAvail()<=(size+1023) >> 10) {/* is there enough XMS (rounded up to nearest KB) availible? */
     status=2; //xms no mem
     return;
 }
  malloc((size+1023) >> 10);
  poke(size-7,0,0,FP_SEG(p),FP_OFF(p)+7);
}

class XFPICTURE:private XMS {
       protected:
	XFPICTURE() {};
	unsigned maxx,maxy;
	int status;
       public:
	XFPICTURE(char * fname) { (NoXMS()==0) ? status = NOXMS : status = 0; status=load(fname); };
	int load(char * fname);
	int error(void) { return status; };
	void put(unsigned,unsigned);
	void fullput(unsigned,unsigned);
	void partput(unsigned,unsigned,unsigned ,unsigned ,unsigned,unsigned);
};

void XFPICTURE::fullput(unsigned int X,unsigned int Y)
{
    long A;
    unsigned Lo,Hi;
    for (register unsigned int i=0;i<200;i++) {
      A=(long)(Y+i)*maxx+X;
      Lo=A % 0xFFFF;
      Hi=A / 0xFFFF;
      peek(320,Hi,Lo,0xA000,i*320);  /* read the frame into the framebuffer */
    }
}
void XFPICTURE::put(unsigned int X,unsigned int Y)
{
  if (status==NOXMS) return;
    unsigned Lo,Hi,num;
    if (ScreenWide>maxx) num=maxx;
    else                 num=ScreenWide;
    void * yp = ::malloc(maxy+7);
    getpic(X+maxx,Y,X+maxx,Y+maxy,0,yp);
    long A;
    for (register unsigned int i=0;i<=maxy;i++) {
      A = i*maxx;
      Lo=A % 0xFFFF;
      Hi=A / 0xFFFF;
      XMS::peek(num,Hi,Lo,0xA000,(i+Y)*ScreenWide+X);  /* read the frame into the framebuffer */
    }
    putpic(X+maxx,Y,yp);  //this is because only i%2==0 can be moved to xms
}

void XFPICTURE::partput(unsigned x,unsigned y,unsigned Fx,unsigned Fy,unsigned Tx,unsigned Ty)
{
  if (status==NOXMS) return;
  unsigned Lo,Hi;
  long A;
  for (register unsigned int i=Fy;i<Ty;i++)
  {
    A=(long)i*maxx+Fx;
    Lo=A % 0xFFFF;
    Hi=A / 0xFFFF;
    XMS::peek(Tx-Fx,Hi,Lo,0xA000,((y+(i-Fy))*320)+x);
  }
}

int XFPICTURE::load(char * fname)
{
  if (status==NOXMS) return NOXMS;
  int InputFile = open(fname,O_RDONLY|O_BINARY);
  if (InputFile==NOFILE) { /* has an error occured during opening the file? */
      status=NOFILE;
      return NOFILE; // file not found
  }
  if (XMSMaxAvail()<=(filelength(InputFile)+1023-7) >> 10)  /* is there enough XMS (rounded up to nearest KB) availible? */{
     status = XMSNOMEM;
     return XMSNOMEM; //xms no mem
  }
  malloc((filelength(InputFile)+1023-7) >> 10);  /* allocate XMS for the whole file */
  unsigned BytesRead;
  unsigned long FileCounter=0;
  void * Buffer = ::malloc(BUFFERSIZE);
  read(InputFile,Buffer,7);  /* read the header from the file */
  maxx = ::peek(FP_SEG(Buffer),FP_OFF(Buffer));
  maxy = ::peek(FP_SEG(Buffer),FP_OFF(Buffer)+2);
  do {
    BytesRead = read(InputFile,Buffer,BUFFERSIZE);  /* read a part from the file */
    if (BytesRead!=0)
    {
      poke(BytesRead,FileCounter/0xffff,FileCounter%0xffff,FP_SEG(Buffer),FP_OFF(Buffer));
      FileCounter+=BytesRead;  /* update the offset into XMS where to put the next bytes */
    }
  } while (BytesRead==BUFFERSIZE);  /* repeat until bytes read <> bytes tried to read => end of file */
  ::free(Buffer);
  return 0;
}

#endif
#ifndef ximages__H
#ifndef images2__H
#ifndef images__H

unsigned int imagesize (unsigned int X1,unsigned int Y1,unsigned int X2,unsigned int Y2)
{
  return  (Y2 - Y1 + 1) * (X2 - X1 + 1) + 7;
}

void getpic(unsigned int X1,unsigned int Y1,unsigned int X2,unsigned int Y2, unsigned char BackColor,void  *P)
{
 unsigned char Size;
    asm {
      push ds
      les  di, [P]                  /* Now ES:DI point to the location of P */
//      les  di, es:[di]              /* And now, they point to where P point */
      mov  ax, Word Ptr X2
      sub  ax, Word Ptr X1
      mov  es:[di], ax              // First comes the Length - X            */
      mov  ax, Word Ptr Y2
      sub  ax, Word Ptr Y1
      mov  es:[di+2], ax            // Then comes the Width - Y              */
      mov  ax, Word Ptr Size
      mov  es:[di+4], ax            // The third Word is the Size            */
      mov  ax, Word Ptr BackColor
      mov  es:[di+6], ax            // The last Byte is the BackGround Color */
				    // ES:DI point to P^ and initialized in  */
      mov  ax, 0A000h               //   procedure GetMem.                   */
      mov  ds, ax
      mov  cx, 320
      mov  ax, Word Ptr Y1
      mul  cx
      add  ax, Word Ptr X1          // DS:SI point to the location on the */
      mov  si, ax                   //   screen */
      mov  dx, es:[di]              // DX has the length of Image - X */
      mov  ah, es:[di+2]            // AH keeps the width of the Image */
      mov  al, 0FFh                 // AL has the number of rows printed */
      add  di, 7
      inc dx
     }
goto1:asm {
      mov  cx, dx
      rep movsb                     // Put row */
      add  si, 320
      sub  si, dx
      inc  al
      cmp  al, ah
      jnz  goto1
      pop  ds
   }
}
void putpic(unsigned int X,unsigned int Y ,void  *P )
{
asm {
    push ds
    lds  si, [P]               /* DS:SI point to where P is pointing */
    mov  ax, 0A000h
    mov  es, ax              /* ES - $A000 */
    mov  ax, Word Ptr Y
    mov  cx, 320
    mul  cx
    add  ax, Word Ptr X
    mov  di, ax              /* ES:DI point to the location of the Screen */
    mov  dx, ds:[si]
    inc  dx
    mov  cx, ds:[si+2]
    add  si, 7
    inc  cl
    mov  bx, 320
    sub  bx, dx
  }
g1:asm {
    push cx
    mov  cx, dx
    rep movsb                     /* Put row */
    add  di, bx
    pop cx
    loop g1
    pop  ds
   }
}
void darkputpic(unsigned int X,unsigned int Y ,void  *P)
{
asm {
    push ds
    lds  si, [P]
    mov  ax, 0A000h
    mov  es, ax
    mov  ax, Word Ptr Y
    mov  cx, 320
    mul  cx
    add  ax, Word Ptr X
    mov  di, ax
    mov  dx, ds:[si]
    inc  dx
    mov  cx, ds:[si+2]
    add  si, 7
    inc  cl
    mov  bx, 320
    sub  bx, dx
    xor  ah, ah
  }
z1:asm {
    push cx
    mov  cx, dx
   }
z2:asm {
    dec  ah
    jz   z3
    movsb
    inc  ah
    inc  ah
    jmp  z4
   }
z3:asm {
    mov  byte ptr es:[di], 0
    inc  si
    inc  di
   }
z4:asm {
    loop z2
    dec  ah
    jz   z5
    inc  ah
    inc  ah
   }
z5:asm {
    add  di, bx
    pop  cx
    loop z1
    pop  ds
   }
}

void baseextputpic(unsigned int X,unsigned int Y ,void *Base,void  *Ext)
{
  unsigned int len, Wid;
asm {
    push ds
    lds  si, [Base]
    mov  ax, 0A000h
    mov  es, ax
    mov  ax, Word Ptr Y
    mov  cx, 320
    mul  cx
    add  ax, Word Ptr X
    mov  di, ax
    mov  dx, ds:[si]
    inc  dx
    mov  cx, ds:[si+2]
    add  si, 7
    inc  cl
    mov  bx, 320
    sub  bx, dx
    mov  Wid, bx
    mov  len, dx
    mov  bx, 7
  }
z1:asm {
    push cx
    mov  cx, len
   }
z2:asm {
    movsb
    lds  si, [Ext]
    add si, bx
    mov dl, ds:[si]
    cmp dl, 0
    jz z3
    dec di
    movsb
   }
z3:asm {
    lds  si, [Base]
    inc bx
    add  si, bx
    loop z2
    add  di, Wid
    pop cx
    loop z1
    pop  ds
   }
}

void darkextputpic(unsigned int X,unsigned int Y ,void *Base,void  *Ext)
{
  unsigned int len, Wid;
  unsigned char A;
 asm {
    push ds
    lds  si, [Base]
    mov  ax, 0A000h
    mov  es, ax
    mov  ax, Word Ptr Y
    mov  cx, 320
    mul  cx
    add  ax, Word Ptr X
    mov  di, ax
    mov  dx, ds:[si]
    inc  dx
    mov  cx, ds:[si+2]
    add  si, 7
    inc  cl
    mov  bx, 320
    sub  bx, dx
    mov  Wid, bx
    mov  len, dx
    mov  bx, 7
    xor  dh, dh
   }
z1:asm {
    push cx
    mov  cx, len
   }
z2:asm {
    dec  dh
    jz   z5
    inc  dh
    inc  dh
    movsb
    lds  si, [Ext]
    add si, bx
    mov dl, ds:[si]
    cmp dl, 0
    jz z3
    dec di
    movsb
   }
z3:asm {
    lds  si, [Base]
    inc bx
    add  si, bx
    jmp z4
   }
z5:asm {
    mov  byte ptr es:[di], 0
    inc  bx
    inc  si
    inc  di
   }
z4:asm {
    loop z2
    dec  dh
    jz   z6
    inc  dh
    inc  dh
   }
z6:asm {
    add  di, Wid
    pop cx
    loop z1
    pop  ds
   }
}
void fullcheckoverputpic(int X,int Y ,unsigned char BackColor ,void  *P)
{
 int XP=0,Psi=0,Yt=Y,Number,Xt=X,X1=0;
asm {
    push ds
    lds  si, [P]
    mov  ch, ds:[si+2] //height
    mov  dx, ds:[si] //width
    mov  bx, dx
    inc  bx
    mov  Word Ptr Number, bx //Number  - number of bytes 2 store
    mov  bx, 320 //screen width
    mov  ax, 0A000h
    mov  es, ax
    cmp  Word Ptr Y, 0
    jl   YL0
    jmp  N1
   }
YL0: asm {  //y<0
    add  ch, Byte Ptr Y
    mov  ax, 0
    sub  ax, Word Ptr Y
    mul  dx
    mov  dx, ds:[si]
    mov  Word Ptr Psi, ax
    mov  Word Ptr Yt, 0
   }
N1: asm {
    mov  ax, Word Ptr Y
    add  al, ch
    cmp  ax,200
    jg   YG200
    jmp  N2
   }
YG200: asm {  //y+yw>200
    mov  ah, 200
    sub  ah, Byte Ptr Y
    sub  ah, ch
    add  ch, ah
   }
N2: asm {
    cmp  Word Ptr X, 0
    jl   XL0
    jmp  N3
   }
XL0: asm { //x<0
    mov  ax, 0
    sub  ax, Word Ptr X
    mov  Word Ptr XP, ax
    sub  Word Ptr Number,ax
    mov  ax,0
    mov  Word Ptr Xt, ax
   }
N3: asm {
    mov  ax, Word Ptr X
    add  ax, dx
    cmp  ax, bx
    jg   XG320
    jmp  N4
   }
XG320: asm {  //x+xw>320
    mov  ax, dx
    add  ax, Word Ptr X
    sub  ax, bx
    mov  Word Ptr X1, ax
    sub  ax, dx
    mov  dx, 0
    sub  dx, ax
    mov  Word Ptr Number, dx
   }
N4: asm {
    mov  ax, Word Ptr Yt
    mul  bx
    add  ax, Word Ptr Xt
    mov  di, ax
    mov  ah, ch
    inc  ah
    add  si, Word Ptr Psi
    mov  dx, Word Ptr Number
    sub  bx, dx
    add  si, 7
    mov  al, Byte Ptr BackColor
 }
z1:asm {
     add  si, Word Ptr XP
     mov  cx, dx
   }
z2:asm {
    cmp  al, ds:[si]
    jz   z3
    movsb
    loop z2
    jmp  z4
   }
z3:asm {
    inc  si
    inc  di
    loop z2
   }
z4:asm {
    add  di, bx
    add  si, Word Ptr X1
    dec  ah
    jnz  z1

    pop  ds
   }
}
void overputpic(unsigned int X,unsigned int Y ,unsigned char BackColor ,void  *P)
{
asm {
    push ds
    lds  si, [P]
    mov  ax, 0A000h
    mov  es, ax
    mov  ax, Word Ptr Y
    mov  bx, 320
    mul  bx
    add  ax, Word Ptr X
    mov  di, ax
    mov  dx, ds:[si]
    mov  ah, ds:[si+2]
    inc  ah
    add  si, 7
    inc  dx

    sub  bx, dx
    mov  al, BYTE PTR BackColor
 }
z1:asm mov  cx, dx
z2:asm {
    cmp  al, ds:[si]
    jz   z3
    movsb
    loop z2
    jmp  z4
   }
z3:asm {
    inc  si
    inc  di
    loop z2
   }
z4:asm {
    add  di, bx
    dec  ah
    jnz  z1

    pop  ds
   }
}

void backputpic(unsigned int X,unsigned int Y,void  *P)
{
 asm {
    push ds
    lds  bx, [P]
    mov  ax, 0A000h
    mov  es, ax
    mov  ax, Word Ptr Y
    mov  cx, 320
    mul  cx
    add  ax, Word Ptr X
    mov  di, ax
    mov  ch, 0
    mov  dx, [bx]
    mov  cl, [bx+2]
    inc cl
    add bx, 7
    inc dx
   }
z1:asm mov si, dx
z2:asm {
    mov al, [bx+si-1]
    mov es:[di], al
    inc di
    dec si
    jnz z2
    add bx, dx
    add di, 320
    sub di, dx
    loop z1

    pop ds
   }
}

void partputpic(unsigned X,unsigned Y,unsigned FromX,unsigned FromY,unsigned ToX,unsigned ToY,void * P)
{
asm {
    push ds
    mov  ax, 0A000h
    mov  es, ax              //ES - $A000 }
    mov  ax, Word Ptr Y
    mov  cx, 320
    mul  cx
    add  ax, Word Ptr X
    mov  di, ax              //ES:DI point to the location of the Screen }
    lds  si, [P]             //DS:SI point to where P is pointing }
    mov  ax, Word Ptr FromY
    mov  cx, [si+2]
    mul  cx
    add  ax, Word Ptr FromX

    mov  dx, Word Ptr ToX
    sub  dx, Word Ptr FromX
    inc  dx
    mov  cx, Word Ptr ToY
    sub  cx, Word Ptr FromY
    inc  cx

    mov  bx, [si]
    sub  bx, dx
    add  si, ax
    add  si, 7
    mov  ax, 320
    sub  ax, dx
  }
Z1:asm {
    push cx
    mov  cx, dx
    rep  movsb                //Put row }
    add  di, ax
    add  si, bx
//   sub  si, dx}
    pop  cx
    loop Z1
    pop  ds
  }
}
int load(char * fname,void * P)
{
  int file=open(fname,O_BINARY|O_RDONLY);
  if (file==NOFILE) return NOFILE;
  read(file,P,filelength(file));
  close(file);
  return 0;
}

int loadcol(char *FileName)
{
  unsigned char DAC[256][3];
  int I;
  int File = open(FileName,O_BINARY|O_RDONLY);
  if (File==-1) return -1;
  read(File,(unsigned char *)&DAC,768);
  close(File);
  for (I=0;I<=255;I++)
      {
	   outportb(0x3c8,I);
	   outportb(0x3c9,DAC[I][0]);
	   outportb(0x3c9,DAC[I][1]);
	   outportb(0x3c9,DAC[I][2]);
      }
  return 0;
}
void setscreenwidth(void)
{
  unsigned char mode;
  asm {
    mov ah,0fh
    int 10h
    mov mode,al
  }
  switch (mode) {
    case 19:ScreenWide=320;ScreenHeight=200;ScreenColors=256;break;
    case 37:ScreenWide=320;ScreenHeight=400;ScreenColors=256;break;
    case 38:ScreenWide=320;ScreenHeight=480;ScreenColors=256;break;
    case 39:ScreenWide=800;ScreenHeight=600;ScreenColors=256;break;
    case 40:ScreenWide=1024;ScreenHeight=768;ScreenColors=256;break;
    case 31:ScreenWide=800;ScreenHeight=600;ScreenColors=16 ;break;
    case 33:ScreenWide=1024;ScreenHeight=768;ScreenColors=16 ;break;
    case 42:ScreenWide=1280;ScreenHeight=1024;ScreenColors=16 ;break;
    case 18:ScreenWide=640;ScreenHeight=480;ScreenColors=16 ;break;
    case 14:ScreenWide=640;ScreenHeight=200;ScreenColors=16 ;break;
    case 16:ScreenWide=640;ScreenHeight=350;ScreenColors=16 ;break;
    case  4:ScreenWide=640;ScreenHeight=200;ScreenColors=4  ;break;
    case  6:ScreenWide=640;ScreenHeight=200;ScreenColors=2  ;break;
    case 17:ScreenWide=640;ScreenHeight=480;ScreenColors=2  ;break;
    default:ScreenWide=0;ScreenHeight=0;ScreenColors=0;break; //this could mean text
  }
}
#endif
#endif
#endif
#endif
