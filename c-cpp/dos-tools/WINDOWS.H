#include <mouse1.h>
#include <alloc.h>
#include <string.h>

#define UL  218            /* Graphics characters for single-  */
#define UR  191            /* line box                         */
#define LL  192
#define LR  217
#define VB  179
#define HB  196

#define DUL  201           /* Double-line box                  */
#define DUR  187
#define DLL  200
#define DLR  188
#define DVB  186
#define DHB  205

#define SPACE         32

#define FBLACK       0      /* Foreground colors             */
#define FBLUE        1
#define FGREEN       2
#define FCYAN        3
#define FRED         4
#define FMAGENTA     5
#define FBROWN       6
#define FWHITE       7
#define FGRAY        8
#define FLBLUE       9
#define FLGREEN     10
#define FLCYAN      11
#define FLRED       12
#define FLMAGENTA   13
#define FYELLOW     14
#define FLWHITE     15

#define BBLACK         0     /* Background colors (values shifted) */
#define BBLUE         16
#define BGREEN        32
#define BCYAN         48
#define BRED          64
#define BMAGENTA      80
#define BBROWN        96
#define BWHITE       112

#define B00000        0
#define B00001        1
#define B00010        2
#define B00011        3
#define B00100        4
#define B00101        5
#define B00110        6
#define B00111        7
#define B01000        8
#define B01001        9
#define B01010        10
#define B01011        11
#define B01100        12
#define B01101        13
#define B01110        14
#define B01111        15
#define B10000        16
#define B10001        17
#define B10010        18
#define B10011        19
#define B10100        20
#define B10101        21
#define B10110        22
#define B10111        23
#define B11000        24
#define B11001        25
#define B11010        26
#define B11011        27
#define B11100        28
#define B11101        29
#define B11110        30
#define B11111        31

class WINDOW
{
   unsigned char x1,/*top-left x*/
		 y1,/*top-left y*/
		 x2,/*bottom-right x */
		 y2,/*bottom-right y*/
		 tfcolor,/*title foreground color*/
		 tbcolor,/*title background color*/
		 bfcolor,/*border foreground color*/
		 bbcolor,/*border background color*/
		 style,/*style of border*/
		 X,/*location of top-left text (x) */
		 Y,/*location of top-left text (y) */
		 chattr,/*attribuation char (containing foreground & background colors for text to be written)*/
		 nx1,/*normal x1(not at minimize or maximize)*/
		 ny1,/*normal y1(not at minimize or maximize)*/
		 nx2,/*normal x2(not at minimize or maximize)*/
		 ny2;/*normal y2(not at minimize or maximize)*/

   char *title; /*the window title*/
   unsigned int  far *before /*the chars that were before */
		,far *now /*the current window text (xmax on ymax)*/
		,fillchar/*the char used to fill empty spaces*/
		,xmax /*maximum x in one line*/
		,ymax;/*maximum lines*/

   char status; /*status of this window*/
   void gotoXY(unsigned int,unsigned int); /*sets the upper-left text to given x,y*/
   void move(unsigned char,unsigned char); /*moves the window to x,y*/
   void resize(int,int,int,int); /*sets new x1,y1,x2,y2 and replaces the window*/
   void move(int); /*moves the window (int is distance between point and x1 (moves border))*/
   void resize(void); /*resizes using border only*/
   unsigned char info; /*info of window-shadow,maximize etc.*/
  public:
   WINDOW();
   ~WINDOW();
   int  go(unsigned int,unsigned char,unsigned char); /*main!!,(x,y,buttons)-return-status */
   void close(void); /*terminates the window (can't be used again before WINDOW() )*/
   void show(void);/*shows the window*/
   void hide(void); /*hides the window*/
   void set_info(unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,char *,unsigned char,unsigned char,unsigned int);/*sets info of window*/
   void operator () (unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,char *,unsigned char,unsigned char,unsigned int); /*inititilize function*/
   void fcolor(unsigned char color) {chattr=(chattr%16)+color;};/*sets foreground color for new text*/
   void bcolor(unsigned char color) {chattr=(chattr/16)+color;};/*sets background color for new text*/
   void cls(void); /*clears text with no color*/
   void cls(unsigned int); /*clears text with given color*/
   void write(unsigned int,unsigned int,char*); /*writes in given x,y*/
   void write(unsigned int,unsigned int,unsigned char,unsigned char,char*); /*writes on given x,y using given foreground and background colors*/
   void setmax(unsigned int,unsigned int); /*sets the text maximum sizes (yet written correctly)*/
   void config(char); /*sets info (binary use!!)*/
};

WINDOW::WINDOW()
{
  status = -3;
  X = 0 ;     /*The constructor*/
  Y = 0 ;
  set_info(0,0,0,0,0,0,0,0,0,"",0,0,0);
}

WINDOW::~WINDOW()
{
  close(); /*The destructor*/
}

