
import java.awt.*;
import java.awt.image.*;
import java.net.*;
import java.applet.*;

public class TTT extends Applet {
  final static byte tpX = 1;
  final static byte tpO = 2;
  final static byte tpN = 0;
  private byte[][][] Boards = new byte[11][3][3];
  private byte[][] Board = new byte[3][3];
  private byte whoBegins, numPlayers, WB, NP, turn, win;
  private boolean playing=false;
  private byte Xu=0, Yu = 0;
  private String s1="Player X", s2 = "Player O";
  boolean useSound = true;//, useSound2 = alse;
  AudioClip endGameSound;
  AudioClip notifySound;
  AudioClip gameOverSound;
  AudioClip errorSound;
  AudioClip moveSound;

  public void init() 
  {
    initSounds(); 
    WB = tpO;
    NP = 1;
    Object ap = getParent();
    while (! (ap instanceof Frame))
      ap = ((Component)ap).getParent();
    YNQ nGame = new YNQ((Frame)ap,"New Tic Tac Toe Game","set options and push Yes! button...",true);
    nGame.resize(350,250);
    int i=nGame.go(WB,NP,s1,s2);
    WB=nGame.getWB();
    NP=nGame.getNP();
    s1=nGame.gets1();
    s2=nGame.gets2();
    if (i==0) initGame();
  }
  public void initSounds() {
    endGameSound = this.getAudioClip(getCodeBase(),"sound/endGame.au");
    notifySound = this.getAudioClip(getCodeBase(),"sound/challenge.au");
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
    turn = 1;
    win = tpN;
    if ((numPlayers==1)&(whosTurn(turn)==tpO)&&(win==tpN))
       cpuPlay();
  }

  public void paint(Graphics g) {
  	Dimension d = size();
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
    if (playing==true) {
      Dimension d = size();
      int X = (x*3) / d.width;
      int Y = (y*3) / d.height;
      if (Board[Y][X] == tpN) {
        Board[Y][X] = whosTurn(turn);
/*        New(Undo^.Next);
        Undo^.Next^.Prev = Undo;
        Undo = Undo.Next;
        Undo.Where.x = X;
        Undo.Where.y = Y;
        UndoAble = True;
        mnuOptionsUndo.Enabled = True;*/
        if (useSound) this.moveSound.play();
        win = checkWin();
        turn++;
        repaint();
        if ((win!=tpN)|(turn==10)) gameEnd(win);
        else if ((numPlayers==1)&(whosTurn(turn)==tpO)&(win==tpN)) cpuPlay();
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
    win = checkWin();
    turn++;
    repaint();
    if ((win!=tpN)|(turn==10))
      gameEnd(checkWin());
  }
  private void gameEnd(byte who) {
    if (useSound)
      this.gameOverSound.play();
    playing = false;
    Object ap = getParent();
    while (! (ap instanceof Frame))
      ap = ((Component)ap).getParent();
    String Q=new String();
    if (who==tpX) Q=s1+" wins,Play again ?";
    if (who==tpO) Q=s2+" wins,Play again ?";
    if (who==tpN) Q="Nobody wins,Play again ?";
    YNQ dl = new YNQ((Frame)ap,"Game Over...",Q,true);
    dl.resize(350,250);
    int i=dl.go(WB,NP,s1,s2);
    WB=dl.getWB();
    NP=dl.getNP();
    s1=dl.gets1();
    s2=dl.gets2();

    if (i==0) initGame();
  }
  private void copyBoard(byte[][] to,byte[][] from) {
    for (int y=0;y<3;y++)
      for (int x=0;x<3;x++)
        to[y][x]=from[y][x];
  }

}
