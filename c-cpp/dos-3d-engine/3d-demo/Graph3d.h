# ifndef ___GRAPH_H
# define ___GRAPH_H
  #include <dos.h>		   // geninterrupt()
  #include <math.h>                       // abs() cos() sin()
  #include <io.h>                       // handles.
  #include <fcntl.h>                       // O_XXXXX
  #include <string.h>                       // str???
  #include <stdlib.h>
  #if !defined(PI)
    #define PI 3.1415927
  #endif

  #if !defined(VGA)
    #define VGA 0xA000
  #endif
  #if !defined (__cplusplus)
    #error IT'S TIME TO USE C++
  #endif
//TYPES & classes
  typedef unsigned char byte;
  typedef unsigned int  word;
struct POINT2D {
  int x,y;
};
struct POINT3D {
  int x,y,z;
};
class OBJECT_3D;
class WORLD;
class WORLD_3D;
typedef struct
  {
    unsigned points[4],type,color;
  } FACE;
typedef struct
  {
    OBJECT_3D * Object3D;
  } PtrObject3D;
//                     //
// FUNCTION PROTOTYPES //
//                     //
  // MODE SETTING FUNCTIONS
  void  SetMCGA     ();
  void  SetText     ();
  // PALLETTE FUNCTIONS
  void  Pal         (byte Col, byte  R, byte  G, byte  B);
  void  GetPal      (byte Col, byte &R, byte &G, byte &B);
  // MATH-LIKE FUNCTIONS
  float rad         (float theta);
  int   sgn         (int a);
  int   inv_sin(float sinos);
  int   inv_cos(float cosinos);
  // DRAWING FUNCTIONS
  void  Putpixel    (word X, word Y, byte Col, word Where);
  void  Line        (int a, int b, int c, int  d, int col, word Where);
  void  fillpoly (POINT2D *vertexlist, int numvertex,unsigned char color,unsigned where);
  void  horizontal_line (int X1,int X2, int Y1,unsigned char color,unsigned Where);
  void initfnt(void);
  void PrintStr(unsigned int X,unsigned int Y,char *S,unsigned char Col1,unsigned char Col2,unsigned WHERE);
  void PrintStr(POINT3D coord,char *S,unsigned char Col1,unsigned char Col2,unsigned WHERE);
  unsigned int fontlength(char *S);
  // VIDEO MEMORY FUNCTIONS
  void  Cls         (byte Col, word Where);
  void  Flip        (word source, word dest);
  // 3D FUNCTIONS
  void init3d(void);
  void rotate_points3d(int Xan,int Yan,int Zan,POINT3D * in,POINT3D*out,unsigned number);
  void p3d2screen(POINT3D in,int&x,int&y);
  void set_points3d(int Xan,int Yan,int Zan,POINT3D * in,POINT3D * out,unsigned number,int Xfs,int Yfs,int Zfs);
  //GLOBALS (DATA)
  int Cosine[361],Sine[361]; //sine & cosine lookup tables (faster)
  float Cosinef[361],Sinef[361]; //sine & cosine lookup tables (faster)
  int Xoff,Yoff,Zoff;  // Viewing point
  int Xdeg,Ydeg; //viewer looking degrees (simulates head) x-left/right y-up/down
  int startx[200],endx[200];  // polygon start point and end point for each y..
  void * FontPtr; // pointer to font
  int fntinited=0; //is the font inited
