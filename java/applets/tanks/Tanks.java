import java.util.Random;
import java.util.Date;
import java.awt.*;
import java.awt.image.*;
import java.applet.*;


public class Tanks extends Applet implements Runnable{
    final static float Change = 0.1f;
    Thread runner=null;
    Label lblSpeed=new Label("Speed:          ");
    Label lblAngle = new Label("Angle:     "), lblName = new Label("AAAAAAAAAA");
    Checkbox cbLine=new Checkbox();
    Button btnRefresh=new Button("Refresh"), btnNew = new Button("New Game");
    int[] scrInfo = new int[1201];
    Tank a, b;
    byte Turn=1, Win;
    boolean DrawLine=true, InShoot = false;
    Dimension dime=size();
    Shoot s=new Shoot();

     public void init() {
       btnNew.setBackground(Color.cyan);
       lblName.setBackground(Color.cyan);
       lblSpeed.setBackground(Color.cyan);
       lblAngle.setBackground(Color.cyan);
       btnRefresh.setBackground(Color.cyan);
       cbLine.setBackground(Color.cyan);
       add(btnNew);
       add(lblName);
       add(lblSpeed);
       add(lblAngle);
       add(cbLine);
       add(btnRefresh);
       initGame();
       DrawLine = true;
       s.setLine(DrawLine);
       cbLine.setState(DrawLine);
       InShoot = false;
       requestFocus();
     }
     public void initGame() {
      CreateScreen();
      initTroops();
      Turn = 1;
      Win = 0;
      repaint();
    }

    public void initTroops() {
      Dimension D=size();
      Random R = new Random(34567);
      int aX = (int)(R.nextDouble()*D.width)-15;
      a = new Tank(aX,scrInfo[aX],75,45,"Ginges Han",Color.yellow,D);
          aX = (int)(R.nextDouble()*D.width)-15;
      b = new Tank(aX,scrInfo[aX],75,45,"Mau",Color.red,D);
    }

    private void CreateScreen() {
      int a,ai,b,i,hgt;
      i = 0;
      Date theDate = new Date();
      Random R=new Random(theDate.getTime());
      hgt = (int)(R.nextDouble()*200)+100;
      do {
        a = (int)(R.nextDouble()*5)+1;
        b = (int)(R.nextDouble()*5)-2;
        ai = 0;
        do {
          hgt+=b;
          if (hgt<50) hgt = 50;
          if (hgt>(size().height-75)) hgt = size().height-75;
          scrInfo[i] = hgt;
          i++;
          ai++;
        } while ((ai!=a*5)&&(i<1200));
      } while (i<1200);
    }

    public void paint(Graphics g) {
      int i,T ;
      g.setColor(Color.cyan);
      Dimension d = size();
      if (d!=dime) {
        a.setSize(d);
        b.setSize(d);
        dime = d;
      }
      g.fillRect(0,0,d.width,d.height);
      T = d.height;
      g.setColor(Color.green);
      for (i = 0;i<d.width;i++)
      {
        g.drawLine(i,T,i,T-scrInfo[i]);
      }
      a.paint(g);
      b.paint(g);
      Tank t;
      t = (Turn==1) ? a : b ;
      lblSpeed.setText("Speed :"+String.valueOf(t.getSpeed()));
      lblAngle.setText("Angle :"+String.valueOf(t.getAngle()));
      lblName.setBackground(t.color);
      lblName.setText(t.name);
    }

    public boolean keyDown(Event evt,int key) {
      if (!InShoot) {
        Tank t;
        if (Turn==1) t = a; else t = b;
         t.drawTank(Color.cyan,getGraphics());
        switch (key) {
          case 54   :
          case 1007 : t.incAngle(1); break;
          case 58   :
          case 1004 : t.incSpeed(1);break;
          case 52   :
          case 1006 : t.incAngle(-1);break;
          case 56   :
          case 1005 : t.incSpeed(-1);break;
          case 43   : t.incAngle(10);break;
          case 45   : t.incAngle(-10);break;
          case 1000 :
          case 55   : t.incSpeed(-10000);break;
          case 1002 :
          case 57   : t.incSpeed(10);break;
          case 51   :
          case 1003 : t.incSpeed(-10);break;
          case 49   :
          case 1001 : t.incSpeed(10000);break;
          case 32   :
          case 10   : {
                        s.init(size().height,t.getSpeed(),t.getAngle(),t.getX(),t.getY(),t.getColor());
                        InShoot = true;
                        if (runner==null)
                           runner=new Thread(this);
                           runner.start();
                      }
        }
        lblSpeed.setText("Speed :"+String.valueOf(t.getSpeed()));
        lblAngle.setText("Angle :"+String.valueOf(t.getAngle()));
        t.paint(getGraphics());
      }
      return true;
    }

