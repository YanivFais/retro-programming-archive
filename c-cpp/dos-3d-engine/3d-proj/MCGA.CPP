#ifndef ___MCGA2__H
#define ___MCGA2__H
#include <dos.h>
#include <conio.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <math.h>
#define Up 0
#define Right 1
#define Down 2
#define Left 3
#define Byte unsigned char
struct p____2____d {int x,y;};
void SetPixel(unsigned X,unsigned Y,Byte C);
unsigned char GetPixel(unsigned X,unsigned Y);
void DrawLineH(unsigned X1,unsigned X2,unsigned Y1,Byte C);
void DrawLineV(unsigned X1,unsigned Y1,unsigned Y2,Byte C);
void DrawLine(int X1,int Y1,int X2,int Y2,Byte C);
void SetColor(Byte Nr,Byte R,Byte G,Byte B);
void GetColor(Byte Nr,Byte*R,Byte*G,Byte*B);
//int  PaintChar(int Ch,int X,int Y,Byte C);
void GrWrite(int X,int Y,Byte C, char *S);
void LoadFont(Byte Nr, char *Name);
void SetText(Byte Nr,Byte MultX,Byte DivX,Byte MultY,Byte DivY);
//void DrawPolygon(int Count,p____2____d*P,Byte C);
void Fill(int X,int Y,Byte C);
void Flood(int X,int Y,Byte C,Byte C2);
void MCGAOn(void);
void MCGAOff(void);
//void FillPolygon(int Size,p____2____d*P1,Byte C);
void Ellipse(int MX,int MY,int A,int B, Byte C);
void FillEllipse(int MX,int MY,int A,int B,Byte C);
void Circle(int X,int Y,int R,Byte C);
void FillCircle(int X,int Y,int R,Byte C);
//void RotateArray(void* P,int Count,int MX,int MY,float Winkel);
//void N4eck(int N,int X,int Y,int R1,int R2,Byte C);
//void Neck(int N,int X,int Y,int A,int B,float Drehen);
//void DrawRing(int X,int Y,int R1,int R2,Byte C);
//void FillRing(int X,int Y,int R1,int R2,Byte C);
void SetFrameColor(Byte C);
void RecTangle(int X1,int Y1,int X2,int Y2,Byte C);
//void GetImage(int X1,int Y1,int X2,int Y2, void *P);
//void PutImage(int X1,int Y1, void *P);
//void PutImagePart(int X1,int Y1,int XS2,int YS2,void* P);
void FillBlock(int X1,int Y1,int X2,int Y2,Byte C);
void ScrollLeft(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2);
void ScrollRight(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2);
void ScrollUp(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2);
void ScrollDown(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2);
void Scroll(Byte Direction,unsigned X1,unsigned Y1,unsigned X2,unsigned Y2);
void SwitchOff(void);
void SwitchOn(void);
//void LoadPalette(char*DateiName);
//void SavePalette(char*DateiName);
//void LoadScreen(char *DateiName);
//void SaveScreen(char *DateiName);
void BCircle(int X,int Y,int R, Byte C);
void BFillCircle(int X,int Y,int R, Byte C);
void Split(int Row);
void ScrollText(unsigned Nr);
void SetStart(unsigned S);
void VerticalRetrace(void);
//void SetOffset(Byte B);
//void LoadSprite(char *DateiName,void* P);
//void SaveSprite(char *DateiName,void* P);
//unsigned SpriteXSize(void*Sprite);
//unsigned SpriteYSize(void*Sprite);
//unsigned SpriteSize(void*Sprite);
void FillScreen(Byte C);
void SetChain4(void);
void ClearChain4(void);
void CharHeight(Byte B);
void Wait4Line(void);
void CLI(void);
void STI(void);
//void PutImage4(int X1,int Y1,void * P);
//void SetWriteMap(Byte Map);
//void SetWriteMode(Byte M);
void Unchain(void);
void Rechain(void);
void ClearScreen(void);
void SetModeNr(unsigned Nr);
//void SetModeReg(char * Reg);
void Init13X(void);
//void SetReadMap(Byte Map);
//void SetLineRepeat(Byte Nr);
//void SetDoubleLines(int ok);
//void SetHorizOfs(Byte Count);
void DrawLineH4(int X1,int X2,int Y, Byte C);
void DrawLineV4(int X,int Y1,int Y2, Byte C);

const MaxFont=4;
char* FontName[MaxFont][4] = {("TRIP"),("LITT"),("SANS"),("GOTH")};
const VekMax=100;
const X_zu_Y=0.69;
struct FontType {
		   Byte FBuf[16000];
		   unsigned* WPtr;
		   int DataOffs,MinChar,TBStart,TblSize,WidthTbl,VecStart,CUp,CDown;
		   int GLine,Index,CharWidth;
     };

   FontType *Font[4];
   Byte FontNr,MX,DX,MY,DY;
   Byte CurrMode,OldMode;

void SetPixel(unsigned X,unsigned Y,Byte C)
{
     asm {
	mov ax,0a000h
	mov es,ax
	mov bx,X
	mov dx,Y
	xchg dh,dl
	mov al,C
	mov di,dx
	shr di,1
	shr di,1
	add di,dx
	add di,bx
	stosb
     }
}
#pragma warn -rvl
Byte GetPixel(unsigned X,unsigned Y)
{
     asm {
	mov ax,0a000h
	mov es,ax
	mov bx,X
	mov dx,Y
	mov di,dx
	shl di,1
	shl di,1
	add di,dx
	mov cl,6
	shl di,cl
	add di,bx
	mov al,es:[di]
	mov [bp-1],al
     }
}

void DrawLineH(unsigned X1,unsigned X2,unsigned Y1,Byte C)
{
     asm {
	mov ax,0a000h
	mov es,ax
	mov ax,Y1
	mov di,ax
	shl di,1
	shl di,1
	add di,ax
	mov cl,6
	shl di,cl
	mov bx,X1
	mov dx,X2
	cmp bx,dx
	jl Gt1
	xchg bx,dx
      }
Gt1: asm {
	inc dx
	add di,bx
	mov cx,dx
	sub cx,bx
	shr cx,1
	mov al,C
	mov ah,al
	ror bx,1
	jnb Gt2
	stosb
	ror dx,1
	jnb Gt3
	dec cx
      }
Gt3: asm  rol dx,1
Gt2: asm {
	rep
	stosw
	ror dx,1
	jnb Gt4
	stosb
      }
Gt4:
}

void DrawLineV(unsigned X1,unsigned Y1,unsigned Y2,Byte C)
{
     asm {
	mov ax,X1
	mov bx,Y1
	mov dx,Y2
	cmp bx,dx
	jl Label1
	xchg bx,dx
      }
Label1: asm {
	mov di,bx
	shl di,1
	shl di,1
	add di,bx
	mov cl,6
	shl di,cl
	add di,ax
	mov cx,0a000h
	mov es,cx
	mov cx,dx
	sub cx,bx
	inc cx
	mov al,C
	mov bx,13fh
      }
Label2: asm {
	stosb
	add di,bx
	loop Label2
     }
}