void WINDOW::show(void)
/*shows the window*/
{
   if ((status==0)||(status==1)) return;
   if (status==-1) status=1;
   mouse_cursor_off();
   if (x2>80) {
     x1-=x2-80;
     x2=80;
   }
   if (y2>25) {
     y1-=y2-25;
     y2=25;
   }
   signed   int len;
   unsigned int far *temp,far *nowbase,far *ptr;
   unsigned char x,y;
   if (status==2) {
     nx1=x1,ny1=y1,nx2=x2,ny2=y2;
     x1=0;
     x2=80;
     y1=0;
     y2=25;
   }
   len=0; /*len here means the number of windows already minimized (for dealing with many windows make him outside)*/
   if (status==(-2)) {
     nx1=x1,ny1=y1,nx2=x2,ny2=y2;
     if (len>4) {
       y1=24-(2*(len/4))-2;
       y2=y1+2;
       len=len%3;
     }
     else {
       y1=24-2;
       y2=y1+2;
     }
     x1=((25*len)+2)+2;
     x2=2+25;
   }
   before =( unsigned int far *) farcalloc((((x2-x1+1) * (y2-y1+1))),sizeof(unsigned int));
   temp = before;
   ptr = (unsigned int far *)0xB8000000+((y1*80)+x1);
   for (y = y1; y < ((y2 + 1)); y++) {
     for (x = x1; x < ((x2 + 1)); x++) {
	*before++ = *ptr++;
     }
     ptr+=79-(x2-x1);
   }

   before = temp;
   ptr = (unsigned int far *)0xB8000000+((y1*80)+x1);
   temp = ptr ;
   unsigned across, letter, space, sides;
   unsigned ul, ur, ll, lr;
   space = letter = (bbcolor + bfcolor) << 8;
   switch (style) {
     case 1:                            /* Single-line               */
	across = HB;
	sides = VB;
	ul = UL; ur = UR; ll = LL; lr = LR;
	break;
     case 2:                            /* Double-line               */
       across = DHB;
       sides = DVB;
       ul = DUL; ur = DUR; ll = DLL; lr = DLR;
       break;
     case 0:                            /* No border                 */
     default:
	ul = ur = ll = lr = sides = across = SPACE;
	break;
   }
   across += letter;
   sides += letter;
   *ptr++ = (letter + ul);               /* Upper left corner         */
   *ptr++ = across;
   if (((info>>3)%2)==1) {
     (*ptr++) =((unsigned char)('[')) + letter;
     (*ptr++) =((unsigned char)('þ')) + letter; /*close sign*/
     (*ptr++) =((unsigned char)(']')) + letter;
   }
   else {
     (*ptr++) =across;
     (*ptr++) =across;
     (*ptr++) =across;
   }

   for (x = x1+4; x < x2 - 8; x++) {
     *ptr++ = across;
   }
   if ((((info>>2)%2)==1)&&(status!=2)) {
     (*ptr++) =((unsigned char)('[')) + letter;
     (*ptr++) =((unsigned char)(24)) + letter; /*maximize sign*/
     (*ptr++) =((unsigned char)(']')) + letter;
   }
   else
   if (status==2) {
     (*ptr++) =((unsigned char)('[')) + letter;
     (*ptr++) =((unsigned char)(23)) + letter; /*to normal sign*/
     (*ptr++) =((unsigned char)(']')) + letter;
   }
   else {
     (*ptr++) =across;
     (*ptr++) =across;
     (*ptr++) =across;
   }

   if ((((info>>1)%2)==1)&&(status!=-2)) {
     (*ptr++) =((unsigned char)('[')) + letter;
     (*ptr++) =((unsigned char)(25)) + letter;  /*minimize sign*/
     (*ptr++) =((unsigned char)(']')) + letter;
   }
   else
   if (status==-2) {
     (*ptr++) =((unsigned char)('[')) + letter;
     (*ptr++) =((unsigned char)(23)) + letter; /*to normal sign*/
     (*ptr++) =((unsigned char)(']')) + letter;
   }
   else {
     (*ptr++) =across;
     (*ptr++) =across;
     (*ptr++) =across;
   }
   *ptr++ = (letter + ur);               /* Upper right corner        */
   ptr += 80 - (x2-x1);                /* Next line                 */
   len=(y2-y1-4)/(ymax/(Y+1));
   if (len==0) len=1;
   nowbase = now +((Y*xmax)+X);
   for (y = y1; ((y < (y2 - 2))&&((y-y1)<ymax-Y)); y++) { /* All rows                  */
     *ptr++ = sides;
     for(x = x1; ((x < (x2 - 2))&&((x-x1)<xmax-X)); x++) {
	 *ptr++ = *nowbase++;                 /* write text      */
     }

     if ((x==x2-2))
	nowbase+=xmax-(x2-x1-2); /*had reached end*/
     if ((x<x2-2))
	nowbase+=X; /*hadn't reached end*/
     if (x<x2-2) {
       for (;x<x2-2;x++)
	 *ptr++=fillchar;  //if bigger then maximum then put fill char
     }
     if ((y2-y1-2)>=ymax) *ptr++ = sides; /*if size smaller then needed show scroolbar*/
     else {
       if (y==(y1)) *ptr++ =  (((tfcolor+tbcolor)<<8)+((unsigned char)''));
       if (y==(y2-3)&&((y2-3)!=y1)) *ptr++ =  (((tfcolor+tbcolor)<<8)+((unsigned char)''));
       if ((y!=(y2-3)&&(y!=(y1))&&(y-y1!=len))) *ptr++ = (((tfcolor+tbcolor)<<8)+((unsigned char)'±'));
       if ((y!=(y2-3))&&(y!=(y2))&&(y-y1==(len))) *ptr++ =  (((tfcolor+tbcolor)<<8)+((unsigned char)'þ'));
     }
     ptr += 80 - (x2-x1);             /* Do next row               */
   }
   if (y-y1>=ymax-Y)
     for (;y<y2-2;y++) {
       *ptr++ = sides;
       for (x=x1;x<x2-2;x++)
	 *ptr++=fillchar;  //if bigger then maximum then put fill char
       *ptr++ = sides;
       ptr+= 80 - (x2 - x1 );
     }
   space = letter;
   *ptr++ = (letter + ll);               /* Lower left corner         */
   len=(x2-x1-4)/(xmax/(X+1));
   if (len==0) len=1;
   for (x = x1; x < x2 - 2; x++) {
     if ((x2-x1-2)>=xmax) *ptr++ = across;
     else {
       if (x==(x1)) *ptr++ =  (((tfcolor+tbcolor)<<8)+((unsigned char)17)); /*17=up*/
       if (x==(x2-3)) *ptr++ =  (((tfcolor+tbcolor)<<8)+((unsigned char)16)); /*16=down*/ /*if size smaller then needed show scroolbar*/
       if ((x!=(x2-3)&&(x!=(x1))&&(x-x1!=len))) *ptr++ = (((tfcolor+tbcolor)<<8)+((unsigned char)'±'));
       if ((x!=(x2-3))&&(x!=(x2))&&(x-x1==(len))) *ptr++ =  (((tfcolor+tbcolor)<<8)+((unsigned char)'þ'));
     }
   }
   *ptr = (letter + lr);                 /* Lower right corner        */
   if (((info>>4)%2==1)&&(status!=-2)) {             /* If shadow effect wanted && not in minimize  */
     letter = (FBLACK + BBLACK) << 8;
     if (x2!=80){
       ptr = temp + (x2-x1) + 80;
       for (y = y1; y < (y2-1); y++) {  /* Gray out right gap        */
	 *ptr = letter + (*ptr & 0xff);
	 ptr += 80;
       }
       if (y2!=25) *ptr++ = letter + (*ptr & 0xff);
     }
     if (y2!=25){
       ptr = temp + (y2-y1) * 80 + 1;
       for (x = 0; x < (x2-x1-1); x++) { /*don't put if will be after 80*/
	 *ptr++ = letter + (*ptr & 0xff);
       }
     }
   }

   if (*title!=0) {                     /* If window title given     */
     space = ((tfcolor + tbcolor) << 8);
     len = strlen((char *) title);
     len = (signed int )((x2-x1) - len) >> 1;
     if (len<5) len=7;
     ptr =temp + len;
     for (x = 0; ((title[x]!=0)&&(x<(x2-x1-7-len))); x++)
     *ptr++ =(unsigned int) ((space) + (title[x]));
   }
   mouse_cursor_on();
}

