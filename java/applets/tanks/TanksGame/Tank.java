
import java.awt.*;

class Tank {
  Dimension d;
  int x,y,speed,angle ;
  String name;
  Color color;
  Tank(int X,int Y,int Speed,int Angle,String N,Color C,Dimension S) {
    x=X;y=Y;speed=Speed;angle=Angle;name=N;color=C;d=S;
  }

  private double Deg2Rad(int D) {
    return  (double)((double)D / 57.29577);
  }

  public int getSpeed() { return speed; }
  public int getAngle() { return angle; }
  public int getX() { return x; };
  public int getY() { return y; };
  public String getName() { return name; };
  public void setName(String N) { name=N; };
  public Color getColor() { return color; };
  public void setVars(int Speed,int Angle) { speed = Speed; angle=Angle; };
  public void setSize(Dimension S) {
     d = S;
  }

  public void paint(Graphics g) {
    drawTank(color,g);
  }

  public void drawTank(Graphics g) { drawTank(color,g); }

  public void drawTank(Color C,Graphics g) {
    int Tp = d.height;
    g.setColor(C);
    g.fillRect(x-10,Tp-y-5,10,5);
    double f = Math.cos(Deg2Rad(angle));
    int L = x-10+ (int)(Math.cos(Deg2Rad(angle))*(float)7);
          f = Math.sin(Deg2Rad(angle));
    int T = Tp-y-5- (int)(f*(float)15);
    g.drawLine(L,T,x-10,Tp-y-5);
  }
  public void incAngle(int i) {
    if ((angle+i<=180)&(angle+i>=0)) angle+=i;
    else if (angle+i>180) angle=180;
    else if (angle+i<0) angle=0;
  }
  public void incSpeed(int i) {
    if ((speed+i<=10000)&(speed+i>=0)) speed+=i;
    else if (speed+i>10000) speed=10000;
    else if (speed+i<0) speed=0;
  }

}