void DrawLine(int X1,int Y1,int X2,int Y2,Byte C)
{
     asm {
	mov al,C
	xor ah,ah
	mov si,ax
	mov ax,X1
	cmp ax,319
	ja LabelEnde
	mov bx,X2
	cmp bx,319
	ja LabelEnde
	mov cx,Y1
	cmp cx,199
	ja LabelEnde
	mov dx,Y2
	cmp dx,199
	ja LabelEnde
	cmp ax,bx
	jnz Labelweiter
	cmp cx,dx
	jnz Labelvertical
	push ax
	push cx
	push si
      }
	SetPixel(_AX,_CX,_SI);
	asm jmp LabelEnde
Labelweiter:asm {
	cmp cx,dx
	jnz Labelweiter2
	push ax
	push bx
	push cx
	push si
      }
	DrawLineH(_AX,_BX,_CX,_SI);
      asm jmp LabelEnde
Labelvertical:asm {
	push ax
	push cx
	push dx
	push si
       }
       DrawLineV(_AX,_CX,_DX,_SI);
       asm jmp LabelEnde
Labelweiter2:asm {
	cmp cx,dx
	jbe Label1
	xchg cx,dx
	xchg ax,bx
      }
Label1: asm {
	mov di,cx
	shl di,1
	shl di,1
	add di,cx
	push si
	mov si,bx
	mov bx,dx
	sub bx,cx
	mov cl,06
	shl di,cl
	add di,ax
	mov dx,si
	pop si
	sub dx,ax
	mov ax,0a000h
	mov es,ax
	mov ax,si
	push bp
	or dx,0
	jge Labeljmp1
	neg dx
	cmp dx,bx
	jbe Labeljmp3
	mov cx,dx
	inc cx
	mov si,dx
	shr si,1
	std
	mov bp,320
      }
Label1c: asm   stosb
Label1b: asm {
	or si,si
	jge Label1a
	add di,bp
	add si,dx
	jmp Label1b
       }
Label1a: asm {
	sub si,bx
	loop Label1c
	jmp LabelEnde2
       }
Labeljmp3:asm {
	mov cx,bx
	inc cx
	mov si,bx
	neg si
	sar si,1
	cld
	mov bp,319
       }
Label2c: asm   stosb
Label2b: asm {
	or si,si
	jl Label2a
	sub si,bx
	dec di
	jmp Label2b
       }
Label2a: asm {
	add di,bp
	add si,dx
	loop Label2c
	jmp LabelEnde2
       }
Labeljmp1:asm {
	cmp dx,bx
	jbe Labeljmp4
	mov cx,dx
	inc cx
	mov si,dx
	shr si,1
	cld
	mov bp,320
       }
Label3c:asm  stosb
Label3b:asm {
	or si,si
	jge Label3a
	add di,bp
	add si,dx
	jmp Label3b
       }
Label3a:asm {
	sub si,bx
	loop Label3c
	jmp LabelEnde2
       }
Labeljmp4:asm {
	mov cx,bx
	inc cx
	mov si,bx
	neg si
	sar si,1
	std
	mov bp,321
       }
Label4c: asm    stosb
Label4b: asm {
	or si,si
	jl Label4a
	sub si,bx
	inc di
	jmp Label4b
       }
Label4a: asm {
	add di,bp
	add si,dx
	loop Label4c
       }
LabelEnde2:asm {
	pop bp
	cld
       }
LabelEnde:
}

void SetColor(Byte Nr,Byte R,Byte G,Byte B)
{
     outportb(0x3C8,Nr);
     outportb(0x3C9,R);
     outportb(0x3C9,G);
     outportb(0x3C9,B);
}

void GetColor(Byte Nr,Byte*R,Byte*G,Byte*B)
{
     outportb(0x3C7,Nr);
     *R=inportb(0x3C9);
     *G=inportb(0x3C9);
     *B=inportb(0x3C9);
}

/*int PaintChar(int Ch,int X,int Y,int ,Byte C)
{
   int XVec,YVec,Func,GraphX,GraphY;
//   WITH Font[FontNr]^ DO
     {
	  if ((Ch<(*Font[FontNr]).MinChar) || (Ch>(*Font[FontNr]).MinChar+(*Font[FontNr]).TblSize-1))
	     return 1;
	  (*Font[FontNr]).Index=(*Font[FontNr]).VecStart+(*Font[FontNr]).FBuf[(*Font[FontNr]).TBStart+(Ch-(*Font[FontNr]).MinChar)*2]+(*Font[FontNr]).FBuf[(*Font[FontNr]).TBStart+(Ch-(*Font[FontNr]).MinChar)*2+1]*256;
	  do {
		XVec=(*Font[FontNr]).FBuf[(*Font[FontNr]).Index];
		YVec=(*Font[FontNr]).FBuf[(*Font[FontNr]).Index+1];
		(*Font[FontNr]).Index+=2;
		Func=(XVec & 0x80) >> 6+(YVec & 0x80) >> 7;
		XVec=XVec & 0x7F;
		YVec=YVec & 0x7F;
		if (XVec>=0x40)
		   XVec=-128+XVec;
		if (YVec>=0x40)
		   YVec=-128+YVec;
		if (MX!=1)
		   XVec=XVec*MX;
		if (DX!=1)
		   XVec=XVec / DX;
		if (MY!=1)
		   YVec=YVec*MY;
		if (DY!=1)
		   YVec=YVec / DY;
		switch (Func) {
		     case 2:{
			    GraphX=X+XVec;
			    GraphY=(*Font[FontNr]).CUp+Y-YVec;
		       }break;
		     case 3:{
			    DrawLine(X+XVec,(*Font[FontNr]).CUp+Y-YVec,GraphX,GraphY,C);
			    GraphX=X+XVec;
			    GraphY=(*Font[FontNr]).CUp+Y-YVec;
		       }break;
		}
	  } while  (Func==0);
     }
     return 0;
} */

void GrWrite(int X,int Y,Byte C,char *S)
{
     Byte I;

//     WITH Font[FontNr]^ DO
     {
	  for (I=1;I<(S[0]);I++) {
	       if (X+(*Font[FontNr]).FBuf[(*Font[FontNr]).WidthTbl+(S[I])-(*Font[FontNr]).MinChar]*MX / DX>319)
	       {
		    X=0;
		    if (Y+((*Font[FontNr]).CUp-(*Font[FontNr]).CDown)*MY / DY>319)
		       return;
		    Y+=((*Font[FontNr]).CUp-(*Font[FontNr]).CDown)*MY / DY;
	       }
//	       if (PaintChar((S[I]),X,Y,C))
		  X+=((*Font[FontNr]).FBuf[(*Font[FontNr]).WidthTbl+(S[I])-(*Font[FontNr]).MinChar])*MX / DX;
	  }
     }
}