void WINDOW::hide(void)
/*hides the window*/
{
   if (status==-1) return;
   unsigned int far *ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);
   mouse_cursor_off();
   status=-1;
   int y, x;
   for (y = y1; y < ((y2 + 1)); y++) {
      for (x = x1; x < ((x2 + 1)); x++) {
	 *ptr++ = *before++;      /*put back*/
      }
      ptr+=(79-(x2-x1));
   }
   farfree((unsigned int far* )before);
   mouse_cursor_on();

}

void WINDOW::move(unsigned char a,unsigned char b)
/*moves window to a,b*/
{
  if ((x2-(x1-a)>80)||(y2-(y1-b)>25)) return;
  hide();
  x2-=x1-a;
  y2-=y1-b;                           /*set new*/
  x1=a;
  y1=b;
  show();

}

void WINDOW::move(int topx)
/*moves border using mouse (topx is mouse x while pressing the button)*/
{
  unsigned int len ,far *ptr,far *temp,far *base,far *move,x,col,xsave,row,ysave;
  unsigned char y,buttons=1;
  hide();
  mouse_cursor_off();
  mouse_vrange(0,(24*8)-((y2-y1-1)*8));
  mouse_hrange(0+((topx-x1)*8),(79*8)-((x2-x1-1-(topx-x1))*8));
  len = ((x2-x1)*2) + ((y2-y1-1)*2);
  move = base = ( unsigned int far *) farcalloc((len),sizeof(unsigned int));
  ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);
  for (x=x1;x<x2;x++) {
    *move++ = *ptr++;
  }
  for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
    *move++ = *ptr;
    *move++ = *temp;
    ptr+=80;
    temp+=80;                          /*taking first line*/
  }
  for (x=x1;x<x2;x++) {
    *move++ = *ptr++;
  }
  move = base;
  read_mouse1(&y,&x,&buttons);
  xsave=(x/8)-topx;
  ysave=y/8;
  len = (FWHITE+ BBLACK) << 8;
  while (buttons!=0)  {
    read_mouse1(&y,&x,&buttons);
    x/=8;x-=topx;
    y/=8;
    if ((row!=x)||(col!=y)) {              /*only if change*/
      row=x;
      col=y;
      ptr=(unsigned int far *)(0xB8000000+((ysave*80)+x1+xsave)*2);
      xsave=x;
      ysave=y;
      for (x=x1;x<x2;x++) {
	*ptr++ = *move++;
      }
      for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
	*ptr  = *move++;
	*temp = *move++;                /*puting back the border that was before*/
	ptr+=80;
	temp+=80;
      }
      for (x=x1;x<x2;x++) {
	*ptr++ = *move++;
      }
      move = base;
      ptr=(unsigned int far *)(0xB8000000+((col*80)+x1+row)*2);
      *move++ = *ptr;
      *ptr++ = len + DUL;
      for (x=x1+1;x<x2-1;x++) {
	*move++ = *ptr;
	*ptr++ = len + DHB;
      }
      *move++ = *ptr;         /*taking the border and putting new*/
      *ptr++ = len + DUR;
      for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
	*move++ = *ptr;
	*move++ = *temp;
	*ptr = len +  DVB;
	*temp = len + DVB;
	ptr+=80;
	temp+=80;
      }
      *move++ = *ptr;
      *ptr++ = len + DLL;
      for (x=x1+1;x<x2-1;x++) {
	*move++ = *ptr;
	*ptr++ = len + DHB;
      }
      *move++ = *ptr;
      *ptr++ = len + DLR;
      move = base;
    }
  }
  ptr=(unsigned int far *)(0xB8000000+((ysave*80)+x1+xsave)*2);
  for (x=x1;x<x2;x++) {
    *ptr++ = *move++;
  }
  for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
    *ptr  = *move++;
    *temp = *move++;
    ptr+=80;
    temp+=80;
  }                       /*return after finished*/
  for (x=x1;x<x2;x++) {
    *ptr++ = *move++;
  }
  farfree(move);
  read_mouse1(&y,&x,&buttons);
  x/=8;
  x=x1-(topx-x);
  y/=8;
  x2-=x1-x;
  y2-=y1-y;                           /*set new*/
  x1=x;
  y1=y;
  mouse_vrange(0,192);
  mouse_hrange(0,632);
  mouse_cursor_on();
  show();
}

