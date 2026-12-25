import java.awt.*;

class PaintBoard extends Canvas {
  final static byte tpX = 1;
  final static byte tpO = 2;
  final static byte tpN = 0;
  byte [][] Board;
  int X,Y;
  public void setBoard(byte [][]B) { Board=B; }

  public void paint(Graphics g) {
  	Dimension d = getSize();
  	g.setColor(Color.black);
  	int xoff = d.width / 3;
  	int yoff = d.height / 3;
  	g.drawLine(xoff, 0, xoff, d.height);
  	g.drawLine(2*xoff, 0, 2*xoff, d.height);
  	g.drawLine(0, yoff, d.width, yoff);
  	g.drawLine(0, 2*yoff, d.width, 2*yoff);
    for (int y=0;y<3;y++)
      for (int x=0;x<3;x++) {
        switch (Board[y][x]) {
          case tpX : {
            g.drawLine(x*xoff,y*yoff,(x+1)*xoff,(y+1)*yoff);
            g.drawLine((x+1)*xoff,y*yoff,x*xoff,(y+1)*yoff);
            break;
          }
          case tpO : {
            g.drawOval(x*xoff+1,y*yoff+1,xoff-1,yoff-1);
          }
        }
      }
  }
  public boolean mouseUp(Event Evt,int x,int y) {
    X = x;
    Y = y;
    return false;
  }
}