void LoadFont(Byte Nr,char *Name)
{
   int X,ChrFile;
     (Font[Nr])=new(FontType);
//     WITH Font[Nr]^ DO
     { //cutted the +'.CHR' ..!!
	  ChrFile=open(Name,O_RDONLY|O_BINARY);
	  read(ChrFile,(*Font[FontNr]).FBuf,filelength(ChrFile));
	  close(ChrFile);
	  X=0;
	  while ((X<0x80)&&((*Font[FontNr]).FBuf[X]!=0x1A))
		(X++);
	  (X++);
	  (*Font[FontNr]).DataOffs=(*Font[FontNr]).FBuf[X]+(*Font[FontNr]).FBuf[X+1] << 8;
	  (*Font[FontNr]).TblSize=(*Font[FontNr]).FBuf[(*Font[FontNr]).DataOffs+1];
	  (*Font[FontNr]).MinChar=(*Font[FontNr]).FBuf[(*Font[FontNr]).DataOffs+4];
	  (*Font[FontNr]).CUp=(*Font[FontNr]).FBuf[(*Font[FontNr]).DataOffs+8];
	  (*Font[FontNr]).CDown=(char((*Font[FontNr]).FBuf[(*Font[FontNr]).DataOffs+0x0A]));
	  (*Font[FontNr]).TBStart=(*Font[FontNr]).DataOffs+0x10;
	  (*Font[FontNr]).WidthTbl=(*Font[FontNr]).TBStart+(*Font[FontNr]).TblSize << 1;
	  (*Font[FontNr]).WPtr=(unsigned int *)&((*Font[FontNr]).FBuf[(*Font[FontNr]).DataOffs+5]);
	  (*Font[FontNr]).VecStart=*(*Font[FontNr]).WPtr+(*Font[FontNr]).DataOffs;
     }
}

void SetText(Byte Nr,Byte MultX ,Byte DivX ,Byte MultY ,Byte DivY)
{
     if ((Nr<1) || (Nr>MaxFont))
	return;
     if (Font[Nr]==NULL)
	LoadFont(Nr,((char *)FontName[Nr]));
     FontNr=Nr;
     MX=MultX;
     DX=DivX;
     MY=MultY;
     DY=DivY;
}

/*void DrawPolygon(int Count,p____2____d * P,Byte C)
{
 typedef p____2____d PunkteArray[16383];
   PunkteArray *A=(PunkteArray*)MK_FP(FP_SEG(P),FP_OFF(P));
   int I;
     DrawLine((*A)[Count,1],
     *A[Count,2],
     *A[1,1],
     *A[1,2],C);
     for (I=2;I<Count;I++)
       DrawLine(*A[I-1,1],*A[I-1,2],*A[I,1],*A[I,2],C);
}
  */
   void Do(int L,int R,int Y,Byte UpDown,Byte C2,Byte C)
   {
      int X,X2;
	if (GetPixel(L,Y)==C2)
	   while ((L>0) && (GetPixel(L-1,Y)==C2))
		 (L--);
	X=L;
	if (GetPixel(R,Y)==C2)
	   while ((R<319) && (GetPixel(R+1,Y)==C2) )
		 (R++);
	while (X<=R)
	{
	     X2=X;
	     if (GetPixel(X,Y)==C2)
	     {
		  while ((GetPixel(X+1,Y)==C2) && (X<319))
			(X++);
		  DrawLineH(X2,X,Y,C);
		  if (UpDown==2)
		  {
		       if (Y>0)
			  Do(X2,X,Y-1,2,C2,C);
		       if (Y<199)
			  if ((L>X2) && (R<X))
			  {
			       Do(X2,L-1,Y+1,1,C2,C);
			       Do(R+1,X,Y+1,1,C2,C);
			  }
			  else
			  if ((L<=X2) && (R<X))
			     Do(R+1,X,Y+1,1,C2,C);
			  else
			  if ((L>X2) && (R>=X))
			     Do(X2,L-1,Y+1,1,C2,C);
		  }
		  if (UpDown==1)
		  {
		       if (Y<199)
			  Do(X2,X,Y+1,1,C2,C);
		       if (Y>0)
			  if ((L>X2) && (R<X))
			  {
			       Do(X2,L-1,Y-1,2,C2,C);
			       Do(R+1,X,Y-1,2,C2,C);
			  }
			  else
			  if ((L<=X2) && (R<X))
			     Do(R+1,X,Y-1,2,C2,C);
			  else
			  if ((L>X2) && (R>=X))
			     Do(X2,L-1,Y-1,2,C2,C);
		  }
	     }
	     ++(X);
	}
   }

void Fill(int X,int Y,Byte C)
{
   Byte C2;
     C2=GetPixel(X,Y);
     if (Y!=0)
	--(Y);
     Do(X,X,Y,2,C2,C);
     Do(X,X,Y+1,1,C2,C);
}

void Flood(int X,int Y,Byte C,Byte C2)
{
     if (Y!=0)
	--(Y);
     Do(X,X,Y,2,C2,C);
     Do(X,X,Y+1,1,C2,C);
}

void MCGAOn(void)
{
     asm {
	mov ah,0xf
	int 10h
	mov [offset OldMode],al
     }
     asm {
	mov ax,13h
	int 10h
     }
}

void MCGAOff(void)
{
     asm {
	mov al,[offset OldMode]
	xor ah,ah
	int 10h
     }
}