void WINDOW::resize(int a,int b,int c,int d)
/*sets new coordinates for window*/
{
  if ((c-25<=a)||(d-1<=b)||(a<0)||(b<0)||(c>80)
  ||(d>25)||(c-a-2>xmax-X)||(d-b-2>ymax-Y)) return;
  hide();
  x1 = a;                           /*set new */
  y1 = b;
  x2 = c;
  y2 = d;
  show();
}


void WINDOW::resize(void)
/*sets new coordinates for window uses mouse (in black,only border)*/
{
  unsigned int len ,far *ptr,far *temp,far *base,far *resize,x,col,xsave;
  unsigned char y,row,buttons=1,ysave,mode;
  nx1=x1,ny1=y1,nx2=x2,ny2=y2;
  mouse_cursor_off();
  read_mouse1(&y,&x,&buttons);
  x/=8;
  y/=8;
  /*here there are many modes because user might want to change in up-left or up-right!! */
  if ((x==x1)&&(y==y1)) mode=1;
  if ((x==x2-1)&&(y==y1)) mode=2;
  if ((x==x1)&&(y==y2-1)) mode=3;
  if ((x==x2-1)&&(y==y2-1)) mode=4;
  switch (mode) {
    case 1:mouse_vrange(0,((y2-2)*8));mouse_hrange(0,((x2*8)-(26*8)));break;
    case 2:mouse_vrange(0,((y2-2)*8));mouse_hrange(((x1)*8)+(25*8),632);break;
    case 3:mouse_vrange((y1*8)+(1*8),192);mouse_hrange(0,(x2*8)-(26*8));break;
    case 4:mouse_vrange((y1*8)+(1*8),192);mouse_hrange(((x1-1)*8)+(26*8),632);break;
  }
  len = ((x2-x1)*2) + ((y2-y1-1)*2);
  resize = base = ( unsigned int far *) farcalloc((len),sizeof(unsigned int));
  ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);
  for (x=x1;x<x2;x++) {
    *resize++ = *ptr++;
  }
  for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
    *resize++ = *ptr;
    *resize++ = *temp; /*taking the first border*/
    ptr+=80;
    temp+=80;
  }
  for (x=x1;x<x2;x++) {
    *resize++ = *ptr++;
  }
  resize = base;
  read_mouse1(&y,&x,&buttons);
  xsave=x/8;
  ysave=y/8;
  len = (FWHITE+ BBLACK) << 8;
  while (buttons!=0)  {
    read_mouse1(&y,&x,&buttons);
    x/=8;
    y/=8;
    if ((row!=x)||(col!=y)) {        /*only if had changed*/
      row=x;
      col=y;
      switch (mode) {
	case 1:ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);break;
	case 2:ptr=(unsigned int far *)(0xB8000000+((ysave*80)+x1)*2);x++;break;
	case 3:ptr=(unsigned int far *)(0xB8000000+((y1*80)+xsave)*2);y++;break;
	case 4:ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);y++;x++;break;
      }

      xsave=x;
      ysave=y;
      for (x=x1;x<x2;x++) {
	*ptr++ = *resize++;        /*puting back the previos border*/
      }
      for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
	*ptr  = *resize++;
	*temp = *resize++;
	ptr+=80;
	temp+=80;
      }
      for (x=x1;x<x2;x++) {
	*ptr++ = *resize++;
      }
      resize = base;
      switch (mode) {
	case 1:x1=xsave;y1=ysave;break;
	case 2:x2=xsave;y1=ysave;break;
	case 3:x1=xsave;y2=ysave;break;
	case 4:x2=xsave;y2=ysave;break;
      }
      len = ((x2-x1)*2) + ((y2-y1-1)*2);
      farfree(resize);
      resize = temp =(unsigned int far *) farcalloc(len,sizeof(unsigned int));
      len = (FWHITE+ BBLACK) << 8;
      ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);
      *resize++ = *ptr;
      *ptr++ = len + DUL;
      for (x=x1+1;x<x2-1;x++) {
	*resize++ = *ptr;
	*ptr++ = len + DHB;  /*"taking" the current border to put after as previos and putting new border*/
      }
      *resize++ = *ptr;
      *ptr++ = len + DUR;
      for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
	*resize++ = *ptr;
	*resize++ = *temp;
	*ptr = len +  DVB;
	*temp = len + DVB;
	ptr+=80;
	temp+=80;
      }
      *resize++ = *ptr;
      *ptr++ = len + DLL;
      for (x=x1+1;x<x2-1;x++) {
	*resize++ = *ptr;
	*ptr++ = len + DHB;
      }
      *resize++ = *ptr;
      *ptr++ = len + DLR;
      resize = base;
    }
  }
  switch (mode) {
    case 1:ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);break;
    case 2:ptr=(unsigned int far *)(0xB8000000+((ysave*80)+x1)*2);x++;break;
    case 3:ptr=(unsigned int far *)(0xB8000000+((y1*80)+xsave)*2);y++;break;
    case 4:ptr=(unsigned int far *)(0xB8000000+((y1*80)+x1)*2);y++;x++;break;
  }
  for (x=x1;x<x2;x++) {
    *ptr++ = *resize++;
  }
  for (y=y1,temp=ptr+=80-(x2-x1),temp+=(x2-x1-1);y<y2-2;y++) {
    *ptr  = *resize++;
    *temp = *resize++;  /*"clean up" after done*/
    ptr+=80;
    temp+=80;
  }
  for (x=x1;x<x2;x++) {
    *ptr++ = *resize++;
  }
  farfree(resize);
  mouse_vrange(0,192);
  mouse_hrange(0,632);
  mouse_cursor_on();
  len=x1;
  x1=nx1;
  nx1=len;
  len=y1;
  y1=ny1;
  ny1=len;
  len=x2;
  x2=nx2;
  nx2=len;
  len=y2;
  y2=ny2;
  ny2=len;
  hide();
  x1=nx1;
  y1=ny1;
  x2=nx2;
  y2=ny2;
  show();
}

