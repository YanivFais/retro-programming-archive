#ifndef __FIELD____H
#define __FIELD____H
# include "ximages2.h"
# define FieldUp_n    +310
# define FieldDown_n  +670
# define FieldLeft_n  +295
# define FieldRight_n -310
class FIELD:public XFPICTURE {
	     int X,Y;
	     unsigned processx:2,processy:3;
	    public:
	     FIELD(char*fname) { XFPICTURE::load(fname); };
	     int x(void) { return X; };
	     int y(void) { return Y; };
	     void add2x(int integral) { X+=integral; };
	     void add2y(int integral) { Y+=integral; };
	     void put(void) { XFPICTURE::fullput(X,Y); };
	     void move(void);
	     int checkout(int&,int&,int);
};

int FIELD::checkout(int&x,int&y,int act)
{
  int n1=y-(-0.25*x),n2=y-(0.25*x);
  if (act==1) {
    if (n1<FieldUp_n-15   ) y+=5;
    if (n1>FieldDown_n+15 ) y-=5;
    if (n2>FieldLeft_n+15 ) y-=5;
    if (n2<FieldRight_n-15) y+=5;
  }
  if (n1<FieldUp_n   ) return WentUp;
  if (n1>FieldDown_n ) return WentDown;
  if (n2<FieldLeft_n ) return WentLeft;
  if (n2<FieldRight_n) return WentRight;
}
FIELD field("graphics\\field.pic");

#endif