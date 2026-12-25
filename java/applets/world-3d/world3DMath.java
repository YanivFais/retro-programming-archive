import java.math.*;

public class world3DMath {

  static float Cosinef[] = new float[361],Sinef[] = new float[361];
  static int Cosine[] = new int[361],Sine[] = new int[361];

  static float cosf(int i) { return Cosinef[i]; }
  static float sinf(int i) { return Sinef[i]; }
  static int cos(int i)  {    return Cosine[i];  }
  static int sin(int i)  {    return Sine[i];  }
  void init3d()
  {
          int i;
          float f=0,r = (float) Math.PI /180;
          for (i=0;i<361;i++,f=f+r) {
        	Cosinef[i]  = (float)Math.cos(f);
        	Sinef[i]  = (float)Math.sin(f);
                Cosine[i]  = (int)Math.round(Math.cos(f)*128);
        	Sine[i]  = (int)Math.round(Math.sin(f)*128);
          }
  }
  world3DMath()
  {
    init3d();
  }
// rad() - This calculates the degrees of an angle.                        //
  float rad(float theta) {
        return (float)((theta * Math.PI)/180);
  }
// sgn() - This checks the sign of an integer and returns a 1, -1, or 0.   //
  int sgn (int a) {

        if (a > 0)  return +1;
          if (a < 0)  return -1;
          return 0;
  }
// inv_sin() - return angle (degrees) from a given sinos                   //
  int inv_sin(float sinos)
  {
          int i,a=0,top=90,down=0;
          if (sinos<0) {
            top=270; down=180;
            for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
               if (Sinef[i]<sinos) top=i+1;
               if (Sinef[i]>sinos) down=i+1;
               if (Sinef[i]==sinos) return i;
            }
          }
          else {
            for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
              if (Sinef[i]>sinos) top=i+1;
              if (Sinef[i]<sinos) down=i+1;
              if (Sinef[i]==sinos) return i;
            }
          }
          return i;
  }
// inv_cos() - return angle (degrees) from a given cosinos                 //
  int inv_cos(float cosinos)
  {
          int i,a=0,top=90,down=0;
          if (cosinos<0) {
            top=180; down=90;
            for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
               if (Cosinef[i]>cosinos) top=i+1;
               if (Cosinef[i]<cosinos) down=i+1;
               if (Cosinef[i]==cosinos) return i;
            }
          }
          else {
            for (i=(top+down)/2;(top-down>1)&&(a<top);i=(top+down)/2,a++) {
              if (Cosinef[i]<cosinos) top=i+1;
              if (Cosinef[i]>cosinos) down=i+1;
              if (Cosinef[i]==cosinos) return i;
            }
          }
          return i;
  }
}