/*void FillPolygon(int Size VAR P1; C:Byte);
TYPE
    Vektor=RECORD
                 X,Y,XMax,DX,DY,DZ,Z,Spalte:Integer;
	   }
    VekPoly=ARRAY[1..VekMax,1..2,1..2] OF Integer;
VAR
   P:ARRAY[1..VekMax,1..2] OF Integer ABSOLUTE P1;
   Sp:VekPoly;
   NF:Boolean;
   V:ARRAY[1..VekMax] OF Vektor;
   S:ARRAY[1..2*VekMax] OF Integer;
   I,J,K,N,SX,YRMin,YRMax,YR,XMin,YMin,YMax,I2:Integer;
{
     if Size>VekMax
        Exit;
     K:=1;
     FOR I:=1 TO Size DO
     {
          Sp[K,1,1]:=P[I,1];
          Sp[K,1,2]:=P[I,2];
	  if I=Size
	  {
               Sp[K,2,1]:=P[1,1];
	       Sp[K,2,2]:=P[1,2];
	  }
	  else
	  {
	       Sp[K,2,1]:=P[I+1,1];
               Sp[K,2,2]:=P[I+1,2];
	  }
	  if Sp[K,2,2]-Sp[K,1,2]<0
	  {
               J:=Sp[K,2,1];
               Sp[K,2,1]:=Sp[K,1,1];
	       Sp[K,1,1]:=J;
	       J:=Sp[K,2,2];
               Sp[K,2,2]:=Sp[K,1,2];
               Sp[K,1,2]:=J;
	  }
	  ++(K);
     }
     YRMin:=199;
     YRMax:=0;
     FOR K:=1 TO Size DO
         FOR I:=1 TO 2 DO
	 {
	      if Sp[K,I,2]>YRMax
		 YRMax:=Sp[K,I,2];
	      if Sp[K,I,2]<YRMin
		 YRMin:=Sp[K,I,2];
	 }
     if YRMin<0
        YRMin:=0;
     if YRMax>199
        YRMax:=199;
     FOR K:=1 TO Size DO
	 WITH V[K] DO
	 {
              XMin:=Sp[K,1,1];
	      YMin:=Sp[K,1,2];
	      XMax:=Sp[K,2,1];
              YMax:=Sp[K,2,2];
              DX:=Abs(XMin-XMax);
              DY:=Abs(YMin-YMax);
              X:=XMin;
              Y:=YMin;
	      if XMin<XMax
		 Z:=1
	      else Z:=-1;
	      if DX>DY
                 I2:=DX
	      else I2:=DY;
              DZ:=I2 DIV 2;
              Spalte:=XMin;
	 }
     FOR YR:=YRMin TO YRMax DO
     {
          N:=0;
	  FOR K:=1 TO Size DO
	      if ((Sp[K,1,2]<=YR) AND (YR<SP[K,2,2])) OR ((YR=YRMax) AND (YRMax=Sp[K,2,2]) AND (YRMax!=Sp[K,1,2]))
	      {
                   WITH V[K] DO
		   {
			++(N);
                        S[N]:=X;
                        SX:=X;
                        REPEAT
			      if DZ<DX
			      {
				   DZ:=DZ+DY;
                                   X:=X+Z;
			      }
			      if DZ>=DX
			      {
                                   DZ:=DZ-DX;
				   ++(Y);
			      }
			      if Y=YR
                                 SX:=X;
			      ++(Spalte,Z);
			UNTIL (Y>YR) OR (Spalte=XMax);
			++(N);
                        S[N]:=SX;
		   }
	      }
          FOR I:=2 TO N DO
              FOR K:=N DOWNTO I DO
		  if S[K-1]>S[K]
		  {
                       J:=S[K-1];
                       S[K-1]:=S[K];
		       S[K]:=J;
		  }
          K:=1;
	  while K<=N DO
	  {
	       if S[K]<0
		  S[K]:=0;
	       if S[K+3]>319
		  S[K+3]:=319;
               DrawLineH(S[K],S[K+3],YR,C);
               K:=K+4;
	  }
     }
}
  */
void Ellipse(int MX,int MY,int A,int B,Byte C)
{
   int X,Y,X2,J;
     --(B);
     X2=A;
     for (Y=0;Y<B;Y++)
     {
	  X=(A/B*sqrt((B*B)-((Y-0.5)*(Y=0.5))));
	  for (J=X;X<X2;J++)
	  {
	       SetPixel(MX+J,MY+Y,C);
	       SetPixel(MX-J,MY+Y,C);
	       SetPixel(MX+J,MY-Y,C);
	       SetPixel(MX-J,MY-Y,C);
	  }
	  X2=X;
     }
     ++(B);
     for (J=0;J<X;J++)
     {
	  SetPixel(MX+J,MY+B,C);
	  SetPixel(MX-J,MY+B,C);
	  SetPixel(MX+J,MY-B,C);
	  SetPixel(MX-J,MY-B,C);
     }
}

void FillEllipse(int MX,int MY,int A,int B,Byte C)
{
   #pragma warn -waus
   int X,Y,X2,J;
     --(B);
     X2=A;
     DrawLineH(MX-A,MX+A,MY,C);
     for (Y=1;Y<B;Y++)
     {
	  X=(A/B*sqrt(((long(B)))-((Y-0.5)*(Y-0.5))));
	  DrawLineH(MX-X,MX+X,MY+Y,C);
	  DrawLineH(MX-X,MX+X,MY-Y,C);
	  X2=X;
     }
}

void Circle(int X,int Y,int R,Byte C)
{
     Ellipse(X,Y,R,(R*X_zu_Y),C);
}

void FillCircle(int X,int Y,int R,Byte C)
{
     FillEllipse(X,Y,R,(R*X_zu_Y),C);
}

/*void RotateArray(VAR P; Count,MX,MY:Integer; Winkel:Real);
TYPE
    PunkteArray=ARRAY[1..16383,1..2] OF Integer;
VAR
   A:PunkteArray ABSOLUTE P;
   I,X,Y:Integer;
   CosWi,SinWi:Real;
{
     Winkel:=-Pi*Winkel/180;
     CosWi:=Cos(Winkel);
     SinWi:=Sin(Winkel);
     for ( I:=1 TO Count DO
     {
	  X:=A[I,1]-MX;
	  Y:=A[I,2]-MY;
	  A[I,1]:=Round(X*CosWi+Y*SinWi)+MX;
	  A[I,2]:=Round(-X*SinWi+Y*CosWi)+MY;
     }
}
  */
