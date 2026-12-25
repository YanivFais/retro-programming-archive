import java.applet.*;
import java.awt.*;
import borland.jbcl.control.*;
import java.awt.event.*;
import borland.jbcl.layout.*;

public class Checkers extends Applet{
  final static int White = -1;
  final static int Red = 1;
  final byte RedQueen = 10;
  final byte WhiteQueen = -10;
  final byte No = 0;
  final boolean InMove = true;
  final boolean NoMove = false;
  final boolean Pion  = false;
  final boolean Queen = true;
  Peon r00 = new Peon();
  Peon r01 = new Peon();
  Peon r02 = new Peon();
  Peon r03 = new Peon();
  Peon r10 = new Peon();
  Peon r11 = new Peon();
  Peon r12 = new Peon();
  Peon r13 = new Peon();
  Peon r20 = new Peon();
  Peon r21 = new Peon();
  Peon r22 = new Peon();
  Peon r23 = new Peon();
  Peon w00 = new Peon();
  Peon w01 = new Peon();
  Peon w02 = new Peon();
  Peon w03 = new Peon();
  Peon w10 = new Peon();
  Peon w11 = new Peon();
  Peon w12 = new Peon();
  Peon w13 = new Peon();
  Peon w20 = new Peon();
  Peon w21 = new Peon();
  Peon w22 = new Peon();
  Peon w23 = new Peon();
  XYLayout xYLayout1 = new XYLayout();
  Peon[][] pins = new Peon[8][8];
  boolean InGame;
  Table table = new Table();
  TMove Move=new TMove();
  playComputer CPU;
  int WhoBegins;
  int Turn,CMust;
  int NumPlayers;
  int Px,Py;

  public void paint(Graphics g) {
    System.out.println("painting main");
    g.setColor(Color.black);
    g.drawRect(9,9,8*40+2,8*40+2);
    for (int y=0;y<8;y++)
      for (int x=0;x<8;x++) {
        if ((x+y)%2==1) g.setColor(Color.white);else g.setColor(Color.black);
        g.fillRect(x*40+10,y*40+10,40,40);
        if (pins[y][x]!=null) {
            Peon p = pins[y][x];
            p.paint(g);
        }
      }
    if ((Move.Status==InMove)&&(table.checkMove(Move)>=0)) {
      Color color = new Color(0,0,0);
      if (Move.Who==Red) color=Color.red;else color=Color.white;
      Peon.draw(this.getGraphics(),Move.X,Move.Y,color,false);
      Peon.draw(this.getGraphics(),Move.Where.X,Move.Where.Y,color,true);
      TWhere PW = Move.WhereHead;
      int j=Move.Count;
      if (Move.Who>=Red) g.setColor(Color.red);else g.setColor(Color.white);
      while (j>1) {
        if (PW!=null) {
          g.drawRect(PW.X*40+11,PW.Y*40+11,37,37);
          PW = PW.Next;
        }
        j--;
      }
    }
  }

