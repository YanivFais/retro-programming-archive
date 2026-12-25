
import borland.jbcl.control.*;
//import jclass.bwt.*;

import java.util.*;
import java.net.*;
import java.io.*;
import java.applet.*;
import java.awt.*;
import com.sun.java.swing.*;
import borland.jbcl.layout.*;
import java.awt.event.*;


public class TTT extends Applet  {
  final static boolean netGame = true;


  final static byte tpX = 1;
  final static byte tpO = 2;
  final static byte tpN = 0;

  //game data
  private byte[][][] Boards = new byte[11][3][3];
  private byte[][] Board = new byte[3][3];
  private byte numPlayers, turn, win;
  private byte Xu=0, Yu = 0;
  boolean playing=false;
  byte whoBegins;
  byte NP, WB;
  //client/server
  boolean connected=false, logged = false, inNGame = false, isChallenged = false, myTurn = false;
  String host="localhost";
  int port = 100;
  Frame f = null;
  String myName="Player X";
  String challenger, opponentName = "Player O";
 //visual objects
  SplitPanel spanel = new SplitPanel();
  VerticalFlowLayout verticalFlowLayout1 = new VerticalFlowLayout();
  Panel pnlGame = new Panel();
  Panel pnlL = new Panel();
  PaintBoard paintBoard = new PaintBoard();
  Checkbox cbPlayer1Begins = new Checkbox();
  Panel pnlTop = new Panel();
  TextField txtOpponent = new TextField();
  FlowLayout flowLayout1 = new FlowLayout();
  TextField txtMy = new TextField();
  Button btnNew = new Button();
  Checkbox cbPlayer2Begins = new Checkbox();
  Checkbox cbPlayer2 = new Checkbox();
  CheckboxGroup checkboxGroup1 = new CheckboxGroup();
// sound
  boolean useSound = true, useSound2 = false;
  AudioClip endGameSound;
  AudioClip notifySound;
  AudioClip connectedSound;
  AudioClip logOnSound;
  AudioClip sendLogSound;
  AudioClip onlineSound;
  AudioClip gameOverSound;
  AudioClip errorSound;
  AudioClip moveSound;

/*static public void main(String[] args) {
    TTTClient ttt = new TTTClient();
    DecoratedFrame frame = new DecoratedFrame();
    //frame.setLayout(new BorderLayout());
    frame.add(ttt,BorderLayout.CENTER);
    frame.setTitle(("TTT Viewer"));
    frame.setBounds(0,-500,40,30);
    frame.setVisible(false);
    frame.setVisible(true);     //needs to happen before Chessboard.setImage() so image observer is real?
    frame.resize(600,400);

    ttt.init();
    frame.pack();
  }*/

  private void jbInit() throws Exception {
    cbPlayer1Begins.setLabel("X-           ");
    cbPlayer1Begins.setCheckboxGroup(checkboxGroup1);
    cbPlayer1Begins.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer1Begins_itemStateChanged(e);
      }
    });
    pnlTop.setLayout(flowLayout1);
    txtOpponent.setColumns(10);
    txtOpponent.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        txtOpponent_textValueChanged(e);
      }
    });
    txtMy.setColumns(10);
    txtMy.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        txtMy_textValueChanged(e);
      }
    });
    btnNew.setLabel("New Game");
    btnNew.addActionListener(new java.awt.event.ActionListener() {
      public void actionPerformed(ActionEvent e) {
        btnNew_actionPerformed(e);
      }
    });
    cbPlayer2Begins.setLabel("O-           ");
    cbPlayer2Begins.setCheckboxGroup(checkboxGroup1);
    cbPlayer2Begins.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer2Begins_itemStateChanged(e);
      }
    });
    cbPlayer2.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer2_itemStateChanged(e);
      }
    });
    pnlTop.setBackground(Color.white);
    this.setSize(new Dimension(590, 365));
    f.setBounds(50,50,590,365);