/*void N4eck(N,X,Y,R1,R2:Integer; C:Byte);
VAR
   D:ARRAY[0..100] OF Word;
   I,X1,Y1,X2,Y2:Integer;
   Pi180:Real;
{
     Pi180:=Pi/180;
     for ( I:=0 TO N DO
         D[I]:=Round(Sin(Pi180*I/N*90)*10000);
     X1:=Round(D[0]*R1/10000);
     Y1:=Round(D[N]*R2/10000);
     for ( I:=1 TO N DO
     {
          X2:=Round(D[I]*R1/10000);
	  Y2:=Round(D[N-I]*R2/10000);
	  DrawLine(X-X1,Y+Y1,X-X2,Y+Y2,C);
          DrawLine(X+X1,Y+Y1,X+X2,Y+Y2,C);
	  DrawLine(X+X1,Y-Y1,X+X2,Y-Y2,C);
          DrawLine(X-X1,Y-Y1,X-X2,Y-Y2,C);
          X1:=X2;
          Y1:=Y2;
     }
}

void Neck(N,X,Y,A,B:Integer; Drehen:Real);
VAR
   I:Integer;
   Winkel,Wi:Real;
   P:ARRAY[1..100,1..2] OF Integer;
{
     Winkel:=2*Pi/N;
     Wi:=Winkel;
     for ( I:=1 TO N DO
     {
          P[I,1]:=Round(A*Cos(Wi))+X;
	  P[I,2]:=Round(B*Sin(Wi))+Y;
	  Wi:=Wi+Winkel;
     }
     if Drehen!=0
	RotateArray(P,N,X,Y,Drehen);
     DrawPolygon(N,P,255);
}

void DrawRing(X,Y,R1,R2:Integer; C:Byte);
TYPE
    Arr52=ARRAY[1..52,1..2] OF Integer;
CONST
     D:ARRAY[1..14] OF Integer=(0,1205,2393,3546,4647,5681,6631,7485,8230,8855,9350,9709,9927,10000);
     A:Arr52=(
     (0,10000),(1205,9927),(2393,9709),(3546,9350),(4647,8855),(5681,8230),(6631,7485),
     (7485,6631),(8230,5681),(8855,4647),(9350,3546),(9709,2393),(9927,1205),
     (10000,0),(9927,-1205),(9709,-2393),(9350,-3546),(8855,-4647),(8230,-5681),(7485,-6631),
     (6631,-7485),(5681,-8230),(4647,-8855),(3546,-9350),(2393,-9709),(1205,-9927),
     (0,-10000),(-1205,-9927),(-2393,-9709),(-3546,-9350),(-4647,-8855),(-5681,-8230),(-6631,-7485),
     (-7485,-6631),(-8230,-5681),(-8855,-4647),(-9350,-3546),(-9709,-2393),(-9927,-1205),
     (-10000,0),(-9927,1205),(-9709,2393),(-9350,3546),(-8855,4647),(-8230,5681),(-7485,6631),
     (-6631,7485),(-5681,8230),(-4647,8855),(-3546,9350),(-2393,9709),(-1205,9927));
VAR
   I,X1,Y1,X2,Y2:Integer;
   A2:Arr52;
{
     A2:=A;
     for ( I:=1 TO 52 DO
     {
          A2[I,1]:=X+Round(A2[I,1]/10000*R1);
	  A2[I,2]:=Y+Round(A2[I,2]/10000*R2);
     }
     DrawPolygon(52,A2,C);
}

void FillRing(X,Y,R1,R2:Integer; C:Byte);
TYPE
    Arr52=ARRAY[1..52,1..2] OF Integer;
CONST
     D:ARRAY[1..14] OF Integer=(0,1205,2393,3546,4647,5681,6631,7485,8230,8855,9350,9709,9927,10000);
     A:Arr52=(
     (0,10000),(1205,9927),(2393,9709),(3546,9350),(4647,8855),(5681,8230),(6631,7485),
     (7485,6631),(8230,5681),(8855,4647),(9350,3546),(9709,2393),(9927,1205),
     (10000,0),(9927,-1205),(9709,-2393),(9350,-3546),(8855,-4647),(8230,-5681),(7485,-6631),
     (6631,-7485),(5681,-8230),(4647,-8855),(3546,-9350),(2393,-9709),(1205,-9927),
     (0,-10000),(-1205,-9927),(-2393,-9709),(-3546,-9350),(-4647,-8855),(-5681,-8230),(-6631,-7485),
     (-7485,-6631),(-8230,-5681),(-8855,-4647),(-9350,-3546),(-9709,-2393),(-9927,-1205),
     (-10000,0),(-9927,1205),(-9709,2393),(-9350,3546),(-8855,4647),(-8230,5681),(-7485,6631),
     (-6631,7485),(-5681,8230),(-4647,8855),(-3546,9350),(-2393,9709),(-1205,9927));
VAR
   I,X1,Y1,X2,Y2:Integer;
   A2:Arr52;
{
     A2:=A;
     for ( I:=1 TO 52 DO
     {
	  A2[I,1]:=X+Round(A2[I,1]/10000*R1);
          A2[I,2]:=Y+Round(A2[I,2]/10000*R2);
     }
     FillPolygon(52,A2,C);
}
  */
void SetFrameColor(Byte C)
{
     asm {
	mov ax,0x1001
	mov bh,[bp+offset C]
	int 0x10
     }
}

void RecTangle(int X1,int Y1,int X2,int Y2,Byte C)
{
     DrawLineH(X1,X2,Y1,C);
     DrawLineH(X1,X2,Y2,C);
     DrawLineV(X1,Y1,Y2,C);
     DrawLineV(X2,Y1,Y2,C);
}

/*void GetImage(int X1,int Y1,int X2,int Y2,void * P)
{
   int * Data[32001]=(int *)MK_FP(FP_SEG(P),FP_OFF(P));
   char * CData[64003]=(char *)MK_FP(FP_SEG(P),FP_OFF(P));
   unsigned I,XS,YS;
     XS=X2-X1;
     YS=Y2-Y1;
     *Data[0]=(XS);
     *Data[1]=(YS);
     for ( i=0;i<YS;i++)
       memcpy(CData[(XS+1)*I+4],0xA000+(Y1+I)*320+X1,XS+1);
}

void PutImage(int X1,int Y1,void * P)
{
   int * Data[32003]=MK_FP(FP_SEG(P),FP_OFF(P));
   char * CData[64003]=MK_FP(FP_SEG(P),FP_OFF(P));
   unsigned I,XS,YS;
     XS=Data[0];
     YS=Data[1];
     for ( I=0;I<YS;I++0
	 memcpy(0xA000+(Y1+I)*320+X1,CData[(XS+1)*I+4],XS+1);
}
/*
void PutImage(X1,Y1:Integer; VAR P);
VAR
   Data:ARRAY[0..64003] OF Byte ABSOLUTE P;
   Adr,I,XS,YS:Word;
   DataDS,DataSI:Word;
{
     XS:=Data[0]+Data[1] SHL 8;
     YS:=Data[2]+Data[3] SHL 8;
     Adr:=Word(Y1)*320+X1;
     DataDS:=Seg(Data[4]);
     DataSI:=Ofs(Data[4]);
     asm {
	mov dx,ys
	inc dx
	mov bx,xs
	inc bx
	mov ax,0xa000
	mov es,ax
        mov di,adr
	mov si,DataSI
        mov ax,DataDS
        push ds
	mov ds,ax
	cld
Label1:     mov cx,bx
        rep movsb
	add di,320
        sub di,bx
	dec dx
	jnz Label1
        pop ds
     }
{
     for ( I:=0 TO YS DO
	 Move(Data[(XS+1)*I+4],Ptr(0xA000,(Y1+I)*320+X1)^,XS+1);
}
}

void PutImagePart(int X1,int Y1,int XS2,int YS2,void P)
{
   int * Data[32003]=MK_FP(FP_SEG(P),FP_OFF(P));
   char * CData[64003]=MK_FP(FP_SEG(P),FP_OFF(P));
   unsigned Adr,I,XS,YS;
   unsigned DataDS,DataSI;
     XS=Data[0]+1;
     YS=Data[1]+1;
     if ((XS2<0) || (XS2>XS))
	XS2=XS;
     if ((YS2<0) || (YS2>YS))
	YS2=YS;
     Adr=(unsigned(Y1))*320+X1;
     DataDS=FP_SEG(Data[4]);
     DataSI=FP_OFF(Data[4]);
     asm {
	mov dx,ys
	mov bx,xs2
	mov ax,0xa000
	mov es,ax
	mov di,adr
	mov si,DataSI
	mov ax,DataDS
	mov cx,xs
	sub cx,xs2
	push ds
	mov ds,ax
	mov ax,cx
	cld
      }
Label1: asm {
	mov cx,bx
	rep movsb
	add di,320
	sub di,bx
	add si,ax
	dec dx
	jnz Label1
	pop ds
     }

     for ( I=0;I<YS;I++)
	 memcpy(0xA000+(Y1+I)*320+X1,Data[(XS+1)*I+4],XS+1);
} */

