/*
  This file is suppose to simulate the computer's tank
  it's not suppose to be good (after all we can use simple physics)
  so it uses random -- (hoping to hit sometime),it dismisses any mountains...
*/
import java.util.Random;
import java.util.Date;

class playComputer {
  private int Angle,Speed,X,Y,alpha,v;
  private double t=0;
  void init(int Xfrom,int Yfrom,int Xto,int Yto) {
    X = Xto-Xfrom;
    Y = Yto-Yfrom;
    int ISpeed = 0;
    do {
      ISpeed +=1;
      Angle = 0;
      if (X<0) Angle = 90;
      t = 0;
      do {
        Angle += 1;
        Speed = ISpeed;
        double delta = (Speed*Speed)*Sin(Angle)*Sin(Angle)-2*9.8f*Y;
        if (delta>=0) {
          t = Speed * Sin(Angle) + Math.sqrt(delta);
          t/=9.8f;
          int Xx = (int)( Speed*Cos(Angle)*t);
          if (Xx-X!=0) t = 0; // no hit
        }
       } while ((t<=0)&&(Angle<180));
     } while ((t<=0)&&(Speed<1000));
     System.out.println("found "+Speed+","+Angle);
     v = Speed;
     alpha = Angle;
  }
  void Think() {
     Date theDate = new Date();
     Random R=new Random(theDate.getTime());
     alpha = Angle;
     v = Speed - 10;
     v+=R.nextFloat()*20;
  }
  int getAngle() { return alpha; }
  int getSpeed() { return v; }
  private double Deg2Rad(int D) {
    return  (double)((double)D / 57.29577);
  }
  private double Sin(int D) {
    return Math.sin((double)D / 57.29577);
  }
  private double Cos(int D) {
    return Math.cos((double)D / 57.29577);
  }
}