/*terminates window*/
void WINDOW::close(void)
{
  if (status==-3) return;
  hide();
  status=-3;
  free(title);  /*free memory that has been alocated*/
  farfree(now);
}

void WINDOW::operator () (unsigned char a,unsigned char b,unsigned char c,unsigned char d,unsigned char e,unsigned char f,unsigned char g,unsigned char h,unsigned char i,char *j,unsigned char k,unsigned char l,unsigned int m)
/*a=up-left x (0-80),b=up-left y (0-25),c=down-rigth x(0-80),d=down-right y (0-25)(keep c beeger than a as d to b),e=title foreground color (0-15),
f=title background color(0-7),g=border foreground color(0-15),h=title background color(0-7),
i=style of border(0-no border,1-single,2-double),
*j=text for title,l=x maximum size of text,k=y maximum size of text possible,
l=char with attribute to display if size is bigger than xmax or ymax,(8-bit=attr)+(8-bit=char(unsigned)) */
{
  status=-1;
  title = (char *) malloc(strlen(j)+1);        /*initilizing */
  now =  ( unsigned int far *) farcalloc((k*l),sizeof(unsigned int));
  set_info(a,b,c,d,e,f,g,h,i,j,k,l,m);
}

void WINDOW::set_info(unsigned char a,unsigned char b,unsigned char c,unsigned char d,unsigned char e,unsigned char f,unsigned char g,unsigned char h,unsigned char i,char *j,unsigned char k,unsigned char l,unsigned int m)
/*used with WINDOW(),also public.*/
/*a=up-left x (0-80),b=up-left y (0-25),c=down-rigth x(0-80),d=down-right y (0-25)(keep c beeger than a as d to b),e=title foreground color (0-15),
f=title background color(0-7),g=border foreground color(0-15),h=title background color(0-7),
i=style of border(0-no border,1-single,2-double),
*j=text for title,l=x maximum size of text,k=y maximum size of text possible,
l=char with attribute to display if size is bigger than xmax or ymax,(8-bit=attr)+(8-bit=char(unsigned)) */
{
  x1=a;
  y1=b;
  x2=c;
  y2=d;
  tfcolor=e;
  tbcolor=f*16;
  bfcolor=g;
  bbcolor=h*16;
  style=i;
  for (a=0;j[a];a++) title[a]=j[a];
  title[a]=0;
  xmax=k;
  ymax=l;
  fillchar=m;
}

