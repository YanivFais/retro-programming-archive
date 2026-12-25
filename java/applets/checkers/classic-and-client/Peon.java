import java.awt.*;
import java.io.*;
import java.awt.event.*;

public class Peon extends Component {
  Color color;
  int y, x;
  boolean queen=false;
  boolean alive=true;

  Peon() {
  }

  Peon(int y,int x,Color color) {
    this.y = y;
    this.x = x;
    this.color = color;
  }

  void movePeon(int y,int x) {
    this.y = y;
    this.x = x;
  }

  public void paint(Graphics g) {
    if (alive) {
      g.setColor(color);
      g.fillArc(10+x*40+5,10+y*40+5,30,30,0,360);
      if (queen) {
        g.setColor(Color.gray);
        g.drawArc(10+x*40+10,10+y*40+10,25,25,0,360);
      }
//      System.out.println("painting peon");
    }
  }
  public static void draw(Graphics g,int x,int y,Color color,boolean fill) {
    g.setColor(color);
    if (fill) g.fillArc(10+x*40,10+y*40  ,40,40,0,360);
    else      g.fillArc(10+x*40,10+y*40+5,40,30,0,360);
//    System.out.println("painting peon-new");
  }

  void setQueen(boolean Q) { queen = Q; };

  boolean getQueen() { return queen; };

  void kill() { alive = false; };
}
