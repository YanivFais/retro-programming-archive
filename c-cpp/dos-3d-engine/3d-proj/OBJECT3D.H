# ifndef __OBJECT_3D__H
# define __OBJECT_3D__H
# include <stdlib.h>
# include <stdio.h>
# include "graph3d.h"
# define OBJ_NOT_INITED 0
# define OBJ_INITED     1
# define OBJ_IN_WORLD   2
# define OBJ_NO_MEM    -1
class OBJECT_3D {

   friend WORLD;  //NOTICE !!!!

   int status:4;
   unsigned num_points,index_points,num_faces,index_faces,index_object;
   int Xofs,Yofs,Zofs;  // origin of OBJECT_3D points
   unsigned Xang:9,Yang:9,Zang:9; // 0<ang<360
   WORLD * Base;  // in which WORLD is he...
   POINT3D * points; //object's points
   FACE * faces; //object's faces
  public:
   OBJECT_3D(char * fname);  //must be from a file
   ~OBJECT_3D() { free(points); free(faces); }; //free heap
   int operator -- ();  // take him out of WORLD
   int operator () (WORLD&BaseSet); /* Set's object in world */
   void rotate(int x,int y,int z);  // rotates all points (degrees)
   void get_place(int&Xfs,int&Yfs,int&Zfs) { Xfs=Xofs;Yfs=Yofs;Zfs=Zofs; };
   void place(int Xfs,int Yfs,int Zfs) { Xofs=Xfs;Yofs=Yfs;Zofs=Zfs; };
   void angls(int&Xng,int&Yng,int&Zng) {};
};

OBJECT_3D::OBJECT_3D (char *fname) /* Loads a 3D object file */
{
  int i,e;
  FILE *objfile;
  char blank[80];
  objfile=fopen(fname,"rt");
  fscanf(objfile,"%s %s %s %s %s\n",blank,blank,blank,blank,blank);
  fscanf(objfile,"%i\n",&num_points); /* Number of points in this object */
  points=(POINT3D *)malloc(num_points*sizeof(POINT3D));
  if (points==NULL) {
    status = OBJ_NO_MEM;
    return;
  }
  /* Load the points */
  for (i = 0; i < num_points; i++)
    fscanf(objfile,"%i %i %i \n",&points[i].x, &points[i].y,&points[i].z);
  /* Number of faces in this object */
  fscanf(objfile,"\n%i\n",&num_faces);
  faces=(FACE *)malloc(num_faces*sizeof(FACE));
  for (i = 0; i < num_faces; i++) {
    for (e = 0; e < 4; e++) {  // only 4 points in a face
       fscanf(objfile,"%i ",&faces[i].points[e]);
    }
    fscanf(objfile,"%i %i\n", &faces[i].type, &faces[i].color);
  }
  fclose(objfile);
  status = OBJ_INITED;
  init3d();
}

int OBJECT_3D::operator () (WORLD&BaseSet)
{
  if ((status==OBJ_IN_WORLD)||(status==OBJ_NO_MEM)) return status;
  Base = &BaseSet; //set the base
  index_points = (*Base).num_points;
  index_faces  = (*Base).num_faces;
  index_object = (*Base).num_objects;
  (*Base).ChangeNumFaces((*Base).num_faces+num_faces);
  (*Base).ChangeNumPoints((*Base).num_points+num_points);
  (*Base).ChangeNumObjects((*Base).num_objects+1);
  for (int i = 0; i < num_faces; i++) {
      (*Base).faces[i+index_faces] = faces[i];
      for (int e=0;e<4;e++) (*Base).faces[i+index_faces].points[e] += index_points;
  }
  (*Base).objects[index_object].Object3D = this;
  status = OBJ_IN_WORLD;
  return status;
}



int OBJECT_3D::operator -- ()
{
  OBJECT_3D * o = this;
  (*Base)-=*o;
  return status;
};


void OBJECT_3D::rotate(int x,int y,int z) // Rotates the object
{
  if (status!=OBJ_IN_WORLD) return;
  set_points3d(x,y,z,points,&(*Base).points[index_points],num_points,Xofs,Yofs,Zofs);
}
#endif