void WINDOW::config(char var)
/*sets the info for the window.
info defindes if the window will be resized in black,if the window can be minimized,
if the window can be maximized,if the window can be closed,if the window has shadow.
(look at the define!!!)
EXAMPLES:
  WINDOW.config(B01110);-(right to left),black=off,min=on,max=on,close=on,shadow=off.
)*/
{
  info=var;
}

void WINDOW::cls(void)
/*clears screen with no color (0)*/
{
 unsigned int far *nowbase;
 nowbase = now;
 for (int y=0;y!=ymax;y++)
   for (register int x=0;x!=xmax;x++,*nowbase++ = 0);
}

void WINDOW::cls(unsigned int color)
/*clears screen with color */
{
   color<<=12;//for bg(4) and char(8)
   unsigned int far *nowbase;
   nowbase = now;
   for (int y=0;y!=ymax;y++)
     for (register int x=0;x!=xmax;x++,*nowbase++ = color);

}

void WINDOW::write(unsigned int Xc,unsigned int Yc,char *text)
/*writes on window text on Xc,Yc coordinated with *text*/
{
  int a,c=strlen(text);
  if ((Xc>xmax)||(Yc*ymax+Xc>ymax*xmax)) return;
  unsigned int far *nowbase;
  nowbase = now+((Yc-1)*xmax)+(Xc-1);
  for (a=0;a!=c;*nowbase++ =text[a]+(chattr),a++);
}

void WINDOW::write(unsigned int Xc,unsigned int Yc,unsigned char f,unsigned char b,char *text)
/*writes on window text on Xc,Yc coordinated in foreground color f and background color b with *text*/
{
  int a,c=strlen(text),color=((b << 4)+f)<<8;
  if ((Xc>xmax)||(Yc*ymax+X>ymax*xmax)) return;
  unsigned int far *nowbase;
  nowbase = now+((Yc-1)*xmax)+(Xc-1);
  for (a=0;a!=c;*nowbase++ =text[a]+(color),a++);
}

void WINDOW::setmax(unsigned int Xc,unsigned int Yc)
/*set maximum size in rows(Xc) s and columns(Yc) !!can be use many times!!!*/
{
  if (now!=NULL) {
    unsigned int  *newnow =  ( unsigned int *) malloc((Xc*Yc)),x,y;
    unsigned int far *nowbase=now,*newnowbase=newnow;
    for (y=0;(y<ymax)&&(y<Yc);y++) {
      for (x=0;(x<xmax)&&(x<Xc);x++) {
	*newnow++=*nowbase++;
      }
      if (x==xmax) {
	for (;x<=Xc;x++)
	  *newnow++=0;
      }
      else  {/*x==Xc*/
	nowbase+=xmax-Xc;
      }
    }
    if (y==ymax) {
      for (;y<Yc;y++) {
	for (x=0;(x<xmax)&&(x<Xc);x++) {
	  *newnow++=*nowbase++;
	}
	if (x==xmax) {
	  for (;x<Xc;x++)
	    *newnow++=0;
	}
	else  {/*x==Xc*/
	  newnow+=xmax-Xc;
	}
      }
    }
    farfree((unsigned int *)now);
    newnow = newnowbase;
    nowbase = now =(unsigned int far *) farcalloc((Xc*Yc)*2,sizeof(unsigned int));
    for (x=0;x!=Xc*Yc;x++) *now++ = *newnow++;
    now = nowbase;
    newnow = newnowbase;
    free(newnow);
  }
}

