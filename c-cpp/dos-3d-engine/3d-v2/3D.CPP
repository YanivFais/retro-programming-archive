#define _DEBUG__GRAPH__3D__H
#define WALL    1
#define BLUE1  1
#define GREEN1 2
#define CYAN1  3
#define RED1   4
#define VIOLET1 5
#define BBLUE1 9
#define BRED1   12
#define WHITE1 15
#define NOTHING 0
#define MAX_X 32
#define MAX_Y 20
#define ENTER 28
#define ESC   1
#define LEFT  75
#define RIGHT 77
#define DOWN  80
#define UP    72
#include <conio.h>
#include <graph3d.h>
#include <math.h>
#include <alloc.h>
#include <bios.h>
#include <keyboard.h>
int cos1[1920],sine1[1920];
long invcos[1920],invsin[1920],cos2[1920];
char far screen[201][320];
unsigned char map[MAX_Y][MAX_X];
void * map_ptr = MK_FP(FP_SEG(map),FP_OFF(map));
unsigned char height[14200];
void init(void);
void linecheck(int& ,int&,int,int&,int hey=0);
void full_check(int,int,int);
void VerticalRetrace(void);
void borders(void);
void Bar (int,int,int,int,int ,unsigned);
void DrawLineV(unsigned,unsigned ,unsigned ,unsigned char ,unsigned );
void ceil_floor(char,char,unsigned);
unsigned virt,x3,y3,stat=0,Speed=5;
void main()
{
  int x=160,y=100,ch=0;
  int angle=90;
  init();
  init3d();
  virt = FP_SEG(screen)+1;
//  virt = 0xA000;
  SetMCGA();
  ceil_floor(178,24,virt);
  full_check(x,y,angle);
  Flip(virt,0xA000);
  do {
    if (keyboard.keypressed()) {
      ch = keyboard.scan();
      #pragma warn -pre
      switch (ch) {
	case DOWN  :x-=(Cosinef[angle]*Speed);y-=(Sinef[angle]*Speed); break;
	case UP    :x+=(Cosinef[angle]*Speed);y+=(Sinef[angle]*Speed); break;
	case RIGHT :angle+=5;if(angle>360) angle-=360;break;  // turn left
	case LEFT  :angle-=5;if(angle<0) angle=360+angle;break;  //turn right
	case ENTER :(stat==0) ? (stat = 1) : (stat = 0);break;
	case 76 :angle=angle; break;
      }
      keyboard.clear();
      ceil_floor(178,24,virt);
      if (stat) borders();
      full_check(x,y,angle);
      Flip(virt,0xA000);
    }
  } while (ch!=ESC);
  SetText();
}
void full_check(int x1,int y1,int alpha)
{
  int beta=alpha-30,x2,y2;
  char mod = beta % 3;
  int idx = (beta/3)*16 + mod * 5;
  int Color;
  unsigned long delta,xd,yd;
  for (int i=0;i<320;i++,idx++) {
  if (idx<0) idx+=1920;
    idx%=1920;
    x2 = x1;
    y2 = y1;
    linecheck(x2,y2,idx,Color,stat);
/*    xd=(x2-x1);xd*=xd;xd*=(cos1[idx]);xd/=32767;xd=abs(xd);
    yd=(y2-y1);yd*=yd;yd*=(sine1[idx]);yd/=32767;yd=abs(yd);
    delta=xd+yd;
*/    xd = ((long)(x2-x1)*invcos[idx])>>14;
    yd = ((long)(y2-y1)*invsin[idx])>>14;
    if (xd>yd) delta=yd;else delta=xd;
    delta*=cos2[idx];
    delta>>=20;
    unsigned char Sy=delta;//height[delta];
    if (!stat) DrawLineV(i,Sy,200-Sy,Color,virt);
  }
}
/*void linecheck(int &x1,int &y1,int idx,int &Color,int hey)
{
  if (Color==15) Color--;
  long x2,y2;
  x2=320;
  x2*=cos1[idx];
  x2/=32767;
  x2+=160;
  y2 = 200;
  y2*=sine1[idx];
  y2/=32767;
  y2+=100;
  int sx, sy=1, dx1,dy1,ax1,ay1,d,x11=x1,y11=y1,x22=x2,y22=y2,color=idx%256;
dx1_l:asm {
    push es
    les di,[map_ptr]
    mov si,di
    mov cx,x22
    mov dx,x11
    sub cx,dx
    cmp cx,0
    jl  dx1_blw
    mov sx,1
    shl cx,1
    mov ax1,cx
    jmp dy1_l
  }
dx1_blw:asm {
    neg cx
    shl cx,1
    mov ax1,cx
    mov sx,-1
  }
dy1_l:asm {
    mov ax,y22
    mov bx,y11
    sub ax,bx
    cmp ax,0
    jl  dy1_blw
    mov sy,1
    shl ax,1
    mov ay1,ax
    jmp cmp_ax1_ay1
  }
dy1_blw:asm {
    neg ax
    shl ax,1
    mov ay1,ax
    mov sy,-1
  }
cmp_ax1_ay1:asm {
    cmp ax,cx
    jge y_g_x1
    shr cx,1
    sub ax,cx
    mov d,ax
    mov bx,x11
    mov cx,y11
    jmp while1_loop
  }
y_g_x1:
  asm jmp y_g_x
while1_loop: asm {
    mov di,si
    cmp bx,x22
    je end_wls
    cmp ax,0
    jl d1_l_0
    add cx,sy
    sub ax,ax1
  }
d1_l_0: asm {
    add bx,sx
    add ax,ay1
    mov x11,bx
    mov y11,cx
    push ax
    push bx
    push cx
    xor dx,dx
    mov ax,cx
    mov cx,10
    idiv cx
    mov dx,MAX_X
    mul dx
    add di,ax
    mov ax,bx
    idiv cx
    add di,ax
    xor al,al
    cld
    scasb
    je no_func_rtn
    mov si,di
    dec si
    lodsb
    mov color,ax
    pop cx
    pop bx
    pop ax
    les di,x1
    mov ax,bx
    stosw
    les di,y1
    mov ax,cx
    stosw
    les di,Color
    mov ax,color
    stosb
    pop es
  }
rtn:return;
no_func_rtn:asm {
    push es
    cmp hey,1
    jne no_out1
    mov ax,virt
    mov es,ax
    mov ax,y11
    mov bx,320
    mul bx
    add ax,x11
    mov di,ax
    mov ax,color
    stosb
  }
no_out1: asm {
    pop es
    pop cx
    pop bx
    pop ax
    jmp while1_loop
  }
y_g_x: asm {
    shr ax,1
    sub cx,ax
    mov d,cx
    mov ax,cx
    mov bx,x11
    mov cx,y11
  }
while2_loop: asm {
    mov di,si
    cmp cx,y22
    je end_wls
    cmp ax,0
    jl d2_l_0
    add bx,sx
    sub ax,ay1
  }
d2_l_0: asm {
    add cx,sy
    add ax,ax1
    mov x11,bx
    mov y11,cx
    push ax
    push bx
    push cx
    xor dx,dx
    mov ax,cx
    mov cx,10
    idiv cx
    mov dx,MAX_X
    mul dx
    add di,ax
    mov ax,bx
    idiv cx
    add di,ax
    xor al,al
    cld
    scasb
    jne func_rtn
    push es
    cmp hey,1
    jne no_out2
    mov ax,virt
    mov es,ax
    mov ax,y11
    mov bx,320
    mul bx
    add ax,x11
    mov di,ax
    mov ax,color
    stosb
  }
no_out2: asm {
    pop es
    pop cx
    pop bx
    pop ax
    jmp while2_loop
  }

func_rtn: asm {
    mov si,di
    dec si
    lodsb
    mov color,ax
    pop cx
    pop bx
    pop ax
  }
  end_wls: asm {
    les di,x1
    mov ax,bx
    stosw
    les di,y1
    mov ax,cx
    stosw
    les di,Color
    mov ax,color
    stosb
    pop es
  }
} */
void linecheck(int &x1,int &y1,int idx,int &Color,int hey)
{
  if (Color==15) Color--;
  int sx, sy, dx1,dy1,ax1,ay1,d;
  long x2,y2;
  x2=320;
  x2*=cos1[idx];
  x2/=32767;
  x2+=160;
  y2 = 200;
  y2*=sine1[idx];
  y2/=32767;
  y2+=100;
  dx1 = x2-x1;  ax1 = abs (dx1) << 1; if (dx1<0) sx=-1; else sx=1;
  dy1 = y2-y1;  ay1 = abs (dy1) << 1; if (dy1<0) sy=-1; else sy=1;
  if (ax1>ay1) {
    d=ay1-(ax1 >> 1);
    while (x1!=x2) {
      if (d>=0) { (y1+=sy); (d-=ax1); }
      (x1+=sx);
      (d+=ay1);
      if (map[y1/10][x1/10]!=NOTHING) {
       Color = map[y1/10][x1/10];
       return;
      }
     if (hey) pokeb (virt,y1*320+x1, idx%256);
    }
  }
  else {
    d=ax1-(ay1 >> 1);
    while (y1!=y2) {
      if (d>=0) { (x1+=sx); (d-=ay1); }
      (y1+=sy);
      (d+=ax1);
      if (map[y1/10][x1/10]!=NOTHING) {
       Color = map[y1/10][x1/10];
       return;
      }
      if (hey)  pokeb (virt,y1*320+x1, idx%256);
    }
 }
}
void borders(void)
{
  for (int a=0,y=0;a<MAX_Y;a++,y+=(200/MAX_Y))
    for (int b=0,x=0;b<MAX_X;b++,x+=(320/MAX_X)) {
      if (map[a][b]!=NOTHING) Bar(x,y,x+(320/MAX_X)-1,y+(200/MAX_Y)-1,map[a][b],virt);
    }
}
void init(void)
{
  int i=0;
  double func;
  for (double f=0;f<=360;i++) {
    cos2[i]=((long)(cos(rad(f))*(1L<<14)));
    cos1[i]=cos(rad(f))*32767;
    sine1[i]=sin(rad(f))*32767;
//	  InvSine[i]=((long)(1/sin(theta)*(1L<<FP20)));
    if ((rad(f)!=0)&&(rad(f)!=180)) invsin[i]=((long)(1/sin(rad(f))*(1L<<20)));
    if ((rad(f)!=90)&&(rad(f)!=270)) invcos[i]=((long)(1/cos(rad(f))*(1L<<20)));
/*    func=cos(rad(f));
    if (func!=0) invcos[i]=((long double)1/func)*32767;
    func=sin(rad(f));
    if (func!=0)invsin[i]=((long double)1/func)*32767;*/
    f+=0.1875;
  }
  for (i=0;i<MAX_Y;i++) map[i ][0 ]=BLUE1;
  for (i=0;i<MAX_Y;i++) map[i ][MAX_X-1]=GREEN1;
  for (i=0;i<MAX_X;i++) map[0 ][i ]=CYAN1;
  for (i=0;i<MAX_X;i++) map[MAX_Y-1][i ]=RED1;
  for (i=5;i<15;i++) map[i ][10]=VIOLET1;
  for (i=5;i<15;i++) map[i ][20]=BRED1;
  for (i=10;i<20;i++) map[5][i ]=BBLUE1;
  for (i=10;i<21;i++) map[15][i ]=WHITE1;
  map[5][14]=NOTHING;
  map[5][15]=NOTHING;
  map[5][16]=NOTHING;
  map[15][14]=NOTHING;
  map[15][15]=NOTHING;
  map[15][16]=NOTHING;
  map[9][10]=NOTHING;
  map[10][10]=NOTHING;
  map[11][10]=NOTHING;
  map[9][20]=NOTHING;
  map[10][20]=NOTHING;
  map[11][20]=NOTHING;
  f=10;
  for (i=0;i<14200;i++) {
    height[i] = (int) f;
    f+=((double)100/((double)(i+1)*11.5));
  }
}