  public void init() {
    this.setSize(500,500);
    r00 = new Peon((int)0,(int)0,Color.red);
    r01 = new Peon((int)0,(int)2,Color.red);
    r02 = new Peon((int)0,(int)4,Color.red);
    r03 = new Peon((int)0,(int)6,Color.red);
    r10 = new Peon((int)1,(int)1,Color.red);
    r11 = new Peon((int)1,(int)3,Color.red);
    r12 = new Peon((int)1,(int)5,Color.red);
    r13 = new Peon((int)1,(int)7,Color.red);
    r20 = new Peon((int)2,(int)0,Color.red);
    r21 = new Peon((int)2,(int)2,Color.red);
    r22 = new Peon((int)2,(int)4,Color.red);
    r23 = new Peon((int)2,(int)6,Color.red);
    w00 = new Peon((int)5,(int)1,Color.white);
    w01 = new Peon((int)5,(int)3,Color.white);
    w02 = new Peon((int)5,(int)5,Color.white);
    w03 = new Peon((int)5,(int)7,Color.white);
    w10 = new Peon((int)6,(int)0,Color.white);
    w11 = new Peon((int)6,(int)2,Color.white);
    w12 = new Peon((int)6,(int)4,Color.white);
    w13 = new Peon((int)6,(int)6,Color.white);
    w20 = new Peon((int)7,(int)1,Color.white);
    w21 = new Peon((int)7,(int)3,Color.white);
    w22 = new Peon((int)7,(int)5,Color.white);
    w23 = new Peon((int)7,(int)7,Color.white);
    pins[0][0] = r00;
    pins[0][2] = r01;
    pins[0][4] = r02;
    pins[0][6] = r03;
    pins[1][1] = r10;
    pins[1][3] = r11;
    pins[1][5] = r12;
    pins[1][7] = r13;
    pins[2][0] = r20;
    pins[2][2] = r21;
    pins[2][4] = r22;
    pins[2][6] = r23;
    pins[5][1] = w00;
    pins[5][3] = w01;
    pins[5][5] = w02;
    pins[5][7] = w03;
    pins[6][0] = w10;
    pins[6][2] = w11;
    pins[6][4] = w12;
    pins[6][6] = w13;
    pins[7][1] = w20;
    pins[7][3] = w21;
    pins[7][5] = w22;
    pins[7][7] = w23;
    try  {
      jbInit();
    }
    catch (Exception e) {
      e.printStackTrace();
    }
    WhoBegins =  Red;
    Turn = 1;
    NumPlayers = 1;
    Move.Where = new TWhere();
//    New(Move.Where); Move.Where.Next = Nil;
    Move.WhereHead = Move.Where;
    Move.Count =1;
    CMust = table.checkMust(WhoBegins);
  }


  public Checkers() {
    try  {
      jbInit();
    }
    catch (Exception e) {
      e.printStackTrace();
    }
  }

  private void jbInit() throws Exception {
    this.setLayout(xYLayout1);
    this.add(r00,new XYConstraints(10+0*40, 10+0*40, 40, 40));
    this.add(r01,new XYConstraints(10+2*40, 10+0*40, 40, 40));
    this.add(r02,new XYConstraints(10+4*40, 10+0*40, 40, 40));
    this.add(r03,new XYConstraints(10+6*40, 10+0*40, 40, 40));
    this.add(r10,new XYConstraints(10+1*40, 10+1*40, 40, 40));
    this.add(r11,new XYConstraints(10+3*40, 10+1*40, 40, 40));
    this.add(r12,new XYConstraints(10+5*40, 10+1*40, 40, 40));
    this.add(r13,new XYConstraints(10+7*40, 10+1*40, 40, 40));
    this.add(r20,new XYConstraints(10+0*40, 10+2*40, 40, 40));
    this.add(r21,new XYConstraints(10+2*40, 10+2*40, 40, 40));
    this.add(r22,new XYConstraints(10+4*40, 10+2*40, 40, 40));
    this.add(r23,new XYConstraints(10+6*40, 10+2*40, 40, 40));
    this.add(w00,new XYConstraints(10+1*40, 10+5*40, 40, 40));
    this.add(w01,new XYConstraints(10+3*40, 10+5*40, 40, 40));
    this.add(w02,new XYConstraints(10+5*40, 10+5*40, 40, 40));
    this.add(w03,new XYConstraints(10+7*40, 10+5*40, 40, 40));
    this.add(w10,new XYConstraints(10+0*40, 10+6*40, 40, 40));
    this.add(w11,new XYConstraints(10+2*40, 10+6*40, 40, 40));
    this.add(w12,new XYConstraints(10+4*40, 10+6*40, 40, 40));
    this.add(w13,new XYConstraints(10+6*40, 10+6*40, 40, 40));
    this.add(w20,new XYConstraints(10+1*40, 10+7*40, 40, 40));
    this.add(w21,new XYConstraints(10+3*40, 10+7*40, 40, 40));
    this.add(w22,new XYConstraints(10+5*40, 10+7*40, 40, 40));
    this.add(w23,new XYConstraints(10+7*40, 10+7*40, 40, 40));
  }