void FillBlock(int X1,int Y1,int X2,int Y2,Byte C)
{
    int Y;
     for ( Y=Y1;Y<Y2;Y++)
	 DrawLineH(X1,X2,Y,C);
}

void ScrollLeft(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2)
{
     asm {
	push ds
	mov ax,0xa000
	mov es,ax
	mov ds,ax
	mov si,[bp+offset Y1]
	mov cx,[bp+offset Y2]
	sub cx,si
	inc cx
	mov ax,320
	mul si
	mov bx,[bp+offset X1]
	add ax,bx
	mov dx,[bp+offset X2]
	sub dx,bx
	inc dx
	cld
       }
Label1: asm {
	mov bx,cx
	mov di,ax
	dec di
	mov si,ax
	mov cx,dx
	rep movsb
	mov cx,bx
	add ax,320
	loop Label1
	pop ds
     }
}

void ScrollRight(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2)
{
     asm {
	push ds
	mov ax,0xa000
	mov es,ax
	mov ds,ax
	mov si,[bp+offset Y1]
	mov cx,[bp+offset Y2]
	sub cx,si
	inc cx
	mov ax,320
	mul si
	mov bx,[bp+offset X1]
	mov dx,[bp+offset X2]
	add ax,dx
	sub dx,bx
	inc dx
	std
      }
Label1: asm {
	mov bx,cx
	mov di,ax
	mov si,ax
	dec si
	mov cx,dx
	rep movsb
	mov cx,bx
        add ax,320
	loop Label1
        cld
	pop ds
     }
}

void ScrollUp(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2)
{
     asm {
	push ds
	mov ax,0xa000
	mov es,ax
	mov ds,ax
	mov si,[bp+offset Y1]
	mov cx,[bp+offset Y2]
        sub cx,si
	inc cx
        mov ax,320
        mul si
	mov bx,[bp+offset X1]
	add ax,bx
	mov dx,[bp+offset X2]
	sub dx,bx
	inc dx
	cld
      }
Label1: asm {
	mov bx,cx
	mov di,ax
	sub di,320
        mov si,ax
        mov cx,dx
        rep movsb
	mov cx,bx
        add ax,320
	loop Label1
        pop ds
     }
}

void ScrollDown(unsigned X1,unsigned Y1,unsigned X2,unsigned Y2)
{
     asm {
        push ds
	mov ax,0xa000
	mov es,ax
	mov ds,ax
	mov si,[bp+offset Y1]
	mov cx,[bp+offset Y2]
	mov ax,320
	mul cx
	sub cx,si
	inc cx
	mov bx,[bp+offset X1]
	mov dx,[bp+offset X2]
	add ax,bx
        sub dx,bx
        inc dx
	cld
      }
Label1: asm {
	mov bx,cx
	mov di,ax
	mov si,ax
	sub si,320
	mov cx,dx
	rep movsb
        mov cx,bx
	sub ax,320
	loop Label1
        pop ds
     }
}

void Scroll(Byte Direction,unsigned X1,unsigned Y1,unsigned X2,unsigned Y2)
{
     switch (Direction) {
	  case Up:ScrollUp(X1,Y1,X2,Y2);break;
	  case Right:ScrollRight(X1,Y1,X2,Y2);break;
	  case Down:ScrollDown(X1,Y1,X2,Y2);break;
	  case Left:ScrollLeft(X1,Y1,X2,Y2);break;
     }
}

void SwitchOff(void)
{
asm {
   mov dx,0x3c4
   mov al,1
   out dx,al
   inc dx
   in al,dx
   or al,0x20
   out dx,al
}
}

void SwitchOn(void)
{
asm {
   mov dx,0x3c4
   mov al,1
   out dx,al
   inc dx
   in al,dx
   and al,0xdf
   out dx,al
}
}
void LoadPalette(char * DateiName)
{
   int Datei;
   unsigned char RGB[256][3];
   Byte I;
   Datei=open(DateiName,O_RDONLY|O_BINARY);
    read(Datei,((char *)(&RGB)),768);
    close(Datei);
    SwitchOff();                     
     for ( I=0;I<255;I++)
	 SetColor(I,(Byte )RGB[I,1],(Byte )RGB[I,2],(Byte )RGB[I,3]);
     SwitchOn();
}
/*
void SavePalette(char *DateiName)
{
   int Datei;
   Byte RGB[256][3];
   Byte I;
    Datei=open(DateiName,O_RDONLY|O_BINARY);
    for (I=0;I<255;I++)
	 GetColor(I,&RGB[I,1],&RGB[I,2],&RGB[I,3]);
    write(Datei,((char *)(&RGB)),768);
    close(Datei);
}

void LoadScreen(char * DateiName)
{
   int Datei;
   Byte RGB[256][3];
   Byte I;
    Datei=open(DateiName,O_RDONLY|O_BINARY);
   read(Datei,RGB,768);
     SwitchOff();
     for ( I=0;I<255;I++)
	 SetColor(I,RGB[I,1],RGB[I,2],RGB[I,3]);
     char *B=MK_FP(0xa000,0);
     read(Datei,B,64000);
     SwitchOn();
     close(Datei);
}

void SaveScreen(char *DateiName)
{
   int Datei;
   Byte RGB[256][3];
   Byte I;
    Datei=open(DateiName,O_RDONLY|O_BINARY);
     for ( I=0;I<255;I++)
	 GetColor(I,&RGB[I,1],&RGB[I,2],&RGB[I,3]);
     write(Datei,RGB,768);
     char *B=MK_FP(0xa000,0);
     write(Datei,B,64000);
     close(Datei);
}
  */
