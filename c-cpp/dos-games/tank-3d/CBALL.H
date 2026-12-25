# ifndef ___CBALL_H
# define ___CBALL_H

  #include "graph3d.h"
  #include "object3d.h"
  #include "world.h"
  #include <math.h>                       // abs() cos() sin()

#define g -10

class CBALL: public OBJECT3D {
     int V0x,V0y,V0z;
  public:
   CBALL(char * fname2);
   void update(float);
   void shot(int , int , int);
};

CBALL :: CBALL(char * fname2) : OBJECT3D(fname2)
{
}

void CBALL::shot(int alpha, int beta , int V0)
{
 Deg(alpha);
 Deg(beta);
 V0x = V0*Cosinef[alpha]*Cosinef[beta];
 V0y = V0*Sinef[alpha];
 V0z = V0*Cosinef[alpha]*Sinef[beta];
 update(0);
}

void CBALL::update(float t)
{
  place(V0x*t,V0y*t + g*t*t/2,V0z*t);
  int angZ = 90 - aTan(V0y + g*t,V0x);
  Deg(angZ);
  int angX = aTan(V0z,V0x);
  Deg(angX);
  rotate(angX,0,angZ);
}

# endif