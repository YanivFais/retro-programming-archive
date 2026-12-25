import java.applet.*;
import java.awt.*;

public class World3D extends Applet implements Runnable {

  Thread runner = null;
  world3DMath  math;
  ViewPoint vp;
  point3D points[];
  object3D objects[];
  face3D faces[];
  int num_points,num_faces,num_objects;


   int sorted_faces[];
   int  ztotal[];  // total z in each face

   int  add  (object3D object)
   {
          object.setBase(this);
          return 1;
   }
   int sub (object3D object)
   {
      if (objects[object.index_object]!=object)
        return -1;
      int i,nm_fcs=object.num_faces,nm_pnts=object.num_points;
      for ( i=object.index_points;i<num_points-nm_pnts;i++)
        points[i] = points[i+nm_pnts]; //copy to new location*/

      num_points -= nm_pnts;

      for (i=object.index_faces;i<num_faces-nm_fcs;i++)
      {
        faces[i] = faces[i+nm_fcs]; //copy to new location*/
        for (int e=0;e<4;e++)
          faces[i].points[e] -= nm_pnts;  //point were moved back
      }

      num_faces -= nm_fcs;

      for (i=object.index_object;i<num_objects-1;i++)
      {
            objects[i] = objects[i+1];  //copy to new location
            // set other objects in WORLD to their new indexes
            object3D o = objects[i];
            o.index_object--;
            o.index_faces  = o.index_faces-nm_fcs;
            o.index_points = o.index_points-nm_pnts;
     }
    num_objects--;
  // got to set up all after 3d objects index_points...
    object.status = 0;
    return 0;
}

int changeNumFaces(int new_faces_num)
{
  face3D[] new_one = new face3D[new_faces_num];
  for (int i=0;i<num_faces;i++)
    new_one[i]=faces[i];
  for (int i=num_faces;i<new_faces_num;i++)
    new_one[i] = new face3D();
  num_faces = new_faces_num;
  faces = new_one;
  int[] new_ztotal = new int[new_faces_num];
  int[] new_sortedfaces = new int[new_faces_num];
  ztotal = new_ztotal;
  sorted_faces = new_sortedfaces;
  return 0;
}
int  changeNumPoints(int new_points_num)
{
  point3D[] new_one = new point3D[new_points_num];
  for (int i=0;i<num_points;i++)
    new_one[i]=points[i];
  for (int i=num_points;i<new_points_num;i++)
    new_one[i] = new point3D();
  num_points = new_points_num;
  points = new_one;
  return 0;
}
int changeNumObjects(int new_objects_num)
{
  object3D[] new_one = new object3D[new_objects_num];
  for (int i=0;i<num_objects;i++)
    new_one[i]=objects[i];
  for (int i=num_objects;i<new_objects_num;i++)
    new_one[i] = new object3D();
  num_objects = new_objects_num;
  objects = new_one;
  return 0;
}
void calculate_depth()
/* Prepare the ztotal array for sorting polygons by z value */
{
  int d,e;

  for (d = 0; d < num_faces; d++)
  {
    sorted_faces[d] = d;
    ztotal[d] = -32000;
    for (e = 0; e < 4; e++)
      ztotal[d]+=points[faces[d].points[e]].z;
    ztotal[d] /= 4;
  }
}

void sort_polys()
/* Sort those polys using slow bubble sort */
/* There are only about 20 polys max so it probably doesn't matter what
   sorting method you use here. */
{
  int d,e,temp;

  for (d = 0; d < num_faces-1; d++)
    for (e = d+1; e < num_faces; e++)
    {
      if (ztotal[sorted_faces[e]] > ztotal[sorted_faces[d]])
      {
        temp=sorted_faces[e];
        sorted_faces[e]=sorted_faces[d];
        sorted_faces[d]=temp;
      }
    }
}
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// rotate_points3d() - rotate number of point3Ds from in to out by Xan,Yan,Zan deg //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void rotate_points3d(int Xan,int Yan,int Zan,point3D inp[],point3D outp[],int number)
{
  int I;
  float X,Y,Z,Xt,Yt,Zt,T;
  for (I=0; I<number; I++) {
    X  = inp[I].x;
    Y  = inp[I].y;
    Z  = inp[I].z;
    Yt = Y*world3DMath.cosf(Xan) - Z*world3DMath.sinf(Xan);
    Zt = Y*world3DMath.sinf(Xan) + Z*world3DMath.cosf(Xan);
    Y = Yt;
    Z = Zt;
//  Next, rotate on the Y axis
    Xt  = X*world3DMath.cosf(Yan) - Z*world3DMath.sinf(Yan);
    Zt  = X*world3DMath.sinf(Yan) + Z*world3DMath.cosf(Yan);
    X   = Xt;
    Z   = Zt;
//  And finally, the Z axis
    Xt  = X*world3DMath.cosf(Zan) - Y*world3DMath.sinf(Zan);
    Yt  = X*world3DMath.sinf(Zan) + Y*world3DMath.cosf(Zan);
    X   = Xt;
    Y   = Yt;
    outp[I].x=(int)X;
    outp[I].y=(int)Y;
    outp[I].z=(int)Z;
  }
}
void copy_points(point3D out[],int number)
{
  for (int i=0;i<num_objects;i++)
    objects[i].copy_points();
}
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// p3d2screen() - takes a 3d point & translate it to screen format (x,y) //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////
void p3d2screen(point3D inp,int x[],int y[])
{
   int temp = inp.z + vp.z();
   if (temp==0) return;
   x[0]= ((256*inp.x) / temp) + vp.x(); //well this is an older version....
   y[0]= ((256*inp.y) / temp) + vp.y();
   float Z=(float)(inp.z*0.002);
   x[0]=(int)(inp.x/Z);
   y[0]=(int)(inp.y/Z);
}
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// set_POINT3D() -                                                         //
// rotates number of POINT3D from in to out by Xan,Yan,Zan and             //
// translate them to screen format (the object is in Xfs,Yfs,Zfs)          //
// (faster than using 2 functions)                                         //
/////////////////////////////////////////////////////////////////////////////
void set_points3d(int Xan,int Yan,int Zan,point3D outp[],int number,int Xfs,int Yfs,int Zfs)
{
//  rotate_points3d(Xan,Yan,Zan,inp,outp,number);
  copy_points(outp,number);
  float temp;
  point3D VP = vp.GetPoint();
  ViewRotate(outp);
  for (int i=0;i<number;i++) {
    outp[i].z = outp[i].z + VP.z;//Zoff;
    if (outp[i].z==0) continue;
    outp[i].x   = ((256*outp[i].x) / outp[i].z) + VP.x +Xfs;
    outp[i].y   = ((256*outp[i].y) / outp[i].z) + VP.y +Yfs;
    outp[i].z+=Zfs;
  }
}

void ViewRotate(point3D inp[])
{
  int i;
  float ang,d;
  point3D temp,VP;
  VP = vp.GetPoint();
  int angle = vp.GetAngle();
   for (i=0;i<num_points;i++)
   {

        temp = inp[i];
        temp.x = VP.x - temp.x;
        temp.y = VP.y - temp.y;
        temp.z = VP.z - temp.z;

        d = (float)Math.sqrt(temp.x*temp.x + temp.z*temp.z);
        ang = (float)Math.atan2( temp.z , temp.x);
        if (ang <0) ang = ang + 2*((float) Math.PI);
//      ang = ang * 180 / ((float)Math.PI);
        ang += angle * Math.PI / 180;
//        ang = (ang - angle)%360;

        temp.x = -((int)(d*Math.cos(ang)))+VP.x;
        temp.y = -temp.y + VP.y;
        temp.z = -((int)(d*Math.sin(ang)))+VP.z;
        inp[i] = temp;
   }
}
public void paint(Graphics screen)
/* Draw all of the polygons in order*/
{
  screen.clearRect(0,0,600,400);
  set_points3d(0,0,0,points,num_points,100,50,50);
  calculate_depth();
  sort_polys();
  int d,e,a;//,Xoff,Yoff,Zoff;
//  vp.GetPoint(Xoff,Zoff,Zoff);
  int[] polyX = new int[4];
  int[] polyY = new int[4];
  for (d = 0; d < num_faces; d++)
  {
    a = sorted_faces[d];
//    if (ztotal[a]>Zoff) continue; //don't draw if he's behind
    for (e = 0; e < 4; e++)  {
      polyX[e] = points[faces[a].points[e]].x;
      polyY[e] = points[faces[a].points[e]].y;
    }
    Color c = new Color(faces[d].color);
    screen.setColor(c);
    screen.fillPolygon(polyX,polyY,4);
  }
}


//  World3D(void) {
//  }
/*   public static void main(String arguments[])
   {

   }*/
   public void init()
   {
     math = new world3DMath();
     vp = new ViewPoint();
     objects = new object3D[1];
     String fname = new String("mycube.3d1");
     object3D o1 = new object3D(fname);
     objects[0] = o1;
     add(o1);

   }
   public boolean keyDown(Event evt,int key)
   {
      if (evt.modifiers==0)
        switch (key) {
          case 54   :
          case Event.RIGHT : vp.incPointX(10); break;
          case 58   :
          case Event.UP : vp.incPointY(-10);break;
          case 52   :
          case Event.LEFT : vp.incPointX(-10);break;
          case 56   :
          case Event.DOWN : vp.incPointY(10);break;
          case 43   : vp.incPointZ(-10);break;
          case 45   :vp.incPointZ(10);break;
          case 1000 :
          case 55   : /*pg up*/;break;
          case 1002 :
          case 57   : /*pg up*/;break;
          case 51   :
          case 1003 : ;break;
          case 49   :
          case 1001 : ;break;
          case 32   : break;
          case 10   : {/*if (runner==null) runner=new Thread(this);runner.start();*/}
        }
        else switch (key) {
          case Event.RIGHT : vp.incAngle(10); break;
          case Event.LEFT :  vp.incAngle(-10); break;
        }
      paint(getGraphics());
      return true;
    }


    public void run() {
      Thread thisThread = Thread.currentThread();
      while (runner==thisThread) {
          try {
            Thread.sleep((long)(10*0.7));
          } catch (InterruptedException e) {};
      }
    }

}

