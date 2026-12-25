
import java.util.Random;
import java.util.Date;
import java.awt.*;
import java.awt.image.*;
import java.applet.*;
//import borland.jbcl.control.*;
//import borland.jbcl.layout.*;
import java.awt.event.*;
import java.util.*;
import java.net.*;
import java.io.*;
//import borland.jbcl.layout.*;

public class GameCheckers extends Applet{

  final static int White = -1;
  final static int Red = 1;
  final byte RedQueen = 10;
  final byte WhiteQueen = -10;
  final byte No = 0;
  final boolean InMove = true;
  final boolean NoMove = false;
  final boolean Pion  = false;
  final boolean Queen = true;
  FlowLayout xYLayout1 = new FlowLayout();
  Peon[][] pins = new Peon[8][8];
  Table table = new Table();
  TMove Move=new TMove();
  playComputer CPU;
  int WhoBegins;
  int Turn, CMust;
  int NumPlayers;
  int Px, Py;
  String myName="Red Player", opponentName = "White Player";
  boolean inGame = false;
  int startY=30;
  //client/server
  boolean /*connected=false, logged = false, inNGame = false,*/ myTurn = true;//, isChallenged = false;
//  String host="localhost";
//  int port = 100;
//  ClientListener ourServer;
//  ClientSender sender;
  Frame f = null;
  String challenger="Ginges Han";
  //visaul objects
  Panel pnlBottom = new Panel();
  CheckboxGroup checkboxGroup1 = new CheckboxGroup();
  Button btnNew = new Button();
  FlowLayout flowLayout1 = new FlowLayout();
  Checkbox cbPlayer1Begins = new Checkbox();
  TextField txtMy = new TextField();
  TextField txtOpponent = new TextField();
  Checkbox cbPlayer2Begins = new Checkbox();
  Checkbox cbPlayer2 = new Checkbox();
// sound
  boolean useSound = true;
  AudioClip notifySound;
  AudioClip connectedSound;
  AudioClip logOnSound;
  AudioClip sendLogSound;
  AudioClip onlineSound;
  AudioClip gameOverSound;
  AudioClip errorSound;
  AudioClip deadSound;
  AudioClip moveSound;
  AudioClip nQueenSound;
  AudioClip eatSound;
  AudioClip applauseSound;
  AudioClip illegalSound;
  Peon w02 = new Peon();
  Peon w03 = new Peon();
  Panel pnlTop = new Panel();
  Peon w10 = new Peon();
  Peon w11 = new Peon();
  Peon w12 = new Peon();
  Peon w13 = new Peon();
  Peon w20 = new Peon();
  Peon w21 = new Peon();
  Peon w22 = new Peon();
  Peon w23 = new Peon();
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


  public GameCheckers() {
    try  {
      jbInit();
    }
    catch   (Exception e) {
      e.printStackTrace();
    }
  }