  public boolean mouseUp(Event Evt,int x,int y) {
    x-=10;x/=40;
    y-=10;y/=40;
    System.out.println("mU-main "+y+","+x);
//    Move.Status = NoMove;
    return false;
  }
  public boolean mouseMove(Event Evt,int x,int y) {
    x-=10;x/=40;
    y-=10;y/=40;
    System.out.println("mM-main "+y+","+x);
    Move.Where.X = x;
    Move.Where.Y = y;
    if (Move.Status==InMove) {
//      System.out.println("mM-main OK"+y+","+x);
      Graphics g = getGraphics();
      Peon.draw(g,Px,Py,Color.black,true);
      TWhere PW = Move.WhereHead;
      int j=Move.Count;
      if (Move.Who>=Red) g.setColor(Color.red);else g.setColor(Color.white);
      while (j>1) {
        if (PW!=null) {
          g.drawRect(PW.X*40+11,PW.Y*40+11,37,37);
          PW = PW.Next;
        }
        j--;
      }
      if (table.checkMove(Move)>=0) {
        System.out.println("mM-main OK-can move"+y+","+x);
        Peon.draw(g,Move.X,Move.Y,Color.black,true);
        Color color = new Color(0,0,0);
        if (Move.Who==Red) color=Color.red;else color=Color.white;
        Peon.draw(g,Move.X,Move.Y,color,false);
        Peon.draw(g,Move.Where.X,Move.Where.Y,color,true);
        Px = x;
        Py = y;
      }
    }
    return false;
  }
  public boolean mouseDown(Event Evt,int x,int y) {
    x-=10;x/=40;
    y-=10;y/=40;
    int Who = table.get(y,x);
    System.out.println("mD-main "+y+","+x+" "+Evt.metaDown()+" "+Who);
    if ((Move.Status==InMove)&&(Evt.metaDown()==true))
      eatMore(x,y);
    else if (Move.Status==NoMove) {
      if ((Who<=White)&&(NumPlayers==2)) {
        if  ((WhoBegins==White)&&((Turn % 2)==1)
          ||(WhoBegins==Red)   &&((Turn % 2)==0))
             this.startMove(x,y);
       }
      else if (Who>=Red){  //(Who>=Red) {
        if ((WhoBegins==White)&&((Turn % 2)==0)
          ||(WhoBegins==Red)  &&((Turn % 2)==1))
             this.startMove(x,y);
       }
//      else Not your move;
    }
    else this.makeMove(x,y);
    return true;
  }

  void startMove(int x,int y) {
    if ((Move.Status == NoMove))  {
      Move.Status = InMove;
      Move.X = x;
      Move.Y = y;
      Move.Who = table.get(y,x);
      Px = x;
      Py = y;
      Move.Count = 1;
    }
  }

