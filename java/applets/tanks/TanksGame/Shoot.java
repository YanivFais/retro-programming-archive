
import java.awt.*;

class Shoot {
  int x0,x1,y0,y1,XX,YY;
  float V0x,V0y,aX,aY,time;
  final static float Change = 0.2f;
  int speed,angle;
  Color color;
  boolean Line;

  public void init(int dh,Tank t) {
    init(dh,t.getSpeed(),t.getAngle(),t.getX(),t.getY(),t.getColor());
  }
  public void init(int dh,int Speed,int Angle,int x,int y,Color C) {
    angle = Angle;
    speed = Speed;
    color = C;
    x0 = x -10 + (int)(Math.cos(Deg2Rad(angle))*7);
    y0  = dh-y -5- (int)(Math.sin(Deg2Rad(angle))*15);
    XX = x0;
    YY = y0;
    x1 = x0;
    y1 = y0;
    aX = 0;  //wind
    aY = -9.8f; //g-force}
    time = 0;
    V0x =(float)speed*(float)(Math.cos(Deg2Rad(angle)));
    V0y =(float)speed*(float)(Math.sin(Deg2Rad(angle)));
  }

  public void setLine(boolean b) {
    Line = b;
  }
  public void incShoot() {
//  If Screen.Canvas.Pixels[x,y]<>clGreen Then Screen.Canvas.Pixels[x,y]:= clAqua;}
      time = time + Change;
      x0 = x1;
      y0 = y1;
      x1 = XX+(int)(+V0x*time+aX*time*time/2);
      y1 = YY-(int)(((int)V0y*time)+(aY*(time*time))/2);
  }
  public void paint(Graphics g) {
    g.setColor(color);
    if (Line) g.drawLine(x0,y0,x1,y1);
    else {
            g.fillRect(x1,y1,2,2);
            g.setColor(Color.cyan);
            g.fillRect(x0,y0,2,2);
         }

  }

  public int X1() { return x1; };
  public int Y1() { return y1; };
  public int X0() { return x0; };
  public int Y0() { return y0; };
  private double Deg2Rad(int D) {
    return  (double)((double)D / 57.29577);
  }
}