//-----------------------------3D        FUNCTIONS-------------------------//

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// init3d() - initilize the 3d system (sine & cosine tables)                //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////
void init3d(void)
{
  unsigned i;
  for (i=0;i<361;i++) {
	Cosinef[i]  = cos(rad(i));
	Sinef[i]  = sin(rad(i));
  }
}
void init3dasm(void)
{
  unsigned i;
  for (i=0;i<361;i++) {
      Cosine[i]  = cos(rad(i))*128;
	Sine[i]  = sin(rad(i))*128;
  }
}
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// rotate_points3d() - rotate number of point3Ds from in to out by Xan,Yan,Zan deg //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void rotate_points3d(int Xan,int Yan,int Zan,POINT3D * in,POINT3D*out,unsigned number)
{
  int I;
  float X,Y,Z,Xt,Yt,Zt,T;
  for (I=0; I<number; I++) {
    X  = in[I].x;
    Y  = in[I].y;
    Z  = in[I].z;
    Yt = Y*Cosinef[Xan] - Z*Sinef[Xan];
    Zt = Y*Sinef[Xan] + Z*Cosinef[Xan];
    Y = Yt;
    Z = Zt;
//  Next, rotate on the Y axis
    Xt  = X*Cosinef[Yan] - Z*Sinef[Yan];
    Zt  = X*Sinef[Yan] + Z*Cosinef[Yan];
    X   = Xt;
    Z   = Zt;
//  And finally, the Z axis
    Xt  = X*Cosinef[Zan] - Y*Sinef[Zan];
    Yt  = X*Sinef[Zan] + Y*Cosinef[Zan];
    X   = Xt;
    Y   = Yt;
    out[I].x=X;
    out[I].y=Y;
    out[I].z=Z;
  }
}
// ratate_points3dasm - faster in assembly (not completed)
/*void rotate_points3dasm(int Xan,int Yan,int Zan,POINT3D * in,POINT3D*out,unsigned number)
{
  #pragma warn -par
  #pragma warn -aus
  int I;
  long X,Y,Z,Xt,Yt,Zt,T;
  int  XX,YY,ZZ;
  unsigned Xsg=FP_SEG(&X),Ysg=FP_SEG(&Y),Zsg=FP_SEG(&Z),Xtsg=FP_SEG(&Xt),Ytsg=FP_SEG(&Yt),Ztsg=FP_SEG(&Zt),Tsg=FP_SEG(&T);
  unsigned Xof=FP_OFF(&X),Yof=FP_OFF(&Y),Zof=FP_OFF(&Z),Xtof=FP_OFF(&Xt),Ytof=FP_OFF(&Yt),Ztof=FP_OFF(&Zt),Tof=FP_OFF(&T);
  for (I=0; I<number; I++) {
    X = XX = in[I].x;
    Y = YY = in[I].y;
    Z = ZZ = in[I].z;
    asm {
      mov ax,[Ytsg]
      mov es,ax
      mov di,[Ytof]
      mov cx,[Xan]
      add cx,cx
      mov si,cx
      mov ax,[Cosine+si]
      mov bx,[YY]
      imul bx // ax:dx=Y*Cosine[Xan]
      stosw
      mov ax,dx
      stosw  // Yt=Y*Cosine[Xan]

      mov ax,[Tsg]
      mov es,ax
      mov di,[Tof]
      mov ax,[Sine+si] // si=(cx=Xan)*2
      mov bx,[ZZ]
      imul bx // ax:dx=Z*Sine[Xan]
      stosw
      mov ax,dx
      stosw  // T=Z*Sine[Xan]
    }
    Yt-=T;
    asm {
      mov ax,[Ztsg]
      mov es,ax
      mov di,[Ztof]
      mov ax,[Sine+si]  //si = (cx=Xan)*2
      mov bx,[YY]  //
      imul bx // ax:dx=Y*Sine[Xan]
      stosw
      mov ax,dx
      stosw  // Yt=Y*Sine[Xan]

      mov ax,[Tsg]
      mov es,ax
      mov di,[Tof]
      mov ax,[Cosine+si] // si=(cx=Xan)*2
      mov bx,[ZZ]
      imul bx // ax:dx=Z*Cosine[Xan]
      stosw
      mov ax,dx
      stosw  // T=Z*Cosine[Xan]
    }
    Zt+=T;
    Yt>>=7; //divide by 128
    Zt>>=7; //divide by 128
    Y = Yt; // not now...
    Z = Zt; //not now..
//  Next, rotate on the Y axis
    asm {
      mov ax,[Xtsg]
      mov es,ax
      mov di,[Xtof]
      mov cx,[Yan]
      add cx,cx
      mov si,cx
      mov ax,[Cosine+si]
      mov bx,[XX]
      imul bx // ax:dx=X*Cosine[Yan]
      stosw
      mov ax,dx
      stosw  // Xt=X*Cosine[Yan]

      mov ax,[Tsg]
      mov es,ax
      mov di,[Tof]
      mov ax,[Sine+si] // si=(cx=Yan)*2
      mov bx,[ZZ]
      imul bx // ax:dx=Z*Sine[Yan]
      stosw
      mov ax,dx
      stosw  // T=Z*Sine[Yan]
    }
    Xt-=T;
    asm {
      mov ax,[Ztsg]
      mov es,ax
      mov di,[Ztof]
      mov ax,[Sine+si]  //si = (cx=Yan)*2
      mov bx,[XX]  //
      imul bx // ax:dx=X*Sine[Yan]
      stosw
      mov ax,dx
      stosw  // Zt=X*Sine[Yan]

      mov ax,[Tsg]
      mov es,ax
      mov di,[Tof]
      mov ax,[Cosine+si] // si=(cx=Xan)*2
      mov bx,[ZZ]
      imul bx // ax:dx=Z*Cosine[Yan]
      stosw
      mov ax,dx
      stosw  // T=Z*Cosine[Yan]
    }
    Zt+=T;
    Xt>>=7;
    Zt>>=7;
    X = Xt; // not now...
    Z = Zt; //not now..
//  And finally, the Z axis
    asm {
      mov ax,[Xtsg]
      mov es,ax
      mov di,[Xtof]
      mov cx,[Zan]
      add cx,cx
      mov si,cx
      mov ax,[Cosine+si]
      mov bx,[XX]
      imul bx // ax:dx=X*Cosine[Zan]
      stosw
      mov ax,dx
      stosw  // Xt=X*Cosine[Zan]

      mov ax,[Tsg]
      mov es,ax
      mov di,[Tof]
      mov ax,[Sine+si] // si=(cx=Zan)*2
      mov bx,[YY]
      imul bx // ax:dx=Y*Sine[Zan]
      stosw
      mov ax,dx
      stosw  // T=Y*Sine[Zan]
    }
    Xt-=T;
    asm {
      mov ax,[Ytsg]
      mov es,ax
      mov di,[Ytof]
      mov ax,[Sine+si]  //si = (cx=Zan)*2
      mov bx,[XX]  //
      imul bx // ax:dx=X*Sine[Zan]
      stosw
      mov ax,dx
      stosw  // Yt=X*Sine[Zan]

      mov ax,[Tsg]
      mov es,ax
      mov di,[Tof]
      mov ax,[Cosine+si] // si=(cx=Zan)*2
      mov bx,[YY]
      imul bx // ax:dx=Y*Cosine[Zan]
      stosw
      mov ax,dx
      stosw  // T=Y*Cosine[Zan]
    }
    Xt+=T;
    Xt>>=7;
    Yt>>=7;
    X = Xt; // not now...
    Y = Yt; //not now..
    out[I].x=X;
    out[I].y=Y;
    out[I].z=Z;
  }
} */
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// p3d2screen() - takes a 3d poinr & translate it to screen format (x,y) //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////
void p3d2screen(POINT3D in,int&x,int&y)
{
   int temp = in.z + Zoff;
   if (temp==0) return;
   x   = ((256*in.x) / temp) + Xoff;
   y   = ((256*in.y) / temp) + Yoff;
}
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// set_POINT3D() -                                                         //
// rotates number of POINT3D from in to out by Xan,Yan,Zan and             //
// translate them to screen format (the object is in Xfs,Yfs,Zfs)          //
// (faster than using 2 functions)                                         //
/////////////////////////////////////////////////////////////////////////////
void set_points3d(int Xan,int Yan,int Zan,POINT3D * in,POINT3D * out,unsigned number,int Xfs,int Yfs,int Zfs)
{
  rotate_points3d(Xan,Yan,Zan,in,out,number);
  int X,Y;
  float Temp;
  unsigned long XX,YY,XXpYY;
  for (int i=0;i<number;i++) {
/*    X = (out[i].x - Xoff);  // (x-Xoff)
    Y = (out[i].z - Zoff);  // (y-Yoff)
//    Y = (Zoff - out[i].z);  // (y-Yoff)
    XX = ((unsigned long)X*X); YY= ((unsigned long)Y*Y); XXpYY = XX+YY;
    Temp = sqrt(XXpYY);  // d = square root ( (x1-x2)ý+(y1-y1)ý )
    if (Temp==0) Temp=0.1;
    float sinos = ((float)Y/Temp);
    int Alpha;
    if ((Y<0)&&(X>0)) Alpha=inv_sin(-sinos);
    if ((Y<0)&&(X<0)) Alpha=180-inv_sin(-sinos);
    if ((Y>0)&&(X<0)) Alpha=180+inv_sin(sinos);
    if ((Y>0)&&(X>0)) Alpha=360-inv_sin(sinos);
    Alpha-=Xdeg;
    if (Alpha<0) Alpha=360+Alpha;
    if (Alpha>360) Alpha=Alpha-360;
    out[i].x = (Cosinef[Alpha]*Temp) + Xoff;
    out[i].z = (  Sinef[Alpha]*Temp) + Zoff;
    /*
    X = (out[i].x - Xoff);  // (x-Xoff)
    Y = (out[i].z - Zoff);  // (y-Yoff)
    XX = ((unsigned long)X*X); YY= ((unsigned long)Y*Y); XXpYY = XX+YY;
    Temp = sqrt(XXpYY);  // d = square root ( (x1-x2)ý+(y1-y1)ý )
    if (Temp==0) Temp=0.1;
    float sinos = ((float)Y/Temp);
    int Alpha;
    if ((Y<0)&&(X>0)) Alpha=inv_sin(-sinos);
    if ((Y<0)&&(X<0)) Alpha=180-inv_sin(-sinos);
    if ((Y>0)&&(X<0)) Alpha=180+inv_sin(sinos);
    if ((Y>0)&&(X>0)) Alpha=360-inv_sin(sinos);
    Alpha-=Ydeg;
    if (Alpha<0) Alpha=360+Alpha;
    if (Alpha>360) Alpha=Alpha-360;
    out[i].x = (Cosinef[Alpha]*Temp) + Xoff;
    out[i].z = -(  Sinef[Alpha]*Temp) + Zoff;
      */
    int temp = out[i].z + (Zoff -Zfs);
    if (temp==0) return;
    out[i].x   = ((256*out[i].x) / temp) + (Xoff -Xfs);
    out[i].y   = ((256*out[i].y) / temp) + (Yoff -Yfs);
    out[i].z += (Zoff-Zfs);
  }
}
//--------------------------MODE SETTING FUNCTIONS-------------------------//

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// SetMCGA() - This function gets you into 320x200x256 mode.               //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void SetMCGA() {
  _AX = 0x0013;
  geninterrupt (0x10);
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// SetText() - This function gets you into text mode.                      //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void SetText() {
  _AX = 0x0003;
  geninterrupt (0x10);
}