//    this.setSize(new Dimension(150, 269));


    this.setSize(new Dimension(590, 365));
    f.setBounds(50,50,590,365);
    this.add(pnlTop, null);
    pnlTop.add(btnNew, null);
    pnlTop.add(txtMy, null);
    pnlTop.add(cbPlayer1Begins, null);
    pnlTop.add(cbPlayer2, null);
    pnlTop.add(txtOpponent, null);
    pnlTop.add(cbPlayer2Begins, null);
    this.add(pnlGame, null);
    pnlGame.add(pnlL, null);
    pnlL.add(paintBoard);
    paintBoard.resize(300, 300);
  }


  public void init() {
    this.setSize(new Dimension(590, 365));
    Object ap = getParent();
    while (! (ap instanceof Frame))
      ap = ((Component)ap).getParent();
    f = (Frame) ap;
    f.setBounds(50,50,590,365);
    initSounds();
    try  {
      jbInit();
    }
    catch (Exception e) {
      e.printStackTrace();
    }
    f.pack();
    WB = tpO;
    NP = 2;
/*    YNQ nGame = new YNQ(f,"New Tic Tac Toe Game","set options and push Yes! button...",true);
    nGame.resize(450,200);
    int i=nGame.go(WB,NP,myName,opponentName);
    WB=nGame.getWB();
    NP=nGame.getNP();
    myName=nGame.gets1();
    opponentName=nGame.gets2();
    isNGame = nGame.getNet();
    if (i==0) initGame();*/
    this.updatePnlTop(true,false);
    requestFocus();
  }
  public void initSounds() {
    endGameSound = this.getAudioClip(getCodeBase(),"sound/endGame.au");
    notifySound = this.getAudioClip(getCodeBase(),"sound/challenge.au");
    connectedSound = this.getAudioClip(getCodeBase(),"sound/connected.au");
    logOnSound = this.getAudioClip(getCodeBase(),"sound/logOn.au");
    sendLogSound = this.getAudioClip(getCodeBase(),"sound/sendLog.au");
    onlineSound = this.getAudioClip(getCodeBase(),"sound/online.au");
    gameOverSound = this.getAudioClip(getCodeBase(),"sound/gameOver.au");
    errorSound = this.getAudioClip(getCodeBase(),"sound/error.au");
    moveSound = this.getAudioClip(getCodeBase(),"sound/move.au");
    try {
      moveSound.play();
    }
    catch (Exception e) {
      useSound = false;
    }
  }
  public void initGame() {
    for (int y=0;y<3;y++)
       for (int x=0;x<3;x++)
        Board[y][x] = tpN;
    playing = true;
    whoBegins = WB;
    numPlayers = NP;
    isChallenged=false;
    if (!logged) txtMy.setEditable(true);
    if (numPlayers==2) txtOpponent.setEditable(true);
    turn = 1;
    win = tpN;
    repaint();
    if ((inNGame==false)&(numPlayers==1)&(whosTurn(turn)==tpO)&&(win==tpN))
       cpuPlay();
  }

  public TTT() {
  }

  public void destroy() {
  }

  public void start() {
    if ((inNGame==false)&(playing==true)&&(numPlayers==1)&(whosTurn(turn)==tpO)&&(win==tpN))
     cpuPlay();
/*  if ((playing==false)&(isNGame==false)) {
     YNQ nGame = new YNQ(f,"New Tic Tac Toe Game","set options and push Yes! button...",true);
      nGame.resize(450,400);
      int i=nGame.go(WB,NP,myName,opponentName);
      WB=nGame.getWB();
      NP=nGame.getNP();
      myName=nGame.gets1();
      opponentName=nGame.gets2();
      isNGame = nGame.getNet();
      if (i==0) initGame();
    }*/
  }

  void updatePnlTop() {
    if ((inNGame)&&(isChallenged))
     updatePnlTop(false,true);
    else
     updatePnlTop(false,false);
  }
  void updatePnlTop(boolean all,boolean reverse) {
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
      if (whoBegins==tpX) {
        cbPlayer1Begins.setState(true);
        cbPlayer1Begins.setLabel("X-Begins");
        cbPlayer2Begins.setLabel("O-");
      } else {
        cbPlayer2Begins.setState(true);
        cbPlayer2Begins.setLabel("O-Begins");
        cbPlayer1Begins.setLabel("X-");
      }
      if (numPlayers==1) this.cbPlayer2.setState(false);else cbPlayer2.setState(true);
    }
  }

  public void stop() {

  }

  public void paint(Graphics g) {
    this.updatePnlTop();
//    paintBoard.setBounds(0,0,300,300);
//    paintBoard.setLocation(0,0);
    paintBoard.setBoard(Board);
    paintBoard.repaint();
  }
  public void repaint() {
    paintBoard.setBoard(Board);
    paintBoard.repaint();
  }

  public boolean mouseUp(Event Evt,int x,int y) {
    if ((playing)&&( ((inNGame)&(myTurn)) | (!inNGame)) ) {
      Dimension d = paintBoard.getSize();
      Rectangle B = paintBoard.getBounds();
      int X = ((paintBoard.X)*3) / d.width;
      int Y = ((paintBoard.Y)*3) / d.height;
      if ((Y<3)&&(X<3)&&(Board[Y][X] == tpN)) {
        Board[Y][X] = whosTurn(turn);
/*        New(Undo^.Next);
        Undo^.Next^.Prev = Undo;
        Undo = Undo.Next;
        Undo.Where.x = X;
        Undo.Where.y = Y;
        UndoAble = True;
        mnuOptionsUndo.Enabled = True;*/
        win = checkWin();
        turn++;
        repaint();
        if (useSound) this.moveSound.play();
        if ((win!=tpN)|(turn==10)) gameEnd(win);
        else if ((inNGame==false)&(numPlayers==1)&(whosTurn(turn)==tpO)&(win==tpN)) cpuPlay();
      }
    }
    repaint();
    return true;
  }

  private byte checkWin() {
  byte i=0;
  byte W=tpN;
  while ((W == tpN) && (i < 3 )) {
	  if ((Board[0][i]==Board[1][i]) && (Board[2][i]==Board[0][i]) && (Board[0][i]!=tpN))
        W = Board[0][i];
      i++;
  }
  i = 0;
  while ((W == tpN) && ( i < 3 )) {
	  if ((Board[i][0]==Board[i][1]) && (Board[i][2]==Board[i][0])&&(Board[i][0]!=tpN))
        W = Board[i][0];
      i++;
  }
  if ((Board[0][0]==Board[1][1]) && (Board[2][2]==Board[0][0])&&(Board[0][0]!=tpN)) W = Board[0][0];
  if ((Board[0][2]==Board[1][1]) && (Board[2][0]==Board[1][1])&&(Board[1][1]!=tpN)) W = Board[2][0];
  return  W;
  }
  private byte whosWin(byte tturn) {
    if (whosTurn(tturn) == tpX) return 1; else return -1;
  }

  private byte whosTurn(byte tturn) {
    if (whoBegins + ((tturn-1)% 2) == whoBegins) return whoBegins;
    else if (whoBegins==tpX) return  tpO;else return  tpX;
  }
  //return count +x+y
  private byte[] must(byte who,byte[][] Board) {
    byte[] rvl = new byte[3];
    byte count=0,i,X=0,Y=0 ;
    for (i = 0;i<3;i++) {
      //*Y*)
 	    if ((Board[i][0]==who)&&(Board[i][1]==who)&&(Board[i][2]==tpN)) {
            count++;
            X = 2;
            Y = i;
  	  }
      if ((Board[i][0]==who)&&(Board[i][2]==who)&&(Board[i][1]==tpN)) {
            (count++);
            X = 1;
            Y = i;
 	    }
      if ((Board[i][1]==who)&&(Board[i][2]==who)&&(Board[i][0]==tpN)) {
             ++count;
             X = 0;
             Y = i;
   	  }
       //*X*)
 	    if ((Board[0][i]==who)&&(Board[1][i]==who)&&(Board[2][i]==tpN)) {
             ++(count);
             X = i;
             Y = 2;
 	    }
   	  if ((Board[0][i]==who)&&(Board[2][i]==who)&&(Board[1][i]==tpN)) {
             ++(count);
             X = i;
             Y = 1;
 	    }
   	  if ((Board[1][i]==who)&&(Board[2][i]==who)&&(Board[0][i]==tpN)) {
             ++(count);
             X = i;
             Y = 0;
 	    }
    }
     //(*амлсеп*)
    if ((Board[0][0]==who)&&(Board[1][1]==who)&&(Board[2][2]==tpN)) {
       ++(count);
       X = 2;
       Y = 2;
    }
    if ((Board[0][0]==who)&&(Board[2][2]==who)&&(Board[1][1]==tpN)) {
      ++(count);
      X = 1;
      Y = 1;
    }
    if ((Board[1][1]==who)&&(Board[2][2]==who)&&(Board[0][0]==tpN)) {
      ++(count);
      X = 0;
      Y = 0;
    }
   //(*амлсеп*)
    if ((Board[2][0]==who)&&(Board[1][1]==who)&&(Board[0][2]==tpN)) {
      ++(count);
      X = 2;
      Y = 0;
    }
    if ((Board[2][0]==who)&&(Board[0][2]==who)&&(Board[1][1]==tpN)) {
      ++(count);
      X = 1;
      Y = 1;
    }
    if ((Board[0][2]==who)&&(Board[1][1]==who)&&(Board[2][0]==tpN)) {
      ++(count);
      X = 0;
      Y = 2;
    }
    rvl[0] = count;
    rvl[1] = X;
    rvl[2] = Y;
    return rvl;
  }
  private int choosePlay(byte tturn) {
    byte Y=0,X=0 ;
    byte[] M = new byte[3];
    int[][] bResult = new int[3][3];
    int best = -10000*whosWin(tturn);
    for ( Y = 0;Y<3;Y++)
      for (  X = 0;X<3;X++)
        bResult[Y][X] = 0;
    if (tturn == 10)
      best = -whosWin(tturn);/* *1 */
    else {
/*attack?*/M = must(whosTurn(tturn),Boards[tturn]);
      if (M[0]>0)
      {
        best = whosWin(tturn)*1000;
        if (turn==tturn)    /*should get here*/
        {
          Xu = M[1];
          Yu = M[2];
        }
      }
      else {
/*defend*/M = must(whosTurn((byte)(tturn+1)),Boards[tturn]);
        switch (M[0]) {
          case 2:case 3:case 4:case 5:case 6:case 7:case 8:
          case 9 : {
                   best = whosWin(tturn)*-1000;
                   if (turn==tturn)    /*shouldn't get here*/
                   {
                     Xu = M[1];
                     Yu = M[2];
                   }
                   break;
                 }
          case 1 : {
                if (turn==tturn)
                {
                  Xu = M[1];
                  Yu = M[2];
                }
                else {
                  copyBoard(Boards[tturn+1],Boards[tturn]);
                  Boards[tturn+1][M[2]][M[1]] =  whosTurn(tturn);
                  best = whosWin(tturn)*2 + choosePlay((byte)(tturn+1));
                }
              }
          case 0 : {
                Y = 0;
                while (Y < 3) {
                  X = 0;
                  if (whosWin(tturn)*(bResult[Y][X])<=100) {
                    while (X < 3) {
                      if (whosWin(tturn)*(bResult[Y][X])<=100) {
                        if (Boards[tturn][Y][X]==tpN)
                        {
                          copyBoard(Boards[tturn+1],Boards[tturn]);
                          if (tturn<9) Boards[tturn+1][Y][X] = whosTurn(tturn);
                          bResult[Y][X] = choosePlay((byte)(tturn+1));
                        }
                      }
                      X++;
                    }
                  }
                  Y++;
                }
                for ( Y = 0;Y<3;Y++)
                  for ( X = 0;X<3;X++)
                    if ((whosWin(tturn)*bResult[Y][X]>=whosWin(tturn)*best)
                    &(Boards[tturn][Y][X]==tpN))
                    {
                      Xu = X;
                      Yu = Y;
                      best = bResult[Y][X];
                    }
              }
        }
      }
    }
    return best;
  }
 private void cpuPlay() {
    copyBoard(Boards[turn],Board);
    copyBoard(Boards[turn+1],Board);
    choosePlay(turn);
    Board[Yu][Xu] = tpO;
    if (turn>1)
    {
/*      New(Undo^.Next);
      Undo^.Next^.Prev = Undo;
      Undo = Undo.Next;
      Undo.Where.x = Xu;
      Undo.Where.y = Yu;*/
    }
    if (useSound) this.moveSound.play();
    win = checkWin();
    turn++;
    repaint();
    if ((win!=tpN)|(turn==10))
      gameEnd(checkWin());
  }
  public void gameEnd(byte Who) {
    String W = new String();
    if (Who==tpN) W="Nobody";
    else if (this.inNGame) W = (myTurn) ? opponentName: myName;
    else W = (Who==tpX) ? myName : opponentName;
    gameEnd(W,false);
  }
  public void gameEnd(String Who,boolean resigned) {
    if (useSound)
      if (inNGame) {
        if (Who==myName) this.endGameSound.play();
        else             this.gameOverSound.play();
      }
      else this.gameOverSound.play();
    String parm[] = new String[3];
    String val;
    val = myTurn ? "1" : "-1";
    if (resigned) val = (Who==myName) ? "1" : "-1";
    parm[0] = myName;
    parm[1] = opponentName;
    parm[2] = val;
    playing = false;
    isChallenged = false;
    this.txtOpponent.setEditable(true);
    String Q=new String();
    if (resigned) Q=Who + " resigned,Play again?";
    else if (inNGame) Q = Who+"Wins,challenge "+opponentName+ " for a rematch ?";
      else Q=Who + " wins,Play again ?";
    int i=-1;
    GameOver go;
    if ((inNGame)&&(!resigned)) go = new GameOver(f,Q,true);
    else                        go = new GameOver(f,Q,false);
    inNGame = false;
    i = go.getResult();
//    Win=0;
      NP = (cbPlayer2.getState()) ? (byte)2 : (byte)1;
      WB = (cbPlayer1Begins.getState()) ? tpX : tpO;
      turn = 1;
      if (i==1) {
        initGame();
      }
      repaint();
/*    String Q=Who+" wins,Play again ?";
    inNGame = false;
    YNQ dl;
    if (!resigned)  dl = new YNQ(f,"Game Over...",Q,true);
    else            dl = new YNQ(f,Who+" Resigned...","No body wins,play again?",true);
    dl.resize(450,200);
    int i=dl.go(WB,NP,myName,opponentName);
    WB=dl.getWB();
    NP=dl.getNP();
    myName=dl.gets1();
    opponentName=dl.gets2();
    isNGame = dl.getNet();
    NumPlayers = (cbPlayer2.getState()) ? 2 : 1;
    WhoBegins = (cbPlayer1Begins.getState()) ? Red : White;
    if (i==0) initGame();*/
  }
  private void copyBoard(byte[][] to,byte[][] from) {
    for (int y=0;y<3;y++)
      for (int x=0;x<3;x++)
        to[y][x]=from[y][x];
  }



  public boolean action(Event evt,Object arg) {
    if (evt.target instanceof Button) {
       String text = (String)arg;
    }
    return false;
  }

  void txtOpponent_textValueChanged(TextEvent e) {
     if ((!inNGame)&&(numPlayers==2)) opponentName = txtOpponent.getText();
  }

  void txtMy_textValueChanged(TextEvent e) {
    if (!logged) myName = txtMy.getText();
  }

  void cbPlayer1Begins_itemStateChanged(ItemEvent e) {
    cbPlayer2Begins_itemStateChanged(e);
  }

  void cbPlayer2Begins_itemStateChanged(ItemEvent e) {
    if (cbPlayer2Begins.getState()==true) {
      cbPlayer2Begins.setLabel("O-Begins");
      cbPlayer1Begins.setLabel("X-");
    }
    else  {
      cbPlayer1Begins.setLabel("X-Begins");
      cbPlayer2Begins.setLabel("O-");
    }
    this.update(this.getGraphics());
  }

  void cbPlayer2_itemStateChanged(ItemEvent e) {
    if (cbPlayer2.getState()==true) {
      opponentName = "Player O";
      txtOpponent.setEditable(true);
    }
    else {
      opponentName = "CPU";
      txtOpponent.setEditable(false);
    }
    this.update(this.getGraphics());
  }

  void btnNew_actionPerformed(ActionEvent e) {
    NP = (cbPlayer2.getState()) ? (byte)2 : (byte)1;
    WB = (cbPlayer1Begins.getState()) ? tpX : tpO;
    initGame();
    repaint();
  }
  void Wait(long mm) {
    for (double i=0;i<mm*100;i+=0.01) {};
  }

}


