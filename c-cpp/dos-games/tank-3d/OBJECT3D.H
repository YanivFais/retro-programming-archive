# ifndef __OBJECT3D__H
# define __OBJECT3D__H
# include <stdlib.h>
# include <stdio.h>
# include "graph3d.h"
# include "world.h"
# define OBJ_NOT_INITED 0
# define OBJ_INITED     1
# define OBJ_IN_WORLD   2
# define OBJ_NO_MEM    -1
class OBJECT3D {

   friend WORLD;  //NOTICE !!!!

   int status:4;
   unsigned index_points,num_faces,index_faces,index_object;
   int Xofs,Yofs,Zofs;  // origin of OBJECT3D points
   unsigned Xang:9,Yang:9,Zang:9; // 0<ang<360
   FACE * faces; //object's faces
   WORLD * Base;  // in which WORLD is he...
  protected:
   POINT3D * points; //object's points
   unsigned num_points;
  public:
   OBJECT3D(char * fname);  //must be from a file
   ~OBJECT3D() { free(points); free(faces); }; //free heap
   int operator -- ();  // take him out of WORLD
   int operator () (WORLD&BaseSet); /* Set's object in world */
   void rotate(int x,int y,int z);  // rotates all points (degrees)
   void screen(void);  // rotates all points (degrees)
   void get_place(int&Xfs,int&Yfs,int&Zfs) { Xfs=Xofs;Yfs=Yofs;Zfs=Zofs; };
   void place(int Xfs,int Yfs,int Zfs) { Xofs=Xfs;Yofs=Yfs;Zofs=Zfs; };
   void angls(int&Xng,int&Yng,int&Zng) {};
};
#endif