void  VerticalRetrace(void)
{
  asm  MOV   DX,3DAh
Wait:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JZ    Wait
	}
Retr:asm  {
	  IN    AL,DX
	  TEST  AL,08h
	  JNZ   Retr
	}
}
void Bar (int x1,int y1,int x2,int y2,int Color,unsigned Where)
{
  for (;y1<=y2;y1++)
    Line(x1,y1,x2,y1,Color,Where);
}
void DrawLineV(unsigned X1,unsigned Y1,unsigned Y2,unsigned char C,unsigned scr_seg)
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
	cmp bx,200
	jl  Label2
	mov bx,200
       }
Label2: asm {
	cmp dx,200
	jl Label3
	mov dx,200
       }
Label3: asm {
	mov di,bx
	shl di,1
	shl di,1
	add di,bx
	mov cl,6
	shl di,cl
	add di,ax
	mov cx,scr_seg
	mov es,cx
	mov cx,dx
	sub cx,bx
	inc cx
	mov al,C
	mov bx,0x13f
      }
Label4: asm {
	stosb
	add di,bx
	loop Label4
     }
}
void ceil_floor(char ceil,char floor,unsigned Where)
{
  asm {
    push    es
    mov     cx, 16000
    mov     es, [Where]
    xor     di, di
    mov     al, [ceil]
    mov     ah, al
    rep     stosw
    mov     cx, 16000
    mov     al, [floor]
    mov     ah, al
    rep     stosw
    pop     es
  }
}
