#ifndef __MY_MATH__H
#define __MY_MATH__H
#include <math.h>
#define distancesqr(x1,y1,x2,y2) (((x2)-(x1))*((x2)-(x1))+((y2)-(y1))*((y2)-(y1)))
//distance between points (x1,y1) & (x2,y2) - macro

/* stores the result of 2nd degree equation of type (a*Y)ý + b*Y + c=0
   in x1&x2 returns number of results
*/
int second_degree(float a,float b,float c,float&x1,float&x2);//protortype

/*   int equal_distance()
 finds the points that their disnatnce from points N1x,N1y & N2x,N2y
 is equal to the distance of X1,Y1 from P1x,P1y & P2x,P2y and store them in
 X1,Y1 & X2,Y2.....
 return -1 if not posibble
 1 if only 1 point
 0 success
*/
struct EQUAL_DISTANCE_VARIABLES {
  float P1x,P1y,P2x,P2y,N1x,N1y,N2x,N2y;
};
int equal_distance(float&X1,float&Y1,float&X2,float&Y2,EQUAL_DISTANCE_VARIABLES e)
{
  double D1=distancesqr(X1,Y1,e.P1x,e.P1y),D2=distancesqr(X1,Y1,e.P2x,e.P2y);
  // D1,D2 r the distances of this point from points given in field
  // now we need to create an equation 4 those distances -
  // they r equal to distance from e.P? points in "new field"
  //(X1-e.N1x)**2+(y-e.N1y)**2=D1  (a-b)ý+(c-d)ý
  //(X1-e.N2x)**2+(y-e.N2y)**2=D2
  // after inspecting some similar equations i know that i need onlt 3
  //varialbes for every equation because aý&cý r erased at the end:
  double e1x=-(e.N1x*2),  //in (a-b)ý =aý+e1x+bý
       e1n=e.N1x*e.N1x+e.N1y*e.N1y-D1,  //in (a-b)ý+(c-d)ý=D1 = bý+dý-D1
       e1y=-(e.N1y*2);  //in (c-d)ý =cý+e1y+dý
  // Xý+yý+e1x+e1y+e1n=0
  double e2x=-(e.N2x*2),  //in (a-b)ý =aý+e2x+bý
       e2n=e.N2x*e.N2x+e.N2y*e.N2y-D2,  //in (a-b)ý+(c-d)ý=D2 = bý+dý-D2
       e2y=-(e.N2y*2);  //in (c-d)ý =cý+e2y+dý
  // Xý+yý+e2x+e2y+e2n=0

  // e2x+e2y+e2n=e1x+e1y+e1n

  double ex=e2x-e1x,  //e1x goes left
       ey=e1y-e2y,  //e2y goes right
       en=e1n-e2n;  //e2n goes right
  //ex*X=ey*Y+en
  // make ex=1
  ey*=1/ex;en*=1/ex;
  ex=1; //X=ey*Y+en
  //lets disposite....
  //(ey+en-e.N1x)**2+(Y-e.N1y)=D1
  e2y=ey*ey;  //think 'bout it your self!!! (it's in ý don't forget yaniv..)
  e1n=en*en+e.N1x*e.N1x-2*e.N1x*en;
  e1y=(2*ey*en)-2*e.N1x*ey;
  //(X1-e.N1x)ý done...
  e2y++;  //add yý from (y-e.N1y)ý
  e1n+=e.N1y*e.N1y;
  e1y-=2*e.N1y;
  //(Y-e.N1y)ý done..

  //e2y+e1y+e1n=D1

  e1n-=D1;  //take D1 left ((e2y*Y)ý+e1y*Y+e1n=0)

 int result=second_degree(e2y,e1y,e1n,Y1,Y2);
  //ex=ey+en
 if (result>0) {
   X1=Y1*ey+en;
   X2=Y2*ey+en;
 }
 if (result==0) return -1;
 return 0;
}

int second_degree(float a,float b,float c,float&x1,float&x2)
{
  int rvl=2;
  if (a!=0) {
    if (b*b-4*a*c>=0) {
      float delta=sqrt(b*b-4*a*c);
      if (delta==0) rvl--;
      x1=(-b+delta);
      x1/=2*a;
      x2=(-b-delta);
      x2/=2*a;
    }
    else rvl=0; //square root of -
  }
  else rvl=0;  //divide by zero
  return rvl;
}


#endif