#ifndef __3D__POINT__H
#define __3D__POINT__H
/*this function makes x,y,z into x,y - in screen form,she is not accurent - she
  just make it look a bit like...*/
void _3d_2_2d(int& x,int& y,int z)
{
  int Z=z;
  for (;(z>0)&&(Z>10);x--,z-=10);
  z=Z;
  for (;(z>0)&&(Z>5);y--,z-=5);
}

# endif