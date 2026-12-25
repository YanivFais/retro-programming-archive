# ifndef ___OBJECT3D_H
# define ___OBJECT3D_H

OBJECT3D::OBJECT3D (char *fname) /* Loads a 3D object file */
{
  int i,e,k;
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
    fscanf(objfile,"%i %i %i %i \n",&points[i].x, &points[i].y,&points[i].z,&k);
  /* Number of faces in this object */
  fscanf(objfile,"\n%i\n",&num_faces);
  faces=(FACE *)malloc(num_faces*sizeof(FACE));
  for (i = 0; i < num_faces; i++) {
    for (e = 0; e < 4; e++) {  // only 4 points in a face
       fscanf(objfile,"%i ",&faces[i].points[e]);
       faces[i].points[e]--;
    }
    fscanf(objfile,"%i %i\n", &faces[i].type, &faces[i].color);
  }
  fclose(objfile);
  status = OBJ_INITED;
  init3d();
}

int OBJECT3D::operator () (WORLD&BaseSet)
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



int OBJECT3D::operator -- ()
{
  OBJECT3D * o = this;
  (*Base)-=*o;
  return status;
};


void OBJECT3D::rotate(int x,int y,int z) // Rotates the object
{
  if (status!=OBJ_IN_WORLD) return;
  rotate_points3d(x,y,z,points,&(*Base).points[index_points],num_points);
}
void OBJECT3D::screen(void)
{  // rotates all points (degrees)
  if (status!=OBJ_IN_WORLD) return;
  set_points3d(&(*Base).points[index_points],&(*Base).points[index_points],num_points,Xofs,Yofs,Zofs);
}

#endif