//----------------------------PALLETTE FUNCTIONS---------------------------//

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// Pal() - This sets the Red, Green, and Blue values of a certain color.   //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void Pal (byte Col, byte  R, byte  G, byte  B) {
  asm {
    mov     dx, 0x3C8    // load DX with 3C8 (write pallette function)
    mov     al, [Col]    // move color to AL
    out     dx, al       // write DX to the VGA (tell VGA that we want to
			 //   work with the color in AL
    inc     dx           // load DX with 3C9 (write RGB colors)
    mov     al, [R]      // move Red   to AL
    out     dx, al       // write DX to VGA (tell VGA that we want to use
			 //   the Red value in AL
    mov     al, [G]      // move Green to AL
    out     dx, al       // write DX to VGA
    mov     al, [B]      // move Blue  to AL
    out     dx, al       // write DX to VGA
  }
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// GetPal() - This reads the values of the Red, Green, and Blue values of  //
//            a certain color.  This function uses pass-by-reference.      //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void GetPal (byte Col, byte &R, byte &G, byte &B) {

  byte rr,gg,bb;

  asm {
    mov     dx, 0x03C7   // load DX with 3C7 (read pallette function)
    mov     al, [Col]    // move color to AL
    out     dx, al       // write DX to the VGA (tell VGA that we want to
			 //   work with the color in AL
    add     dx, 2        // load DX with 3C9 (read RGB colors)
    in      al, dx       // read Red   to AL
    mov     [rr],al      // copy AL to rr
    in      al, dx       // read Green to AL
    mov     [gg],al      // copy AL to gg
    in      al, dx       // read Blue  to AL
    mov     [bb],al      // copy AL to bb
  }

  R = rr;
  G = gg;
  B = bb;

}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// loadpal() - This reads the values of the Red, Green, and Blue values of  //
//            a certain color from a file of 256*3 bytes...                //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void loadpal (char * fname)
{
  int f = open(fname,O_RDONLY|O_BINARY);
  byte r,g,b;
  for (int i=0;i<256;i++) {
    read(f,&r,1);read(f,&g,1);read(f,&b,1);
    Pal(i,r,g,b);
  }
}