  void makeMove(int X, int Y) {
    TWhere PEat,PEatHead;
    int R;
    byte B=0;
    if (Move.Status == InMove) {
      TWhere PW = Move.WhereHead;
      int j=Move.Count;
      while (j>2) {
        PW = PW.Next;
        j--;
      }
      if (((X==PW.X) && (Y==PW.Y)&&(Move.Count>1)) || ((X==Move.X)&&(Y==Move.Y)&&(Move.Count==1))) {  // cancel last move - or go back (eat less)
        System.out.println("canceling move");
        if ((--Move.Count)==0) Move.Status =  NoMove;//(*Cancel The Move*)
        Move.Where = PW;
        Move.Where.Next = null;
/*      PW = Move.WhereHead;  // not sure why need  this \/ ??
        do {
          X = PW.X;
          Y = PW.Y;
          PW = PW.Next;
          --(Move.Count);
        } while (Move.Count!=0);*/
        repaint();
        return;
      }
      Move.Where.X = X;
      Move.Where.Y = Y;
      PEatHead = new TWhere();
      PEatHead.Next = null;
      PEat = PEatHead;
      R = table.checkMove(Move,PEatHead,B);
      if (((R==0)&&(CMust==0))||(R>0))
      { //(*do this one && the others *)
        System.out.println("making move-("+Move.X+","+Move.Y+")->("+Move.Where.X+","+Move.Where.Y+")");
        Move.Status = NoMove;
        table.move(Move.Y,Move.X,Y,X);
        pins[Move.Y][Move.X].movePeon(Y,X);
        pins[Y][X] = pins[Move.Y][Move.X];
 //     if R==0   Dispose(PEatHead);
        ++(Turn);
        if ((Move.Who==Red)&&(Y==7))//             (*A New Queen is b||n !!,God save the queen!!!*)
        {
          table.setQueen(Y,X);
          pins[Y][X].setQueen(true);
        }
        else if ((Move.Who==White)&&(Y==0))
        {
          table.setQueen(Y,X);
          pins[Y][X].setQueen(true);
        }
        if (R==0) CMust = table.checkMust(Move.Who*-1);
      }
      else if ((CMust>0)&&(R==0))   R=0;//MessageDlg('Can''t complete move,you must eat something else!!',mtWarning,[mbOK],0);
      if (R>0)
      {
        while ((R>0))
        {
          pins[PEat.Y][PEat.X].kill();
          table.kill(PEat.Y,PEat.X);
          pins[PEat.Y][PEat.X]         = null  ;
          PEat = PEat.Next;
//          Dispose(PEatHead);
          if (R>1)   PEatHead = PEat;
          --(R);
        }
        PEat = Move.WhereHead;
        do {
          X = PEat.X;
          Y = PEat.Y;
//          PS[Y,X].Pen.Width = 1;
//          PS[Y,X].Pen.Col|| = clBlack;
          PEatHead = PEat;
          if (PEat.Next != null)  PEat = PEat.Next;
//        Dispose(PEatHead);
          --(Move.Count);
        } while (Move.Count!=0);
        Move.WhereHead = new TWhere();
        Move.WhereHead.Next = null;
        Move.Where = Move.WhereHead;
        Move.Count =1;
        CMust = table.checkMust(Move.Who*-1);
      }
      if (table.checkWin(Move.Who)==false) {
        if ((NumPlayers==1)&&(Turn % 2==0)) {
          CPU = new playComputer();
          CPU.Think(table,Turn,Turn);
          this.Move = CPU.getMove();
          this.Move.Status = InMove;
          Move.Where = Move.WhereHead;
          for (int k=1;k<Move.Count;k++)
            Move.Where = Move.Where.Next;
          this.makeMove(Move.Where.X,Move.Where.Y);
        }
      }
      else GameOver(Move.Who);
      if (table.checkWin(-Move.Who)==true)   GameOver(-Move.Who);
    }
    repaint();
  }

  void  eatMore(int x,int y) {  //if (mbRight==Button)
    Move.Where.X = x; Move.Where.Y = y;
    if (table.checkMove(Move)>0)
    {
      ++(Move.Count);
      Move.Where.Next = new TWhere();
      Move.Where.Next.Next = null;
      Move.Where = Move.Where.Next;
      repaint();
    }
  }
  void GameOver(int Who) {
    byte Xit=0;
    String S = new String();
//    KillGame();
    switch (Who) {
      case Red :   S = "Red Player Wins,Play Again ?"; break;
      case White : S = "White Player Wins,Play Again ?"; break;
      default :    S = "Nobody Wins,Play Again ?";
    }
//    Xit = MessageDlg(S,mtConfirmation,[mbYes,mbNo],0);
//    if (Xit == 6)   InitGame();
    if (Xit == 7)   InGame = false;
//    if (Xit == 2)   Close;
  }
}
