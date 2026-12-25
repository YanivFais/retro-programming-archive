

/*
  void rotate_points3d(int Xan,int Yan,int Zan,POINT3D * in,POINT3D*out,unsigned number);
  void p3d2screen(POINT3D in,int&x,int&y);
  void set_points3d(int Xan,int Yan,int Zan,POINT3D * in,POINT3D * out,unsigned number,int Xfs,int Yfs,int Zfs);
  //GLOBALS (DATA)

  int startx[200],endx[200];  // polygon start point and end point for each y..

  // VIEW_POINT class (needs global data & functions )
  */

public class ViewPoint {
       point3D point;
       int A,B,C;
       int angle;//added
       float ca,cb,cc,sa,sb,sc;
       float [][] Data = new float[3][3];

       ViewPoint()
       {
           point = new point3D();
           point3D p = new point3D();
           p.x = 160;
           p.y = 100;
           p.z = 200;
           angle = 0;
           SetPoint(p);
       }
       void SetPoint(point3D p)
       {
         point.x = p.x;
         point.y = p.y;
         point.z = p.z;
         SetMatrix();
       }
       void SetPoint(int x,int y,int z)
       {
         point.x = x;
         point.y = y;
         point.z = z;
         SetMatrix();
       }
       void incPointX(int x)
       {
         point.x += x;
         SetMatrix();
       }
       void incPointY(int y)
       {
         point.y += y;
         SetMatrix();
       }
       void incPointZ(int z)
       {
         point.z += z;
         SetMatrix();
       }
       point3D GetPoint()
       {
         return point;
       }
       void SetAngle(int LR,int UD,int LRtilt)
       {
         A=LR;B=UD;C=LRtilt; SetMatrix();
       }
       void GetAngle(int LR[],int UD[],int LRtilt[])
       {
         LR[0]=A;
         UD[0]=B;
         LRtilt[0]=C;
       }
       int GetAngle() { return angle; };
       void SetAngle(int ang) { angle = ang; }
       void incAngle(int ang) { angle += ang;}
       int  x() { return point.x; }
       int  y() { return point.y; }
       int  z() { return point.z; }

       float GetData(int x,int y) {return Data[x][y]; };
       void SetMatrix()
       {
          sa = world3DMath.sinf(A);
          sb = world3DMath.sinf(B);
          sc = world3DMath.sinf(C);
          ca = world3DMath.cosf(A);
          cb = world3DMath.cosf(B);
          cc = world3DMath.cosf(C);
          Data[0][0] = cc*ca + sc*sb*sa;
          Data[1][0] = -sc*cb;
          Data[2][0] = sc*sb*ca - cc*sa;
          Data[0][1] = sc*ca - cc*sb*sa;
          Data[1][1] = cc*cb;
          Data[2][1] = -cc*sb*ca - sc*sa;
          Data[0][2] = cb*sa;
          Data[1][2] = sb;
          Data[2][2] = cb*ca;
        }

}