//----------------------------MATH-LIKE FUNCTIONS--------------------------//

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// rad() - This calculates the degrees of an angle.                        //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

float rad(float theta) {
  return ((theta * PI)/180);
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// sgn() - This checks the sign of an integer and returns a 1, -1, or 0.   //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

int sgn (int a) {

  if (a > 0)  return +1;
  if (a < 0)  return -1;
  return 0;
}
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// inv_sin() - return angle (degrees) from a given sinos                   //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

int inv_sin(float sinos)
{
  int i,a=0,top=90,down=0;
  if (sinos<0) {
    top=270; down=180;
    for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
       if (Sinef[i]<sinos) top=i+1;
       if (Sinef[i]>sinos) down=i+1;
       if (Sinef[i]==sinos) return i;
    }
  }
  else {
    for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
      if (Sinef[i]>sinos) top=i+1;
      if (Sinef[i]<sinos) down=i+1;
      if (Sinef[i]==sinos) return i;
    }
  }
  return i;
}
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// inv_cos() - return angle (degrees) from a given cosinos                 //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

int inv_cos(float cosinos)
{
  int i,a=0,top=90,down=0;
  if (cosinos<0) {
    top=180; down=90;
    for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
       if (Cosinef[i]>cosinos) top=i+1;
       if (Cosinef[i]<cosinos) down=i+1;
       if (Cosinef[i]==cosinos) return i;
    }
  }
  else {
    for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
      if (Cosinef[i]<cosinos) top=i+1;
      if (Cosinef[i]>cosinos) down=i+1;
      if (Cosinef[i]==cosinos) return i;
    }
  }
  return i;
}

