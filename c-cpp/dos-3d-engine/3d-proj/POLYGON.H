#include <math.h>
#include <dos.h>
#include <stdlib.h>
int * linedata;
unsigned sys;
void Polygon(unsigned segm,unsigned x1,unsigned y1,unsigned x2,unsigned y2,unsigned x3,unsigned y3,unsigned x4,unsigned y4,unsigned char c)
/*Draws a polygon with four edges with color c in a bank or on screen*/
/*label pixels1,pixels2,pixels3,pixels4,clear,lines,drawit,nodraw
      ,skip1a,skip1b,skip2a,skip2b,skip3a,skip3b,skip4a,skip4b
      ,drawword,startfast,lastodd;*/
{
    unsigned x[5],y[5],xs;
    int dy;
    unsigned dx,i,l,a,h1,v1,loopc;
   x[0]=x1; y[0]=y1;
   x[1]=x2; y[1]=y2;
   x[2]=x3; y[2]=y3;
   x[3]=x4; y[3]=y4;
   x[4]=x1; y[4]=y1;
   /*Clear the start-end-of-horizontal-line table*/
   asm {
      mov AX,[sys]
      mov ES,AX
      mov DI,0
      mov CX,200
   }
   clear: asm {
      mov word ptr ES:[DI],320       /*min value at current line*/
      mov word ptr ES:[DI+2],0       /*max value at current line*/
      add DI,4
      loop clear
   }
   /*Draw lines*/
   for (i=1;i<4;i++) {
//      b=0;
      if (abs(y[i]-y[i+1])>0)  {
	 if (y[i]<y[i+1])  {
	    if (x[i]<x[i+1])  {
	       h1=x[i];
	       v1=y[i];
	       dx=x[i+1]-h1;
	       dy=y[i+1]-v1;
	       xs=(dx << 7) / dy;
	       asm {
		  mov AX,[sys]          /*write min&max values in linedata*/
		  mov ES,AX
		  mov DI,[v1]           /*first line to fill*/
		  shl DI,2              /*4 bytes per line*/
		  mov BX,[h1]           /*get start-x for line*/
		  shl BX,7              /* *127 */
		  mov DX,[xs]           /*x-displacement per line*/
		  mov CX,[dy]
	       }
	       pixels1: asm {
		  mov SI,BX             /*get x*/
		  shr SI,7              /*divide by 127*/
		  cmp SI,ES:[DI]        /*smaller than min at this line?*/
		  jae skip1a
		  mov ES:[DI],SI        /*replace min*/
	       }
	       skip1a: asm {
		  cmp SI,ES:[DI+2]      /*greater than max at this line?*/
		  jbe skip1b
		  mov ES:[DI+2],SI      /*replace max*/
	       }
	       skip1b: asm {
		  add DI,4              /*next line*/
		  add BX,DX             /*update x-coord*/
		  loop pixels1          /*next pixel*/
	       }
	    } else {
	       h1=x[i+1];
	       v1=y[i+1];
	       dx=x[i]-h1;
	       dy=v1-y[i];
	       xs=(dx << 7) / dy;
	       asm {
		  mov AX,[sys]          /*write min&max values in linedata*/
		  mov ES,AX
		  mov DI,[v1]           /*first line to fill*/
		  shl DI,2              /*4 bytes per line*/
		  mov BX,[h1]           /*get start-x for line*/
		  shl BX,7              /* *127 */
		  mov DX,[xs]           /*x-displacement per line*/
		  mov CX,[dy]
	       }
	       pixels2: asm {
		  mov SI,BX             /*get x*/
		  shr SI,7              /*divide by 127*/
		  cmp SI,ES:[DI]        /*smaller than min at this line?*/
		  jae skip2a
		  mov ES:[DI],SI        /*replace min*/
	       }
	       skip2a: asm {
		  cmp SI,ES:[DI+2]      /*greater than max at this line?*/
		  jbe skip2b
		  mov ES:[DI+2],SI      /*replace max*/
	       }
	       skip2b: asm {
		  sub DI,4              /*next line*/
		  add BX,DX             /*update x-coord*/
		  loop pixels2          /*next pixel*/
	       }
	    }
	 } else {
	    if (x[i]>x[i+1])  {
	       h1=x[i+1];
	       v1=y[i+1];
	       dx=x[i]-h1;
	       dy=y[i]-v1;
	       xs=(dx << 7) /dy;
	       asm {
		  mov AX,[sys]          /*write min&max values in linedata*/
		  mov ES,AX
		  mov DI,[v1]           /*first line to fill*/
		  shl DI,2              /*4 bytes per line*/
		  mov BX,[h1]           /*get start-x for line*/
		  shl BX,7              /* *127 */
		  mov DX,[xs]           /*x-displacement per line*/
		  mov CX,[dy]
	       }
	       pixels3: asm {
		  mov SI,BX             /*get x*/
		  shr SI,7              /*divide by 127*/
		  cmp SI,ES:[DI]        /*smaller than min at this line?*/
		  jae skip3a
		  mov ES:[DI],SI        /*replace min*/
	       }
	       skip3a: asm {
		  cmp SI,ES:[DI+2]      /*greater than max at this line?*/
		  jbe skip3b
		  mov ES:[DI+2],SI      /*replace max*/
	       }
	       skip3b: asm {
		  add DI,4              /*next line*/
		  add BX,DX             /*update x-coord*/
		  loop pixels3          /*next pixel*/
	       }
	    } else {
	       h1=x[i];
	       v1=y[i];
	       dx=x[i+1]-h1;
	       dy=v1-y[i+1];
	       xs=(dx << 7) / dy;
	       asm {
		  mov AX,[sys]          /*write min&max values in linedata*/
		  mov ES,AX
		  mov DI,[v1]           /*first line to fill*/
		  shl DI,2              /*4 bytes per line*/
		  mov BX,[h1]           /*get start-x for line*/
		  shl BX,7              /* *127 */
		  mov DX,[xs]           /*x-displacement per line*/
		  mov CX,[dy]
	       }
	       pixels4: asm {
		  mov SI,BX             /*get x*/
		  shr SI,7              /*divide by 127*/
		  cmp SI,ES:[DI]        /*smaller than min at this line?*/
		  jae skip4a
		  mov ES:[DI],SI        /*replace min*/
	       }
	       skip4a: asm {
		  cmp SI,ES:[DI+2]      /*greater than max at this line?*/
		  jbe skip4b
		  mov ES:[DI+2],SI      /*replace max*/
		}
	       skip4b: asm {
		  sub DI,4              /*next line*/
		  add BX,DX             /*update x-coord*/
		  loop pixels4          /*next pixel*/
	       }
	    }
	 }
      }
   }
   /*determine highest and lowest y-coord*/
   i=0;        /*highest*/
   l=200;      /*lowest*/
   for (a=1;a<4;a++) {
      if (y[a]<l)  l=y[a];
      if (y[a]>i)  i=y[a];
   }
   /*Now draw the horizontal lines really fast using words*/
   asm {
      mov CX,[i]                     /*last line to draw*/
      mov DI,[l]                     /*first line to draw*/
      sub CX,DI                      /*number of lines to draw*/
      mov [loopc],CX
      mov AX,DI
      mov SI,DI                      /*min-max table pointer*/
      shl SI,2
      shl AX,6
      shl DI,8
      add DI,AX                      /*DI=startline *320*/
      mov ES,[segm]
      mov AL,[c]
      mov AH,AL
      push DS
      mov DS,[sys]                   /*min-max table segment*/
   }
   lines: asm {
      mov BX,DS:[SI]                 /*startpos of current line*/
      mov CX,DS:[SI+2]               /*endpos of current line*/
      inc CX
      sub CX,BX                      /*length of current line*/
   }
   drawit: asm {
      mov DX,BX                      /*odd?*/
      and DX,1
      jz  startfast                  /*no:  start drawing words*/
      mov ES:[DI+BX],AL              /*yes: draw the odd pixel*/
      inc BX                         /*now it's even*/
      dec CX                         /*was this the last pixel?*/
      jz  nodraw                     /* quit*/
   }
   startfast:asm {
      mov DX,CX
      shr CX,1                       /*how many words?*/
      jz  lastodd                    /*none*/
   }
   drawword:asm {
      mov ES:[DI+BX],AX
      add BX,2
      loop drawword
   }
   lastodd:asm {
      and DX,1
      jz  nodraw
      mov ES:[DI+BX],AL
   }
   nodraw:asm {
      add SI,4                       /*next min-max line*/
      add DI,320                     /*next screen-line*/
      dec [loopc]
      jnz lines
      pop DS
   }
}
  int i=0;
void main()
{
  asm {
    mov ax,0013h
    int 10h
  }
  linedata=(int*)malloc(200*2+16);
  sys=FP_SEG(linedata);sys++;
  do {
     Polygon(0xa000,rand() % 640 -320,rand() % 400 -200,rand() % 640 -320,rand() % 400 -200,rand() % 640 -320,rand() % 400 -200,rand() % 640 -320,rand() % 400 -200,rand() % 256 );
  } while (i<30000);
  asm {
    mov ax,0003h
    int 10h
  }
}