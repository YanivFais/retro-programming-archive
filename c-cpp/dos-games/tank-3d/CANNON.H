# ifndef ___CANNON_H
# define ___CANNON_H

  #include "graph3d.h"
  #include "object3d.h"
  #include "world.h"
  #include <math.h>                       // abs() cos() sin()

struct POLAR  {
  int R,Txy,Txz;
};

class CANNON: public OBJECT3D {
    POLAR * polar;
    void change_point(int i,int x,int y,int z) { points[i].x = x; points[i].y = y; points[i].z = z; };
  public:
   CANNON(char * fname2);
   ~CANNON() { free(polar);};
   void set_rotate(int , int );
};

CANNON :: CANNON(char * fname2) : OBJECT3D(fname2)
{
  polar = (POLAR *)malloc(num_points*sizeof(POLAR));

  for (int i = 4; i < 8 ; i++ ) {
    int X = points[i].x - points[i-4].x;
    int Y = points[i].y - points[i-4].y;
    int Z = points[i].z - points[i-4].z;
    polar[i-4].R = sqrt(X*X + Y*Y+Z*Z);
    polar[i-4].Txy = deg(atan(((float)Y/X)));
    polar[i-4].Txz = deg(atan(((float)Z/X)));
  }
}

void CANNON::set_rotate(int XY, int XZ)
{  // need to rotate the upper end points of the cannon
  for (int i = 4; i < 8; i++ ) {
    int ngXY = (XY+polar[i-4].Txy);
    int ngXZ = (90+XZ+polar[i-4].Txz);
    if (ngXY<0) ngXY+=360;
    if (ngXY>360) ngXY-=360;
    if (ngXZ<0) ngXZ+=360;
    if (ngXZ>360) ngXZ-=360;
    int X=points[i-4].x + polar[i-4].R * Sinef[ngXZ]*Cosinef[ngXY];
    int Y=points[i-4].y + polar[i-4].R * Sinef[ngXZ]*Sinef[ngXY] ;
    int Z=points[i-4].z + polar[i-4].R * Cosinef[ngXZ];
    change_point(i,X,Y,Z);
  }
}

# endif