void BCircle(int X,int Y,int R,Byte C)
{
   int XX4,XX,YY,D;
     XX=0;
     YY=R;
     D=3-(2*R);
     while (XX<=YY)
     {
	  SetPixel(X+XX,Y+YY,C);
	  SetPixel(X-XX,Y+YY,C);
	  SetPixel(X+XX,Y-YY,C);
	  SetPixel(X-XX,Y-YY,C);
	  SetPixel(X+YY,Y+XX,C);
	  SetPixel(X-YY,Y+XX,C);
	  SetPixel(X+YY,Y-XX,C);
	  SetPixel(X-YY,Y-XX,C);
	  XX4=XX << 2;
	  if (D<0)
	     (D+=XX4+6);
	  else
	  {
	      (D+=XX4-YY << 2+10);
	       --(YY);
	  }
	  ++(XX);
     }
}

void BFillCircle(int X,int Y,int R,Byte C)
{
   int XX4,XX,YY,D;

     XX=0;
     YY=R;
     D=3-(2*R);
     while (XX<=YY)
     {
	  DrawLineH(X-XX,X+XX,Y+YY,C);
	  DrawLineH(X-XX,X+XX,Y-YY,C);
	  DrawLineH(X-YY,X+YY,Y+XX,C);
	  DrawLineH(X-YY,X+YY,Y-XX,C);
	  XX4=XX << 2;
	  if (D<0)
	     (D+=XX4+6);
	  else
	  {
	       (D+=XX4-YY << 2+10);;
	       --(YY);
	  }
	  ++(XX);
     }
}

void Split(int Row)
{
     asm {
	mov dx,0x3d4
	mov ax,Row
	mov bh,ah
        mov bl,ah
        and bx,201h
	mov cl,4
	shl bx,cl
        mov ah,al
        mov al,18h
	out dx,ax
	mov al,7
	cli
	out dx,al
        inc dx
        in al,dx
        sti
        dec dx
	mov ah,al
        and ah,0efh
        or ah,bl
        mov al,7
	out dx,ax
        mov al,9
	cli
	out dx,al
        inc dx
        in al,dx
        sti
	dec dx
	mov ah,al
        and ah,0bfh
        shl bh,1
	shl bh,1
	or ah,bh
        mov al,9
	out dx,ax
     }
}

void ScrollText(unsigned Nr)
{
     asm {
	mov ax,Nr
	push es
	push cx
	push dx
	mov cx,0x40
	mov es,cx
	mov cl,es:[0x85]
        div cl
	mov cx,ax
	mov dx,es:[0x63]
        push dx
	mov al,0x13
	cli
        out dx,al
	jmp Label1
      }
Label1: asm {
	inc dx
        in al,dx
	sti
	mul cl
	shl ax,1
	mov es:[0x4e],ax
        pop dx
        mov cl,al
	mov al,0xc
        out dx,ax
	jmp Label2
       }
Label2: asm {
	mov al,0xd
	mov ah,cl
        out dx,ax
	jmp Label3
      }
Label3: asm {
	mov ah,ch
	mov al,8
	out dx,ax
	pop dx
	pop cx
	pop es
     }
}

void SetStart(unsigned S)
{
     asm {
	mov bx,S
	mov dx,0x3d4
	mov al,0xc
	mov ah,bh
        out dx,ax
	inc ax
        mov ah,bl
        out dx,ax
     }
}

void VerticalRetrace(void)
{
     asm {
	mov dx,0x3da
      }
Label1:  asm {
	in al,dx
	test al,8
	jz Label1
      }
Label2: asm {
	in al,dx
	test al,8
	jnz Label2
     }
}

void SetOffset(Byte B)
{
     asm {
	mov dx,0x3d4
	mov al,0x13
	mov ah,B
	out dx,ax
     }
}

/*void LoadSprite(DateiName:String; VAR P);
VAR
   Datei:File;
   Size,I:Word;
   P2:Pointer ABSOLUTE P;
{
     Assign(Datei,DateiName+'.SPR');
     Reset(Datei,1);
     Size:=FileSize(Datei);
     GetMem(P2,Size+15);
     if Ofs(P2^)!=0  
	P2:=Ptr(Seg(P2^)+1,0);
     BlockRead(Datei,P2^,Size);
     Close(Datei);
}

void SaveSprite(DateiName:String; VAR P);
VAR
   A:ARRAY[-4..32000] OF Byte ABSOLUTE P;
   Datei:File;
   Size,I:Word;
   XS,YS:Word;
{
     XS:=A[-4]+A[-3] SHL 8;
     YS:=A[-2]+A[-1] SHL 8;
     Assign(Datei,DateiName+'.SPR');
     Rewrite(Datei,1);
     Size:=(XS+1)*(YS+1)+4;
     BlockWrite(Datei,A,Size);
     Close(Datei);
}
  */
void FillScreen(Byte C)
{
     asm {
	mov ax,0xa000
	mov es,ax
	mov al,C
	mov ah,al
	cld
	xor di,di
	mov cx,32000
	rep stosw
     }
}

void Unchain(void)
{
     outport(0x3C4,0x0604);
     outport(0x3C4,0x0100);
     outport(0x3C2,0xE7);
     outport(0x3C4,0x0300);
     outport(0x3D4,0x0014);
     outport(0x3D4,0xE317);
     outport(0x3C4,0x0F02);
}

void Rechain(void)
{
     outport(0x3C4,0x0E04);
     outport(0x3C4,0x0100);
     outportb(0x3C2,0xE7);
     outport(0x3C4,0x0300);
     outport(0x3D4,0x4014);
     outport(0x3D4,0xA317);
}

void ClearScreen(void)
{
     outport(0x3C4,0x0F02);
     asm {
	mov ax,0xa000
	mov es,ax
	mov cx,16383
	db 0x66
	xor ax,ax
	xor di,di
	cld
	db 0x66
	rep stosw
     }
}

void SetChain4(void)
{
     outportb(0x3CE,0x05);
     outp(0x3CF,inp(0x3CF)& 0xEF);
     outp(0x3CE,0x06);
     outp(0x3CF,inp(0x3CF) & 0xFD);
     outp(0x3C4,0x04);
     outp(0x3C5,inp(0x3C5) & 0xF7);
     outp(0x3D4,0x14);
     outp(0x3D5,inp(0x3D5) & 0xBF);
     outp(0x3D4,0x17);
     outp(0x3D5,inp(0x3D5) | 0x40);
}

void ClearChain4(void)
{
     asm {
	mov ax,0xa000
	mov es,ax
	mov cx,32768
	xor di,di
	cld
	xor ax,ax
	rep stosw
     }
}

void CharHeight(Byte B)
{
     outp(0x3D4,0x09);
     outp(0x3D5,inp(0x3D5) & 0xE0 | B);
}

void Wait4Line(void)
{
     asm {
	mov dx,0x3da
      }
Label1: asm {
	in al,dx
	test al,1
	jnz Label1
       }
Label2:  asm {
	in al,dx
	test al,1
	jz Label2
     }
}