//-----------------------------DRAWING FUNCTIONS---------------------------//

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// Putpixel() - This puts a pixel on the screen by writing directly to     //
//              memory.                                                    //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void Putpixel (word X, word Y, byte Col, word Where) {
  asm {
    push    ds           // save DS
    push    es           // save ES
    mov     ax, [Where]  // move segment of Where to AX
    mov     es, ax       // set ES to segment of Where
    mov     bx, [X]      // set BX to X
    mov     dx, [Y]      // set DX to Y
    push    bx           // save BX (our X value)
    mov     bx, dx       // now BX and DX are equal to Y
    mov     dh, dl       // copy DL to DH (multiply Y by 256)
    xor     dl, dl       // zero out DL
    shl     bx, 6        // shift BX left 6 places (multiply Y by 64).
    add     dx, bx       // add BX to DX (Y*64 + Y*256 = Y*320)
    pop     bx           // restore BX (X coordinate)
    add     bx, dx       // add BX to DX (Y*320 + X).  this gives you
			 //   the offset in memory you want
    mov     di, bx       // move the offset to DI
    xor     al, al       // zero out AL
    mov     ah, [Col]    // move value of Col into AH
    mov     es:[di], ah  // move Col to the offset in memory (DI)
    pop     es           // restore ES
    pop     ds           // restore DS
  }
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// Line() - This draws a line from a,b to c,d of color col on screne Where //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void Line(int a, int b, int c, int d, int col, word Where) {

  int i,u,s,v,d1x,d1y,d2x,d2y,m,n;

  u   = c-a;      // x2-x1
  v   = d-b;      // y2-y1
  d1x = sgn(u);   // d1x is the sign of u (x2-x1) (VALUE -1,0,1)
  d1y = sgn(v);   // d1y is the sign of v (y2-y1) (VALUE -1,0,1)
  d2x = sgn(u);   // d2x is the sign of u (x2-x1) (VALUE -1,0,1)
  d2y = 0;
  m   = abs(u);   // m is the distance between x1 and x2
  n   = abs(v);   // n is the distance between y1 and y2

  if (m<=n) {     // if the x distance is greater than the y distance
    d2x = 0;
    d2y = sgn(v); // d2y is the sign of v (x2-x1) (VALUE -1,0,1)
    m   = abs(v); // m is the distance between y1 and y2
    n   = abs(u); // n is the distance between x1 and x2
  }

  s = m / 2; // s is the m distance (either x or y) divided by 2

  for (i=0;i<m+1;i++) { // repeat this loop until it
                 // is = to m (y or x distance)
    Putpixel(a,b,col,Where); // plot a pixel at the original x1, y1
    s += n;                  // add n (dis of x or y) to s (dis of x of y)
    if (s >= m) {            // if s is >= m (distance between y1 and y2)
      s -= m;
      a += d1x;
      b += d1y;
    }
    else {
      a += d2x;
      b += d2y;
    }
  }

}
/*
   horizontal_line() - line from x1,y1 to x2,y1
*/
void horizontal_line (int X1,int X2, int Y1,unsigned char color,unsigned Where)
{
  asm {
    mov dx,[X1]
    mov cx,[X2]
    cmp dx,cx
    jng  X1_g_X2  // X1<=X2
    mov bx,cx
    mov cx,dx
    mov dx,bx
  }
  X1_g_X2: asm {
    cmp dx,0
    jnl  X1_l_0  //X1>=0
    mov dx,0
    jmp X1_g_319  //he's 0 now
  }
  X1_l_0:asm {
    cmp dx,319
    jng  X1_g_319  // X1<=319
    mov dx,319
  }
  X1_g_319:asm {
    cmp cx,0
    jnl  X2_l_0  //X2>=0
    mov cx,0
    jmp X2_g_319  //he's 0 now
  }
  X2_l_0:asm {
    cmp cx,319
    jng  X2_g_319  // X2<=319
    mov cx,319
  }
  X2_g_319:asm {
    mov bx,[Y1]
    cmp bx,0
    jnl Y1_l_0 //Y1>=0
  }
  return;
  Y1_l_0:asm {
    cmp bx,199
    jng  Y1_g_199
   }
  return;
  Y1_g_199: asm {
    push es
    mov ax,Where
    mov es,ax
    cld
    mov  ax,bx //Y1
    mov  di,320
    mov  bx,dx //dx destroyed after mul
    mul  di
    mov  di,bx //X1
    add  di,ax

    sub  cx,bx  //sub cx=X2,X1
    inc  cx
    mov  al,color
    rep  stosb
    pop  es
   }
}

