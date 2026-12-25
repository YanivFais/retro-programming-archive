# ifndef WORLD___H
# define WORLD___H

# include <mem.h>
# include <alloc.h>
# include "graph3d.h"

class WORLD {
       protected:

	friend OBJECT3D;  // NOTICE !!!
	friend CBALL;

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
	int  operator -= (OBJECT3D&object);
	int  operator += (OBJECT3D&object);
      };

# endif