    public void stop() {
      if (runner!=null)
        runner = null;
      InShoot = false;
      if (Turn==1) Turn=2;else Turn=1;
      Tank t = (Turn==1) ? a : b;
      lblSpeed.setText("Speed :"+String.valueOf(t.getSpeed()));
      lblAngle.setText("Angle :"+String.valueOf(t.getAngle()));
      lblName.setBackground(t.color);
      lblName.setText(t.name);
      if (Win!=0) {
       Object arg  = getParent();
        while (!(arg instanceof Frame))
          arg = ((Component)arg).getParent();
        t = (Turn==1) ? b : a;
        GameOver go = new GameOver((Frame)arg,"   "+t.Name()+"  Wins!!!");
        Win=0;
        initGame();
      }
    }

    public void run() {
      Thread thisThread = Thread.currentThread();
      while (runner==thisThread) {
        if (InShoot) {
          s.incShoot();
          s.paint(getGraphics());
          Tank t = (Turn==1) ? b : a;
          int X1 = t.getX();
          int Y1 = t.getY();
          if (lineCheck(s.X1(),s.Y1(),s.X0(),s.Y0(),X1,size().height-Y1))
            Win=Turn;
          if ((s.X1()>X1-10)&&(s.X1()<X1)&&(s.Y1()>Y1-10)&&(s.Y1()<Y1)) {
            Win=Turn;
            stop();
          }
          if ((s.X1()<0)||(s.X1()>size().width)||(s.Y1()>(size().height-scrInfo[s.X1()]))) stop();
          try {
            Thread.sleep((long)(Change*1000*0.7));
          } catch (InterruptedException e) {};
        }
      }
    }

  private boolean lineCheck (int x1,int y1,int x2,int y2,int cx,int cy) {
    int rvl,d, ax, ay, sx, sy, dx, dy ;
    rvl = 0;
    dx = x2-x1;
    ax = Math.abs (dx) << 1; if (dx<0) sx=-1;else sx=1;
    dy = y2-y1;
    ay = Math.abs (dy) << 1; if (dy<0) sy=-1;else sy=1;
    if (ax>ay) {
      d=ay-(ax >> 1);
      while (x1!=x2) {
        if (d>=0) { y1+=sy; d-=ax; }
        x1+=sx;
        d+=ay;
        if ((x1>cx-10)&&(x1<cx)&&(y1>cy-10)&&(y1<cy)) return true;
      }
    }
    else {
      d=ax-(ay >> 1);
      while (y1!=y2) {
        if (d>=0) { (x1+=sx); d-=ay; }
        (y1+=sy);
        (d+=ax);
        if ((x1>cx-10)&&(x1<cx)&&(y1>cy-10)&&(y1<cy)) return true;
      }
    }
    return false;
  }
  public boolean action(Event evt,Object arg) {
    if (evt.target instanceof Button) {
      String str = (String) arg;
      if (str=="New Game") initGame();
      else if (str=="Refresh") repaint();
      return true;
    }
    if (evt.target instanceof Checkbox) {
      DrawLine = (!DrawLine);
      s.setLine(DrawLine);
      return true;
    }
    requestFocus();
    return false;
  }
}




  class GameOver extends Dialog {
    Button OK;
    GameOver(Frame frame,String S1) {
      super(frame,S1,true);
      OK = new Button("OK");
      add("Center",OK);
      resize(250,100);
      show();
    }
    public boolean action(Event evt,Object arg) {
      if (evt.target instanceof Button) {
        String label = (String) arg;
        if (label.equals("OK")) {
          hide();
          return true;
        }
      }
      return false;
    }
    public Insets insets() {
      return new Insets(30,50,50,50);
    }
  }