void polyline (int x1, int y1, int x2, int y2)
/* Calculates the coordinates of a line given two
   vertices (x1,y1) an (x2,y2).

   We will use fixed point math to speed things up.
   The x coordinate is multiplied by 256 and for each row,
   a constant m is added to x.  This is a simplified version
   of a line algorithm because we only have to store 1 x coordinate
   for every y coordinate.

*/
{
 int tmp,y;
 long x,m;

 if (y2 != y1)      /* This isn't a horizontal line */
 {
   if (y2 < y1)    /* Make sure y2 is greater than y1 */
   {
    tmp = y1;      /* Swap the y coordinate */
    y1 = y2;
    y2 = tmp;

    tmp = x1;      /* Swap the corresponding x coordinates */
    x1 = x2;
    x2 = tmp;
   }

 x = (long)x1<<8;  /* Multiply be 256 */

 m = ((long)(x2 - x1)<<8) / ((long)(y2 - y1));
 /* m is the fractional amount to add to the x coordinate every row.
    m is equal to (delta x) / (delta y).  In other words, the x coordinate
    has to change by (x2 - x1) columns in (y2 - y1) rows. */

 x += m; /* We ALWAYS skip the first point in every line. This is done */
 y1++; /* because we do not want to store the point where two lines
	  meet, twice.  This would result in a single point being drawn. */

 for (y = y1; y <= y2; y++) /* Go through each row */
  {
   if ((y >= 0) & (y < 200)) /* If the coordinate is on the screen */
    if (startx[y] == -16000) /* Store the first coordinate */
      startx[y] = x>>8;
    else
      endx[y] = x>>8;        /* Store the last coordinate */
   x += m;		     /* Add our constant to x */
   }
 }
}