void WINDOW::gotoXY(unsigned int Xc,unsigned int Yc)
/*sets Xc,Yc to upper-left coordinate of text(no range checking!!!!,used with go ,but also public if you want)*/
{
  X=Xc;
  Y=Yc;
  mouse_cursor_off();
  unsigned int far *nowbase,far *ptr,border=((tfcolor+tbcolor)<<8),len,calc,color=border;
  ptr = (unsigned int far *) 0xB8000000 + (y1+1)*80 + x1 + 1;
  nowbase = now +((Y*xmax)+X);     //move nowbase to lacation wanted
  if      (style==0) border+=(unsigned int )' ';
  else if (style==1) border+=(unsigned int )VB;
  else               border+=(unsigned int )DVB;
  len=(y2-y1-4)/(ymax/(Y+1));
  if (len==0) len=1;
  if ((y2-y1-2)>=ymax) calc=0;else calc=1;
  for (Yc = y1; ((Yc < (y2 - 2))&&((Yc-y1)<ymax-Y)); Yc++) { /* All rows                  */
     for(Xc = x1; ((Xc < (x2 - 2))&&((Xc-x1)<xmax-X)); Xc++,nowbase++) {
       *ptr++ = *nowbase;                 /* write text      */
     }
     if ((Xc-x1>xmax-X)&&(y2-y1-2>=ymax-Y)&&(Xc<x2-2)) {
       for (;Xc<x2-2;Xc++)
	 *ptr++=fillchar;  //if bigger then maximum then put fill char
     }
     else {
       if ((Xc-x1==xmax-X)&&(y2-y1-2>=ymax-Y)&&(Xc<x2-2)) {
	 for (;Xc<x2-2;Xc++)
	   *ptr++=fillchar;  //if bigger then maximum then put fill char
       }
       else {
	 if ((Xc-x1>=xmax-Xc)&&(y2-y1-2<ymax-Y)&&(Xc<x2-2)) {
	   for (;Xc<x2-2;Xc++)
	     *ptr++=fillchar;  //if bigger then maximum then put fill char
	 }
       }
     }
     if ((xmax<x2-x1))
	if (X==0) nowbase+=X;
	else      nowbase+=X+1;
     if ((xmax>x2-x1))
	nowbase+=xmax-(x2-x1-2);
     if (calc==0) *ptr++ = border;
     else {
       if (Yc==(y1)) *ptr++ =  (color)+((unsigned char)'');
       if (Yc==(y2-3)&&((y2-3)!=y1)) *ptr++ =  (color)+((unsigned char)'');
       if ((Yc!=(y2-3)&&(Yc!=(y1))&&(Yc-y1!=len))) *ptr++ = (color)+((unsigned char)'±');
       if ((Yc!=(y2-3))&&(Yc!=(y2))&&(Yc-y1==(len))) *ptr++ =  (color)+((unsigned char)'þ');
     }
     ptr+=81-(x2-x1);
  }

  if (Yc-y1>=ymax-Y) {
    ptr--;
    for (;Yc<y2-2;Yc++) {
      *ptr++ = border;
      for (Xc=x1;Xc<x2-2;Xc++)
	*ptr++=fillchar;  //if bigger then maximum then put fill char
      *ptr++ = border;
      ptr+= 80 - (x2 - x1 );
    }
    ptr++;
  }
  len=(x2-x1-4)/(xmax/(X+1));
  if (len==0) len=1;
  if ((x2-x1-2) >= xmax) calc=0;else calc=1;
  border = color;
  if      (style==0) border+=(unsigned int )' ';
  else if (style==1) border+=(unsigned int )HB;
  else               border+=(unsigned int )DHB;
  for (Xc = x1; Xc < x2 - 2; Xc++) {
    if (calc==0) *ptr++ = (border);
    else {
      if (Xc==(x1)) *ptr++ =  (color)+((unsigned char)17);
      if (Xc==(x2-3)) *ptr++ =  (color)+((unsigned char)16);
      if ((Xc!=(x2-3)&&(Xc!=(x1))&&(Xc-x1!=len))) *ptr++ = (color)+((unsigned char)'±');
      if ((Xc!=(x2-3))&&(Xc!=(x2))&&(Xc-x1==(len))) *ptr++ =  (color)+((unsigned char)'þ');
    }
  }
  delay(100);
  mouse_cursor_on();
}

