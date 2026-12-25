import java.io.*;

/*OBJ_NOT_INITED =0;
OBJ_INITED     =1;
OBJ_IN_WORLD   =2;
OBJ_NO_MEM    =-1;*/

class object3D {

   int status;
   int num_points,index_points,num_faces,index_faces,index_object;
   point3D location,ang;//int Xofs,Yofs,Zofs;  // origin of object3D points
   World3D Base;  // in which WORLD is he...
   private point3D  points[]; //object's points
   face3D faces[]; //object's faces

   object3D()
   {
     status = 0;
   }
   object3D(String fname)  //must be from a file
   {
     load(fname);
   }
   void load(String fname)
   {
     try
     {
             FileReader text = new FileReader(fname);
             BufferedReader buff = new BufferedReader(text);
             String f = new String();
              f = buff.readLine();
             num_points = Integer.valueOf(buff.readLine()).intValue();
             points = new point3D[num_points];
             for (int i=0;i<num_points;i++)
             {
               points[i] = new point3D();
               points[i].x = Integer.valueOf(buff.readLine()).intValue();
               points[i].y = Integer.valueOf(buff.readLine()).intValue();
               points[i].z = Integer.valueOf(buff.readLine()).intValue();
             }

             num_faces = Integer.valueOf(buff.readLine()).intValue();
             faces = new face3D[num_faces];
             for (int i=0;i<num_faces;i++)
             {
               faces[i] = new face3D();
               faces[i].points[0] = Integer.valueOf(buff.readLine()).intValue();
               faces[i].points[1] = Integer.valueOf(buff.readLine()).intValue();
               faces[i].points[2] = Integer.valueOf(buff.readLine()).intValue();
               faces[i].points[3] = Integer.valueOf(buff.readLine()).intValue();
               faces[i].type = Integer.valueOf(buff.readLine()).intValue();
               faces[i].color = Integer.valueOf(buff.readLine()).intValue();
             }
        buff.close();
     } catch (IOException e) {
       System.out.println("Error - " + e.toString());
     }
     status = 1;
   }

/*   int operator -- ();  // take him out of WORLD
   int operator () (World3D&BaseSet); /* Set's object in world */
//   void rotate(int x,int y,int z);  // rotates all points (degrees)
/*   void get_place(int&Xfs,int&Yfs,int&Zfs) { Xfs=Xofs;Yfs=Yofs;Zfs=Zofs; };
   void place(int Xfs,int Yfs,int Zfs) { Xofs=Xfs;Yofs=Yfs;Zofs=Zfs; };
   void angls(int&Xng,int&Yng,int&Zng) {};
};*/

/*object3D (char *fname) /* Loads a 3D object file */
/*{
  int i,e;
  FILE *objfile;
  char blank[80];
  objfile=fopen(fname,"rt");
  fscanf(objfile,"%s %s %s %s %s\n",blank,blank,blank,blank,blank);
  fscanf(objfile,"%i\n",&num_points); /* Number of points in this object */
/*  points=(POINT3D *)malloc(num_points*sizeof(POINT3D));
  if (points==NULL) {
    status = OBJ_NO_MEM;
    return;
  }
  /* Load the points */
 /* for (i = 0; i < num_points; i++)
    fscanf(objfile,"%i %i %i \n",&points[i].x, &points[i].y,&points[i].z);
  /* Number of faces in this object */
 /* fscanf(objfile,"\n%i\n",&num_faces);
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
} */

int setBase (World3D BaseSet)
{
  if ((status==2)||(status==-1)) return status;
  Base = BaseSet; //set the base
  index_points = Base.num_points;
  index_faces  = Base.num_faces;
  index_object = Base.num_objects;
  // update here !!!!!
  Base.changeNumFaces(Base.num_faces+num_faces);
  Base.changeNumPoints(Base.num_points+num_points);
  Base.changeNumObjects(Base.num_objects+1);
  for (int i = 0;i < num_points; i++)
    Base.points[index_points+i] = new point3D();

  copy_points();
  for (int i = 0; i < num_faces; i++) {
      Base.faces[i+index_faces] = faces[i];
      for (int e=0;e<4;e++)
        Base.faces[i+index_faces].points[e] += index_points;
  }
  Base.objects[index_object] = this;
  status = 2;
  return status;
}
void copy_points()
{
  for (int i = 0;i < num_points; i++)
  {
    Base.points[index_points+i] = new point3D();
    int x = points[i].x;
    int y = points[i].y;
    int z = points[i].z;

    Base.points[index_points+i].x = x;
    Base.points[index_points+i].y = y;
    Base.points[index_points+i].z = z;
  }
}


/*int operator -- ()
{
  object3D * o = this;
  (*Base)-=*o;
  return status;
} */


/*void object3D::rotate(int x,int y,int z) // Rotates the object
{
  if (status!=OBJ_IN_WORLD) return;
  set_points3d(x,y,z,points,&(*Base).points[index_points],num_points,Xofs,Yofs,Zofs);
} */

}