void fillpoly (POINT2D *vertexlist, int numvertex,unsigned char color,unsigned where)
/* Draws a filled polygon given an array of vertices. */
{
int i;
POINT2D *curpt,*nextpt;
  /* Two POINT2Ders to a vertex. These are used to connect to vertices
     together in when calling the polyline routine. */

 curpt = vertexlist;      /* Set to the first vertex in the array */
 nextpt = vertexlist + 1; /* and to the second vertex */
 int * o = startx;
 asm {
   les di,[o]
   mov cx,200
   mov ax,-16000  //impossible values
   rep stosw
 }
 o = &(endx[0]);
 asm {
   les di,[o]
   mov cx,200
   mov ax,-16000  //impossible values
   rep stosw
 }
 for (i = 1; i < numvertex; i++)
  {
   polyline (curpt->x, curpt->y, nextpt->x, nextpt->y);
   /* Calculate the edge of this line. */

   curpt += 1;  /* Go to the next line */
   nextpt += 1;
  }

  nextpt = vertexlist;  /* Now close the polygon by doing a line between
			   the first and last vertex. */
  polyline (curpt->x, curpt->y, nextpt->x, nextpt->y);

  for (i = 0; i < 200; i++)   /* Now draw the horizontal line list */
    if (startx[i] != -16000)  /* Indicates there is a line on this row */
    {
     if (endx[i] == -16000)
	 endx[i] = startx[i]; /* In case there was only one
				 POINT2D found on this row */
       horizontal_line (startx[i], endx[i], i,color,where);
       /* Draw a line between the two x coordinates, on the row i. */
    }
}
// initilize font
void initfnt(void)
{
  FontPtr=(unsigned char *)malloc(546);
  #if defined(__PITOAH)
    int f = open("Rage.Fnt",O_BINARY|O_RDONLY);
  #endif
  #if !defined(__PITOAH)
    int f = open("Rage.Fnt",O_BINARY|O_RDONLY);
  #endif
  read(f,(unsigned char *)FontPtr, 546);
  close(f);
  fntinited=1;
}

