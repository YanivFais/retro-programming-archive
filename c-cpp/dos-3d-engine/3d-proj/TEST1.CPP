#define _DEBUG__GRAPH__3D__H
#include "graph3d.h"
void main()
{
  POINT3D in = { 10,50,-100},out;
  init3d();
/*  rotate_points3d(50,20,15,&in,&out,1);
  init3dasm();
  rotate_points3dasm(50,20,15,&in,&out,1);*/
  float i=0.866;
  float alpha=inv_cos(i);
}