# ifndef WORLD___H
# define WORLD___H

# include <mem.h>
# include <alloc.h>
# include "graph3d.h"

class WORLD {
       protected:

	friend OBJECT_3D;  // NOTICE !!!

	WORLD() {  num_faces = num_points = num_objects = 0;};
	int  ChangeNumFaces(unsigned);
	int  ChangeNumPoints(unsigned);
	int  ChangeNumObjects(unsigned);
	unsigned  far * sorted_faces;
	int  far * ztotal;  // total z in each face
	FACE far * faces;  //faces
	POINT3D  far * points;		/* Stores the final, rotated points */
	PtrObject3D * objects;  // objects in world
	unsigned num_faces,num_points,num_objects;
       public:
	~WORLD() { farfree(faces); farfree(points); farfree(ztotal); free(objects); farfree(sorted_faces); };
	void calculate_depth(void); //set Ztotal
	void sort_polys(void);  //set sorted_faces
	int  operator -= (OBJECT_3D&object);
	int  operator += (OBJECT_3D&object);
      };

#include "object3d.h"

int  WORLD::operator += (OBJECT_3D&object)
{
  WORLD * w = this;
  object(*w);
  return 0;
}
int  WORLD::operator -= (OBJECT_3D&object)
{
  if (objects[object.index_object].Object3D!=&object) return OBJ_NOT_INITED;
  unsigned i,nm_fcs=object.num_faces,nm_pnts=object.num_points;
  for ( i=object.index_points;i<num_points-nm_pnts;i++)
    points[i] = points[i+nm_pnts]; //copy to new location*/

  num_points -= nm_pnts;

  for (i=object.index_faces;i<num_faces-nm_fcs;i++) {
    faces[i] = faces[i+nm_fcs]; //copy to new location*/
    for (int e=0;e<4;e++) faces[i].points[e] -= nm_pnts;  //point were moved back
  }

  num_faces -= nm_fcs;

  for (i=object.index_object;i<num_objects-1;i++) {
    objects[i] = objects[i+1];  //copy to new location
    // set other objects in WORLD to their new indexes
    OBJECT_3D * o = objects[i].Object3D;
    (*o).index_object--;
    (*o).index_faces  = (*o).index_faces-nm_fcs;
    (*o).index_points = (*o).index_points-nm_pnts;
  }
  num_objects--;
  // got to set up all after 3d objects index_points...
  object.status = OBJ_NOT_INITED;
  return OBJ_NOT_INITED;
}

int WORLD::ChangeNumFaces(unsigned new_faces_num)
{
  FACE far * new_one = (FACE far *)farmalloc(new_faces_num*sizeof(FACE));
  if (new_one==NULL) return -1;
  _fmemcpy(new_one,faces,num_faces*sizeof(FACE));
  num_faces = new_faces_num;
  farfree(faces);
  faces = new_one;
  farfree(ztotal);
  farfree(sorted_faces);
  ztotal =(int far*) farmalloc(new_faces_num*sizeof(int));
  sorted_faces =(unsigned far*) farmalloc(new_faces_num*sizeof(unsigned));
  if ((ztotal==NULL)||(sorted_faces==NULL)) return -2;
  return 0;
}
int  WORLD::ChangeNumPoints(unsigned new_points_num)
{
  POINT3D far * new_one = (POINT3D far*)farmalloc(new_points_num*sizeof(POINT3D));
  if (new_one==NULL) return -1;
  _fmemcpy(new_one,points,num_points*sizeof(POINT3D));
  num_points = new_points_num;
  farfree(points);
  points = new_one;
  return 0;
}
int WORLD::ChangeNumObjects(unsigned new_objects_num)
{
  PtrObject3D * new_one = (PtrObject3D*)malloc(new_objects_num*sizeof(PtrObject3D));
  if (new_one==NULL) return -1;
  memmove(new_one,objects,num_objects*sizeof(PtrObject3D));
  num_objects = new_objects_num;
  free(objects);
  objects = new_one;
  return 0;
}
void WORLD::calculate_depth(void)
/* Prepare the ztotal array for sorting polygons by z value */
{
unsigned d,e;

for (d = 0; d < num_faces; d++)
 {
  sorted_faces[d] = d;
  ztotal[d] = -32000;
  for (e = 0; e < 4; e++)
    ztotal[d]+=points[faces[d].points[e]].z;
  ztotal[d] /= 4;
 }
}

void WORLD::sort_polys(void)
/* Sort those polys using slow bubble sort */
/* There are only about 20 polys max so it probably doesn't matter what
   sorting method you use here. */
{
unsigned d,e,temp;

for (d = 0; d < num_faces-1; d++)
 for (e = d+1; e < num_faces; e++)
   {
    if (ztotal[sorted_faces[e]] < ztotal[sorted_faces[d]])
     {
      temp=sorted_faces[e];
      sorted_faces[e]=sorted_faces[d];
      sorted_faces[d]=temp;
     }
   }
}
# endif