  private void jbInit() throws Exception {
    btnNew.setLabel("New Game");
    cbPlayer1Begins.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer1Begins_itemStateChanged(e);
      }
    });
    cbPlayer1Begins.setLabel("begins");
    cbPlayer1Begins.setCheckboxGroup(checkboxGroup1);
    txtMy.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        txtMy_textValueChanged(e);
      }
    });
    txtMy.setText("textField1");
    txtOpponent.setText("textField2");
    cbPlayer2Begins.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer2Begins_itemStateChanged(e);
      }
    });
    cbPlayer2Begins.setCheckboxGroup(checkboxGroup1);
    pnlTop.setVisible(false);
    pnlTop.setBackground(Color.white);
    cbPlayer2.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer2_itemStateChanged(e);
      }
    });
    cbPlayer2Begins.setLabel("begins");
    txtOpponent.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        txtOpponent_textValueChanged(e);
      }
    });
    btnNew.addActionListener(new java.awt.event.ActionListener() {
      public void actionPerformed(ActionEvent e) {
        btnNew_actionPerformed(e);
      }
    });
    pnlBottom.setLayout(flowLayout1);
    pnlTop.add(r00, null);
    pnlTop.add(w02, null);
    pnlTop.add(w03, null);
    pnlTop.add(w10, null);
    pnlTop.add(w11, null);
    pnlTop.add(w12, null);
    pnlTop.add(w13, null);
    pnlTop.add(w20, null);
    pnlTop.add(w21, null);
    pnlTop.add(w22, null);
    pnlTop.add(w23, null);
    pnlTop.add(r01, null);
    pnlTop.add(r02, null);
    pnlTop.add(r03, null);
    pnlTop.add(r10, null);
    pnlTop.add(r11, null);
    pnlTop.add(r12, null);
    pnlTop.add(r13, null);
    pnlTop.add(r20, null);
    pnlTop.add(r21, null);
    pnlTop.add(r22, null);
    pnlTop.add(r23, null);
    pnlTop.add(w00, null);
    pnlTop.add(w01, null);
    this.add(pnlBottom, null);
    this.add(pnlTop, null);
    pnlBottom.add(btnNew, null);
    pnlBottom.add(txtMy, null);
    pnlBottom.add(cbPlayer1Begins, null);
    pnlBottom.add(cbPlayer2, null);
    pnlBottom.add(txtOpponent, null);
    pnlBottom.add(cbPlayer2Begins, null);
    System.out.println("initilized");
  }

  public void initSounds() {
    notifySound = this.getAudioClip(getCodeBase(),"sound/challenge.au");
    connectedSound = this.getAudioClip(getCodeBase(),"sound/connected.au");
    logOnSound = this.getAudioClip(getCodeBase(),"sound/logOn.au");
    sendLogSound = this.getAudioClip(getCodeBase(),"sound/sendLog.au");
    onlineSound = this.getAudioClip(getCodeBase(),"sound/online.au");
    gameOverSound = this.getAudioClip(getCodeBase(),"sound/gameOver.au");
    errorSound = this.getAudioClip(getCodeBase(),"sound/error.au");
    nQueenSound = this.getAudioClip(getCodeBase(),"sound/nQueen.au");
    eatSound = this.getAudioClip(getCodeBase(),"sound/yea.au");
    moveSound = this.getAudioClip(getCodeBase(),"sound/move.au");
    deadSound = this.getAudioClip(getCodeBase(),"sound/Hdead.au");
    applauseSound = this.getAudioClip(getCodeBase(),"sound/Applause.au");
    illegalSound = this.getAudioClip(getCodeBase(),"sound/illegal.au");
  }
  void updatePnlBottom() {
/*    if ((inNGame)&&(isChallenged))
     updatePnlBottom(false,true);
    else*/
     updatePnlBottom(false,false);
  }
  void updatePnlBottom(boolean all,boolean reverse) {
    String s1,s2;
    if (!reverse) {
      s1 = myName;
      s2 = opponentName;
    }
    else {
      s1 = opponentName;
      s2 = myName;
    }
    this.txtMy.setText(s1);
    this.txtMy.setBackground(Color.red);
    this.cbPlayer1Begins.setBackground(Color.red);
    this.txtOpponent.setText(s2);
    if (all) {
      if (WhoBegins==Red) {
        cbPlayer1Begins.setState(true);
        cbPlayer1Begins.setLabel("Begins");
        cbPlayer2Begins.setLabel("");
      } else {
        cbPlayer2Begins.setState(true);
        cbPlayer2Begins.setLabel("Begins");
        cbPlayer1Begins.setLabel("");
      }
      if (NumPlayers==1) this.cbPlayer2.setState(false);else cbPlayer2.setState(true);
    }
  }
  public void paint(Graphics g) {
    updatePnlBottom();
    System.out.println("painting main");
    g.setColor(Color.black);
    g.drawRect(9,9+startY,8*40+2,8*40+2);
    for (int y=0;y<8;y++)
      for (int x=0;x<8;x++) {
        if ((x+y)%2==1) g.setColor(Color.white);else g.setColor(Color.black);
        g.fillRect(x*40+10,y*40+10+startY,40,40);
        if (pins[y][x]!=null) {
            Peon p = pins[y][x];
            p.paint(g);
        }
      }
    if ((Move.Status==InMove)&&(table.checkMove(Move)>=0)) {
      Color color = new Color(0,0,0);
      if (Move.Who==Red) color=Color.red;else color=Color.white;
      boolean Q = pins[Move.Y][Move.X].getQueen();
      Peon.draw(this.getGraphics(),Move.X,Move.Y,color,false,Q);
      Peon.draw(this.getGraphics(),Move.Where.X,Move.Where.Y,color,true,Q);
      TWhere PW = Move.WhereHead;
      int j=Move.Count;
      if (Move.Who>=Red) g.setColor(Color.red);else g.setColor(Color.white);
      while (j>1) {
        if (PW!=null) {
          g.drawRect(PW.X*40+11,PW.Y*40+11+startY,37,37);
          PW = PW.Next;
        }
        j--;
      }
    }
  }

  public void init() {
  Object ap = getParent();
    while (! (ap instanceof Frame))
      ap = ((Component)ap).getParent();
    f = (Frame) ap;
    initSounds();
//    startSocket();
    this.resize(550,450);
    f.setSize(550,450);
    startY = this.pnlBottom.getSize().height;
    System.out.println(startY);
    r00 = new Peon((int)0,(int)0,Color.red,startY);
    r01 = new Peon((int)0,(int)2,Color.red,startY);
    r02 = new Peon((int)0,(int)4,Color.red,startY);
    r03 = new Peon((int)0,(int)6,Color.red,startY);
    r10 = new Peon((int)1,(int)1,Color.red,startY);
    r11 = new Peon((int)1,(int)3,Color.red,startY);
    r12 = new Peon((int)1,(int)5,Color.red,startY);
    r13 = new Peon((int)1,(int)7,Color.red,startY);
    r20 = new Peon((int)2,(int)0,Color.red,startY);
    r21 = new Peon((int)2,(int)2,Color.red,startY);
    r22 = new Peon((int)2,(int)4,Color.red,startY);
    r23 = new Peon((int)2,(int)6,Color.red,startY);
    w00 = new Peon((int)5,(int)1,Color.white,startY);
    w01 = new Peon((int)5,(int)3,Color.white,startY);
    w02 = new Peon((int)5,(int)5,Color.white,startY);
    w03 = new Peon((int)5,(int)7,Color.white,startY);
    w10 = new Peon((int)6,(int)0,Color.white,startY);
    w11 = new Peon((int)6,(int)2,Color.white,startY);
    w12 = new Peon((int)6,(int)4,Color.white,startY);
    w13 = new Peon((int)6,(int)6,Color.white,startY);
    w20 = new Peon((int)7,(int)1,Color.white,startY);
    w21 = new Peon((int)7,(int)3,Color.white,startY);
    w22 = new Peon((int)7,(int)5,Color.white,startY);
    w23 = new Peon((int)7,(int)7,Color.white,startY);
    WhoBegins =  Red;
    myTurn = true;
    NumPlayers = 2;
    this.resize(500,500);
    this.setSize(500,500);
    this.setBounds(0,0,500,400);
    initGame();
    this.pnlBottom.validate();
    this.validate();
    f.validate();
    requestFocus();
  }
  void initGame() {
//    isChallenged=false;
    inGame = true;
/*    if (!logged) */txtMy.setEditable(true);
    txtOpponent.setEditable(true);
    r00.reInit(0,0,Color.red);
    r01.reInit(0,2,Color.red);
    r02.reInit(0,4,Color.red);
    r03.reInit(0,6,Color.red);
    r10.reInit(1,1,Color.red);
    r11.reInit(1,3,Color.red);
    r12.reInit(1,5,Color.red);
    r13.reInit(1,7,Color.red);
    r20.reInit(2,0,Color.red);
    r21.reInit(2,2,Color.red);
    r22.reInit(2,4,Color.red);
    r23.reInit(2,6,Color.red);
    w00.reInit(5,1,Color.white);
    w01.reInit(5,3,Color.white);
    w02.reInit(5,5,Color.white);
    w03.reInit(5,7,Color.white);
    w10.reInit(6,0,Color.white);
    w11.reInit(6,2,Color.white);
    w12.reInit(6,4,Color.white);
    w13.reInit(6,6,Color.white);
    w20.reInit(7,1,Color.white);
    w21.reInit(7,3,Color.white);
    w22.reInit(7,5,Color.white);
    w23.reInit(7,7,Color.white);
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
    Turn = 1;
    Move.Where = new TWhere();
//    New(Move.Where); Move.Where.Next = Nil;
    Move.WhereHead = Move.Where;
    Move.Count =1;
    table.initTable();
    CMust = table.checkMust(WhoBegins);
    updatePnlBottom(true,false);
  }

  public void gameEnd(String Who,boolean resign) {
    if (inGame) {
      if (((useSound)/*&&(!inNGame)*/)) {
        if (!resign) {
          this.deadSound.play();
          Wait(700);
        }
        this.gameOverSound.play();
      }
      inGame = false;
//      isChallenged = false;
      this.txtOpponent.setEditable(true);
      String Q=new String();
      if (resign) Q=Who + " resigned,Play again?";
      else /*if (inNGame) Q = Who+"Wins,challenge "+opponentName+ " for a rematch ?";
        else */Q=Who + " wins,Play again ?";

      int i=-1;
      GameOver go;
/*      if ((inNGame)&&(!resign)) go = new GameOver(f,Q,true);
      else   */                   go = new GameOver(f,Q,false);
//      inNGame = false;
      i = go.getResult();
//    Win=0;
      NumPlayers = (cbPlayer2.getState()) ? 2 : 1;
      WhoBegins = (cbPlayer1Begins.getState()) ? Red : White;
      Turn = 1;
      if (i==1) {
        initGame();
        if ((NumPlayers==1)&&(WhoBegins==White)) {
          CPU = new playComputer();
          CPU.Think(table,Turn,Turn,WhoBegins);
          this.Move = CPU.getMove();
          this.Move.Status = InMove;
          Move.Where = Move.WhereHead;
          for (int k=1;k<Move.Count;k++)
            Move.Where = Move.Where.Next;
          this.makeMove(Move.Where.X,Move.Where.Y);
        }
      }
      repaint();
    }
  }

  public boolean mouseMove(Event Evt,int x,int y) {
    x-=10;x/=40;
    y-=10;y-=startY;y/=40;
//    System.out.println("mM-main "+y+","+x);
    Move.Where.X = x;
    Move.Where.Y = y;
    if (Move.Status==InMove) {
//      System.out.println("mM-main OK"+y+","+x);
      Graphics g = getGraphics();
      Peon.draw(g,Px,Py,Color.black,true,false);
      TWhere PW = Move.WhereHead;
      int j=Move.Count;
      if (Move.Who>=Red) g.setColor(Color.red);else g.setColor(Color.white);
      while (j>1) {
        if (PW!=null) {
          g.drawRect(PW.X*40+11,PW.Y*40+11+startY,37,37);
          PW = PW.Next;
        }
        j--;
      }
      if (table.checkMove(Move)>=0) {
//        System.out.println("mM-main OK-can move"+y+","+x);
        Peon.draw(g,Move.X,Move.Y,Color.black,true,false);
        Color color = new Color(0,0,0);
        if (Move.Who>=Red) color=Color.red;else color=Color.white;
        boolean Q = pins[Move.Y][Move.X].getQueen();
        Peon.draw(g,Move.X,Move.Y,color,false,Q);
        Peon.draw(g,Move.Where.X,Move.Where.Y,color,true,Q);
        Px = x;
        Py = y;
      }
    }
    return false;
  }
  public boolean mouseDown(Event Evt,int x,int y) {
    x-=10;x/=40;
    y-=10;y-=startY;y/=40;
    if ((x<8)&&(y<8)) {
      int Who = table.get(y,x);
      System.out.println("mD-main "+y+","+x+" "+Evt.metaDown()+" "+Who);
      if ((Move.Status==InMove)&&(Evt.metaDown()==true))
        eatMore(x,y);
      else if ((Move.Status==NoMove)/*&&((myTurn)||(!inNGame))*/) {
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
    }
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

  void makeMove(String smsg) {
     String find[] = new String[5];
     find = PersistString.parse(smsg);
     String parm[] = new String[Integer.parseInt(find[4])];
     parm = PersistString.parse(smsg);
     Move.Status = InMove;
     Move.X = Integer.parseInt(parm[1]);
     Move.Y = Integer.parseInt(parm[2]);
     Move.Count = Byte.parseByte(parm[4]);
     Move.Who = table.get(Move.Y,Move.X);
     Move.Where = Move.WhereHead;
     for (int i=0;i<Move.Count;i++) {
       Move.Where.X = Integer.parseInt(parm[5+i*2]);
       Move.Where.Y = Integer.parseInt(parm[5+i*2+1]);
       if (i+1<Move.Count) {
         Move.Where.Next = new TWhere();
         Move.Where = Move.Where.Next;
       }
     }
     makeMove(Move.Where.X,Move.Where.Y);
  }
  void makeMove(int X, int Y) {
    if (inGame) {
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
//          this.statusBar.setText("Canceling move");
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
//          this.statusBar.setText("making move-("+Move.X+","+Move.Y+")->("+Move.Where.X+","+Move.Where.Y+")");
          Move.Status = NoMove;
          if ((R==0)&&((((useSound)/*&&(!inNGame)*/)))) this.moveSound.play();
          table.move(Move.Y,Move.X,Y,X);
          pins[Move.Y][Move.X].movePeon(Y,X);
          pins[Y][X] = pins[Move.Y][Move.X];
 //     if R==0   Dispose(PEatHead);
          ++(Turn);
          myTurn = !myTurn;
          if ((Move.Who==Red)&&(Y==7))//             (*A New Queen is b||n !!,God save the queen!!!*)
          {
            if (((useSound)/*&&(!inNGame)*/)) this.nQueenSound.play();
            table.setQueen(Y,X);
            pins[Y][X].setQueen(true);
          }
          else if ((Move.Who==White)&&(Y==0))
          {
            if (((useSound)/*&&(!inNGame)*/)) this.nQueenSound.play();
            table.setQueen(Y,X);
            pins[Y][X].setQueen(true);
          }
          if (R==0) CMust = table.checkMust(Move.Who*-1);
        }
        else if ((CMust>0)&&(R==0)) {
//          statusBar.setText("Can''t complete move,you must eat something else!!");
          illegalSound.play();
        }
        if (R>0)
        {
          if (((useSound)/*&&(!inNGame)*/)) {
            if (R==1) this.eatSound.play();
            else  this.applauseSound.play();
          }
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
//        Move.WhereHead = new TWhere();
          Move.Where = Move.WhereHead;
          CMust = table.checkMust(Move.Who*-1);
        }
        if (table.checkWin(Move.Who)==false) {
          if (NumPlayers==1)
            if ( ( (WhoBegins==Red)&&(Turn%2==0) )||
                 ( (WhoBegins==White)&&(Turn%2==1)) ) {
              CPU = new playComputer();
              CPU.Think(table,Turn,Turn,WhoBegins);
              this.Move = CPU.getMove();
              this.Move.Status = InMove;
              Move.Where = Move.WhereHead;
              for (int k=1;k<Move.Count;k++)
                Move.Where = Move.Where.Next;
              this.makeMove(Move.Where.X,Move.Where.Y);
            }
        }
        else {
//          if (!inNGame)
            if (Move.Who==Red) gameEnd(myName,false); else gameEnd(opponentName,false);
//          else
//            if (!myTurn/*this means I played*/) gameEnd(myName,false);else gameEnd(opponentName,false);
        }
        if (table.checkWin(-Move.Who)==true)   {
//          if (!inNGame)
            if (-Move.Who==Red) gameEnd(myName,false); else gameEnd(opponentName,false);
//          else
//            if (!myTurn/*this means I played*/) gameEnd(myName,false);else gameEnd(opponentName,false);
        }
      }
      repaint();
    }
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

  void txtOpponent_textValueChanged(TextEvent e) {
     if (/*(!inNGame)&&*/(NumPlayers==2)) opponentName = txtOpponent.getText();
  }

  void txtMy_textValueChanged(TextEvent e) {
  /*  if (!logged) */myName = txtMy.getText();
  }

  void cbPlayer1Begins_itemStateChanged(ItemEvent e) {
    cbPlayer2Begins_itemStateChanged(e);
  }

  void cbPlayer2Begins_itemStateChanged(ItemEvent e) {
    if (cbPlayer2Begins.getState()==true) {
      cbPlayer2Begins.setLabel("Begins");
      cbPlayer1Begins.setLabel("");
      Dimension D = cbPlayer2Begins.getSize();
      cbPlayer2Begins.resize(100,D.height);
    }
    else  {
      cbPlayer1Begins.setLabel("Begins");
      cbPlayer2Begins.setLabel("");
/*      Dimension D = cbPlayer2Begins.getSize();
      cbPlayer2Begins.resize(D.width / 2,D.height);
      D = cbPlayer1Begins.getSize();
      cbPlayer1Begins.resize(D.width * 2,D.height);*/
    }
    repaint();
  }

  void cbPlayer2_itemStateChanged(ItemEvent e) {
    if (cbPlayer2.getState()==true) {
      opponentName = "White Player";
      txtOpponent.setEditable(true);
    }
    else {
      opponentName = "CPU";
      txtOpponent.setEditable(false);
    }
    repaint();
  }

  void btnNew_actionPerformed(ActionEvent e) {
    NumPlayers = (cbPlayer2.getState()) ? 2 : 1;
    WhoBegins = (cbPlayer1Begins.getState()) ? Red : White;
    initGame();
    if ((NumPlayers==1)&&(WhoBegins==White)) { //cpu should begin
      CPU = new playComputer();
      CPU.Think(table,Turn,Turn,WhoBegins);
      this.Move = CPU.getMove();
      this.Move.Status = InMove;
      Move.Where = Move.WhereHead;
      for (int k=1;k<Move.Count;k++)
        Move.Where = Move.Where.Next;
      this.makeMove(Move.Where.X,Move.Where.Y);
    }
    repaint();
  }
  void Wait(long mm) {
    for (double i=0;i<mm*100;i+=0.01) {};
  }
  
}