int WINDOW::go(unsigned int msx,unsigned char msy,unsigned char msb)  /*mouse x,mouse y,mouse buttons*/
/*main function!!!!!,return value-status of window (0-non init,1-showed,2-maximize,-1-hided,-2-minimize,-3-closed(terminated))*/
{
  unsigned char row=0,col=0;
  if (msb==1){
    if (((info>>3)%2==1)&&(msx==x1+3))
      close();  /*close*/
    else {
      if ((y2-y1-2)<ymax) {
	if ((msx==x2-1)&&(msy==y2-2)&&(Y+(y2-y1-2)<ymax))
	  gotoXY(X,Y+1);                                  /*Y+1*/
	if ((msx==x2-1)&&(msy==y1+1)&&(Y>0))
	  gotoXY(X,Y-1);                                   /*Y-1*/
      }
      if ((x2-x1-2)<xmax) {
	if ((msx==x2-2)&&(msy==y2-1)&&(X+(x2-x1-2)<xmax))   /*X+1*/
	  gotoXY(X+1,Y);
	if ((msx==x1+1)&&(msy==y2-1)&&(X>0))                /*X-1*/
	  gotoXY(X-1,Y);
      }

      if (((info>>2)%2==1)&&(msx==x2-6)&&(msy==y1)&&(status!=2)) {  /*maximize*/
	hide();
	status=2;
	show();
      }

      if (((info>>2)%2==1)&&(msx==x2-6)&&(msy==y1)&&(status==2)) {  /*to normal from maximize*/
	hide();
	x1=nx1;
	y1=ny1;
	x2=nx2;
	y2=ny2;
	show();
	status=1;
      }

      if (((info>>1)%2==1)&&(msx==x2-3)&&(msy==y1)&&(status!=-2)) {   /*minimize*/
	hide();
	status=-2;
	show();
      }

      if (((info>>1)%2==1)&&(msx==x2-3)&&(msy==y1)&&(status==-2)) {   /*to normal from minimize*/
	hide();
	x1=nx1;
	y1=ny1;
	x2=nx2;
	y2=ny2;
	show();
	status=1;
      }
      if (status!=2) { /*don't move or resize if maximized*/

	if ((msx>=x1+7)&&(msx<=x2-8)&&(msy==y1)){
	  if ((info%2==1)&&(row!=msx-x1)||(col!=msy-y1)) {
	    hide();
	    move(msx);                                     /*move,black*/
	    show();
	  }
	  else {
	    row = msx;
	    col = msy;
	    while (msb==1){
	      read_mouse1(&msy,&msx,&msb);
	      msx/=8;          /*moves the window*/
	      msy/=8;
	      if ((row!=msx)||(col!=msy)) move(x1-(row-msx),y1-(col-msy));
	      row=msx;
	      col=msy;
	    }
	  }
	}
	if (((info>>2)%2==1)&&(status!=(-2))) { /*can be maximized so also resized*/
	  if ((msx==x1)&&(msy==y1)){
	    if ((info%2==1))
	      resize();                                /*resize,black,up-left*/
	    else {
	      row=msx;
	      col=msy;
	      while (msb==1){
		read_mouse1(&msy,&msx,&msb);
		msx/=8;          /*resizes the window,up-left*/
		msy/=8;
		if ((row!=msx)||(col!=msy)){
		  resize(x1-(row-msx),y1-(col-msy),x2,y2);
		  row=msx;
		  col=msy;
		}
	      }
	    }
	  }
	  if ((msx==x2-1)&&(msy==y1)){
	    if ((info%2==1))
	      resize();                            /*resize,black,up-right*/
	    else {
	      row=msx;
	      col=msy;
	      while (msb==1){
		read_mouse1(&msy,&msx,&msb);
		msx/=8;          /*resizes the window up-left*/
		msy/=8;
		if ((row!=msx)||(col!=msy)){
		  resize(x1,y1-(col-msy),x2-(row-msx),y2);
		  row=msx;
		  col=msy;
		}
	      }
	    }
	  }
	  if ((msx==x1)&&(msy==y2-1)){
	    if ((info%2==1))                        /*resize,black,down-left*/
	      resize();
	    else {
	      row=msx;
	      col=msy;
	      while (msb==1){
		read_mouse1(&msy,&msx,&msb);
		msx/=8;          /*resizes the window,down-left*/
		msy/=8;
		if ((row!=msx)||(col!=msy)){
		  resize(x1-(row-msx),y1,x2,y2-(col-msy));
		  row=msx;
		  col=msy;
		}
	      }
	    }
	  }

	  if ((msx==x2-1)&&(msy==y2-1)){
	    if ((info%2==1))
	      resize();                             /*resize,black,down-right*/
	    else {
	      row=msx;
	      col=msy;
	      while (msb==1){
		read_mouse1(&msy,&msx,&msb);
		msx/=8;          /*resizes the window,down-right*/
		msy/=8;
		if ((row!=msx)||(col!=msy)){
		  resize(x1,y1,x2-(row-msx),y2-(col-msy));
		  row=msx;
		  col=msy;
		}
	      }
	    }
	  }
	}
      }
    }
  }
  return status;
}