void CLI(void)
{
asm {
   cli
}
}

void STI(void)
{
asm {
   sti
}
}
void SetWriteMap(Byte Map)
{
     outp(0x3C4,2);   //could b Word port - do check...
     outp(0x3C5,Map);
}

/*void PutImage4(X1,Y1:Integer; VAR P);
VAR
   Data:ARRAY[0..64003] OF Byte ABSOLUTE P;
   Adr,I,J,K,XS,YS:Word;
   DataDS,DataSI:Word;
{
     XS:=Data[0]+Data[1] SHL 8;
     YS:=Data[2]+Data[3] SHL 8;
     DataDS:=Seg(Data);
     for ( J:=0 TO YS DO
     {
	  DataSI:=Ofs(Data)+4+(XS+1)*J;
	  for ( K:=0 TO 3 DO
	  {
               Adr:=Word(Y1+J)*80+(X1+K) SHR 2;
               SetWriteMap(1 SHL ((X1+K) AND 3));
	       asm {
                  push ds
		  mov ax,0xa000
                  mov es,ax
                  mov di,adr
                  mov cx,xs
		  shr cx,2
                  inc cx
		  mov si,datasi
		  mov ax,datads
                  mov ds,ax
                  mov bx,3
                  cld
Label1:               movsb
		  add si,bx
		  loop Label1
                  pop ds
	       }
	       ++(DataSI);
	  }
     }
}

FUNCTION SpriteXSize(Sprite:Pointer):Word;
{
     asm {
	push ds
        lds si,sprite
	lodsw
        inc ax
	mov Labelresult,ax
        pop ds
     }
}

FUNCTION SpriteYSize(Sprite:Pointer):Word;
{
     asm {
	push ds
	lds si,sprite
        lodsw
        lodsw
	inc ax
	mov Labelresult,ax
        pop ds
     }
}

FUNCTION SpriteSize(Sprite:Pointer):Word;
{
     asm {
        push ds
        lds si,sprite
        lodsw
	inc ax
        mov bx,ax
        lodsw
	inc ax
	mul bx
        add ax,4
	mov Labelresult,ax
	pop ds
     }
}
  */
void SetWriteMode(Byte M)
{
     outp(0x3CE,0x05);
     outp(0x3CF,(inp(0x3CF) & 0xFC) | (M & 3));
}

void SetModeNr(unsigned Nr)
{
     asm {
	mov ax,Nr
	int 0x10
     }
}

/*void SetReg(Reg:Word; Index,Value:Byte);
VAR
   B:Byte;
{
     CASE Reg OF
	  0x3C0:{
		    B:=Port[0x3DA];
		    Port[0x3C0]:=Index OR 0x20;
		    Port[0x3C0]:=Value;
	       }
	  0x3C2,0x3C3:Port[Reg]:=Value;
	  else
	  {
	       Port[Reg]:=Index;
	       Port[Reg+1]:=Value;
	  }
     }
}

void SetModeReg(Reg:String);
TYPE
    RegRec=RECORD
		 Reg:Word;
		 Index:Byte;
		 Value:Byte;
	   }
VAR
   RegFile:File OF RegRec;
   RegSet:RegRec;
{
     Port[0x3D4]:=0x11;
     Port[0x3D5]:=Port[0x3D5] AND 0x7F;
     Assign(RegFile,Reg+'.REG');
     Reset(RegFile);
     while NOT Eof(RegFile) DO
     {
	  Read(RegFile,RegSet);
	  WITH RegSet DO
               SetReg(Reg,Index,Value);
     }
     ClearScreen;
}
  */
void Init13X(void)
{
     MCGAOn();
     SwitchOff();
     Unchain();
     ClearScreen();
     SwitchOn();
}

void SetReadMap(Byte Map)
{
     outp(0x3CE,Map << 8+4);
}

/*void SetLineRepeat(Byte Nr);
{
     Port[0x3D4]:=9;
     Port[0x3D5]:=Port[0x3D5] AND 0xF0+Nr;
}

void SetDoubleLines(Ok:Boolean);
{
     Port[0x3D4]:=9;
     Port[0x3D5]:=Port[0x3D5] AND 0x7F+Ord(Ok) SHL 7;
}

void SetHorizOfs(Count:Byte);
VAR
   I:Byte;
{
     I:=Port[0x3DA];
     Port[0x3C0]:=0x33;
     Port[0x3C0]:=Count SHL 1;
}
  */
void DrawLineH4(int X1,int X2,int Y,Byte C)
{
     asm {
	mov ax,0a000h
	mov es,ax
	mov ax,Y
	mov di,ax
	shl ax,2
	add di,ax
	shl di,4
	mov ax,X1
	shr ax,2
	add di,ax
	mov ax,X1
	mov bx,X2
	cmp ax,bx
	jg Label2
        shr ax,2
        shr bx,2
	cld
	mov dx,0x3c4
        cmp ax,bx
	jnz Label1
	mov al,2
	mov cx,X1
	and cl,3
	mov ah,0xe0
        rol ah,cl
	mov cx,X2
        and cl,3
        inc cx
	mov bh,15
        shl bh,cl
	or ah,bh
	xor ah,0x0f
	out dx,ax
	mov al,C
	stosb
	jmp Label2
       }
Label1:  asm {
	mov al,2
	mov cx,X1
        and cl,3
	mov ah,0x1F
	rol ah,cl
        out dx,ax
        mov al,C
	stosb
	mov al,2
	mov ah,0xF
        out dx,ax
	mov ax,X1
	mov bx,X2
        inc bx
	shr ax,2
        shr bx,2
	dec bx
        sub bx,ax
	mov cx,bx
	mov al,C
        mov ah,al
	shr cx,1
	jnc Label3
	stosb
       }
Label3: asm {
	rep stosw
	mov cx,X2
        inc cx
        and cl,3
	mov ah,0xF0
	rol ah,cl
	mov al,2
        out dx,ax
	mov al,C
	stosb
       }
Label2:
}

void DrawLineV4(int X,int Y1,int Y2,Byte C)
{
     SetWriteMap(1 << (X && 3));
     asm {
	mov ax,0a000h
	mov es,ax
	mov ax,Y1
	mov cx,Y2
	sub cx,ax
        inc cx
	shl ax,4
        mov di,ax
        shl ax,2
        add di,ax
	mov ax,X
	shr ax,2
	add di,ax
	mov al,C
	cld
      }
Label1: asm {
	stosb
	add di,79
	loop Label1
     }
}

void main(void)
{
 int i;
 for (i=0 ;i<7080;i++) ;
 MCGAOn();
 DrawLine(10,10,50,40,1);
 MCGAOff();
}
#endif