// prints s on location X,Y with col1 & col2 video segment WHERE
void PrintStr(unsigned int X,unsigned int Y,char *S,unsigned char Col1,unsigned char Col2,unsigned WHERE)
{
  if (fntinited==0)
  {
    initfnt();
    fntinited=1;
  }
  unsigned int  Index,FontSeg=FP_SEG(FontPtr),FontOfs=FP_OFF(FontPtr);
  unsigned char Line,LineMax, Bit, T, W, Z;
  for (Index=0;Index<strlen(S);Index++)
  {
    LineMax = peekb(FontSeg,FontOfs+((S[Index]-32)*6))-1;
    for (Line=0;Line<=LineMax;Line++)
    {
      T = peekb(FontSeg,FontOfs+((S[Index]-32)*6)+Line+1);
      W = 1;
      for (Z = 0;Z<=6;Z++)
      {
	if ((T & W)== W)
	     {
	       Putpixel(X+Line,Y+Z,Col1,WHERE);
	       Putpixel(X+Line+1,Y+Z+1,Col2,WHERE);
	     }
	W<<=1;
      }
    }
    X+=peekb(FontSeg,FontOfs+((S[Index]-32)*6))+1;
  }
  free(S);
}
// prints s on location X,Y,Z with col1 & col2 video segment WHERE
void PrintStr(POINT3D coord,char *S,unsigned char Col1,unsigned char Col2,unsigned WHERE)
{
  if (fntinited==0)
  {
    initfnt();
    fntinited=1;
  }
  unsigned int  Index,FontSeg=FP_SEG(FontPtr),FontOfs=FP_OFF(FontPtr);
  int X,Y;
  unsigned char Line,LineMax, Bit, T, W, Z;
  p3d2screen(coord,X,Y);
  for (Index=0;Index<strlen(S);Index++)
  {
    LineMax = peekb(FontSeg,FontOfs+((S[Index]-32)*6))-1;
    for (Line=0;Line<=LineMax;Line++)
    {
      T = peekb(FontSeg,FontOfs+((S[Index]-32)*6)+Line+1);
      W = 1;
      for (Z = 0;Z<=6;Z++)
      {
	if ((T & W)== W)
	     {
	       Putpixel(X+Line,Y+Z,Col1,WHERE);
	       Putpixel(X+Line+1,Y+Z+1,Col2,WHERE);
	     }
	W<<=1;
      }
    }
    X+=peekb(FontSeg,FontOfs+((S[Index]-32)*6))+1;
  }
  free(S);
}
// the font length (x) of string
unsigned int fontlength(char *S)
{
  unsigned int Len, X;
  unsigned char *memptr;
  Len = 0;
  for (X = 1;X<strlen(S);X++) {
    memptr=(unsigned char *)MK_FP(FP_SEG(FontPtr),FP_OFF(FontPtr)+((S[X]-32)*6)+1);
    *memptr+=Len;
  }
  return  Len;
}
//--------------------------VIDEO MEMORY FUNCTIONS-------------------------//

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// Cls() - This clears the screen at location Where to color Col           //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void Cls(byte Col, word Where) {
  asm {
    push    es           // save ES
    mov     cx, 32000    // this is our loop counter.  we want to clear
			 //   64000 bytes of memory, so why do we use 32000?
                         //   1 word = 2 bytes, and we are moving a word at
			 //   a time
    mov     es, [Where]  // move address in Where to ES
    xor     di, di       // zero out DI
    mov     al, [Col]    // move color to AL
    mov     ah, al       // move color to AH (Remember, will be moving
                         //   a WORDS, so we need two copies
    rep     stosw        // copy AX to Where and drecrement CX by 1
                         //   until CX equals 0
    pop     es           // restore ES
  }
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// Flip() - This copies the entire screen at "source" to destination.      //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void Flip(word source, word dest) {
  asm {
    push    ds           // save DS
    mov     ax, [dest]   // copy segment of destination to AX
    mov     es, ax       // set ES to POINT2D to destination
    mov     ax, [source] // copy segment of source to AX
    mov     ds, ax       // set DS to POINT2D to source
    xor     si, si       // zero out SI
    xor     di, di       // zero out DI
    mov     cx, 32000    // set our counter to 32000
    rep     movsw        // move source to destination by words.  decrement
			 //   CX by 1 each time until CX is 0
    pop     ds           // restore DS
  }
}
// now all classes defenitions
#if !defined (_DEBUG__GRAPH__3D__H)
#include "world_3d.h"
#include "world.h"
#include "object3d.h"
#endif

# endif