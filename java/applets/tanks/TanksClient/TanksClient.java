import java.util.Random;
import java.util.Date;
import java.awt.*;
import java.awt.image.*;
import java.applet.*;
import borland.jbcl.control.*;
import borland.jbcl.layout.*;
import java.awt.event.*;
import java.util.*;
import java.net.*;
import java.io.*;


public class TanksClient extends Applet implements Runnable{
    final static boolean netGame = false;

    final static byte tpA = 1;
    final static byte tpB = 2;
    final static byte tpN = 0;
    final static float Change = 0.1f;
    Thread runner=null;
    int[] scrInfo = new int[1201];
    Tank a, b;
    int Turn=1, Win;
    int NumPlayers=2, WhoBegins = tpA;
    boolean DrawLine=true, InShoot = false, tropsInit = false;
    Dimension dime=size();
    Shoot s=new Shoot();
    Font fnt, oldfnt;
    playComputer CPU = new playComputer();
  //client/server
  boolean connected=false, logged = false, inNGame = false, myTurn = true, isChallenged = false, inGame = false;
  String host="localhost";
  int port = 100;
  ClientListener ourServer;
  ClientSender sender;
  Frame f = null;
  String challenger="Ginges Han";
  //visual objects
  Panel pnlTop = new Panel();
  Panel pnlClient = new Panel();
  Label lblSpeed = new Label();
  Label lblAngle = new Label();
  Button btnRefresh = new Button();
  VerticalFlowLayout verticalFlowLayout1 = new VerticalFlowLayout();
  GridBagLayout gridBagLayout = new GridBagLayout();
  Checkbox cbLine = new Checkbox();
  Button btnLog = new Button();
  Button btnSend = new Button();
  Panel pnlClientBtn = new Panel();
  TextArea taChat = new TextArea();
  TextField chatLine = new TextField();
  StatusBar statusBar = new StatusBar();
  List list = new List();
  FlowLayout flowLayout1 = new FlowLayout();
  Panel pnlPlayers = new Panel();
  Button btnNew = new Button();
  TextField txtOpponent = new TextField();
  Checkbox cbPlayer1Begins= new Checkbox();
  CheckboxGroup checkboxGroup1 = new CheckboxGroup();
  Checkbox cbPlayer2 = new Checkbox();
  Checkbox cbPlayer2Begins = new Checkbox();
  TextField txtMy = new TextField();
// sound
  boolean useSound = true, useSound2 = false;
  AudioClip notifySound;
  AudioClip explodeSound;
  AudioClip connectedSound;
  AudioClip logOnSound;
  AudioClip sendLogSound;
  AudioClip onlineSound;
  AudioClip gameOverSound;
  AudioClip errorSound;
  AudioClip deadSound;
  AudioClip wellDoneSound;
  AudioClip launchSound;
  AudioClip launch2Sound;



  public TanksClient() {
    try  {
      jbInit();
    }
    catch (Exception e) {
      e.printStackTrace();
    }
  }

  public void initSounds() {
    notifySound = this.getAudioClip(getCodeBase(),"sound/challenge.au");
    connectedSound = this.getAudioClip(getCodeBase(),"sound/connected.au");
    logOnSound = this.getAudioClip(getCodeBase(),"sound/logOn.au");
    sendLogSound = this.getAudioClip(getCodeBase(),"sound/sendLog.au");
    onlineSound = this.getAudioClip(getCodeBase(),"sound/online.au");
    gameOverSound = this.getAudioClip(getCodeBase(),"sound/gameOver.au");
    errorSound = this.getAudioClip(getCodeBase(),"sound/error.au");
    launchSound = this.getAudioClip(getCodeBase(),"sound/launch.au");
    launch2Sound = this.getAudioClip(getCodeBase(),"sound/launch2.au");
    wellDoneSound = this.getAudioClip(getCodeBase(),"sound/wellDone.au");
    deadSound = this.getAudioClip(getCodeBase(),"sound/Hdead.au");
    explodeSound = this.getAudioClip(getCodeBase(),"sound/explode.au");
  }

  private void jbInit() throws Exception {
    pnlClient.setLayout(verticalFlowLayout1);
    this.setLayout(gridBagLayout);
    cbPlayer2Begins.setLabel("Begins");
    cbPlayer2Begins.setCheckboxGroup(checkboxGroup1);
    cbPlayer2Begins.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer2Begins_itemStateChanged(e);
      }
    });
    cbPlayer1Begins.setLabel("Begins");
    cbPlayer1Begins.setCheckboxGroup(checkboxGroup1);
    cbPlayer2.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer2_itemStateChanged(e);
      }
    });
    cbPlayer1Begins.addItemListener(new java.awt.event.ItemListener() {
      public void itemStateChanged(ItemEvent e) {
        cbPlayer1Begins_itemStateChanged(e);
      }
    });
    pnlPlayers.setBackground(Color.cyan);
    pnlTop.setBackground(Color.cyan);
    pnlTop.setLayout(flowLayout1);
    pnlClient.setBackground(Color.cyan);
    lblSpeed.setBackground(Color.cyan);
    lblSpeed.setText("Speed:1000");
    lblAngle.setBackground(Color.cyan);
    lblAngle.setText("Angle:360");
    btnRefresh.setBackground(Color.cyan);
    btnRefresh.setLabel("Refresh");
    btnLog.setBackground(Color.cyan);
    btnLog.setLabel("Log ONF");
    btnSend.setBackground(Color.cyan);
    btnSend.setLabel("Challenge");
    taChat.setEditable(false);
    taChat.setRows(7);
    taChat.setColumns(12);
    chatLine.setColumns(12);
    chatLine.setEditable(true);
    chatLine.addKeyListener(new java.awt.event.KeyAdapter() {
      public void keyPressed(KeyEvent e) {
        chatLine_keyPressed(e);
      }
    });
    statusBar.setText("");
    list.setForeground(Color.black);
    btnNew.setBackground(Color.cyan);
    btnNew.setLabel("New Game");
    btnNew.addActionListener(new java.awt.event.ActionListener() {
      public void actionPerformed(ActionEvent e) {
        btnNew_actionPerformed(e);
      }
    });
    txtOpponent.setColumns(10);
    txtOpponent.addKeyListener(new java.awt.event.KeyAdapter() {
      public void keyPressed(KeyEvent e) {
        txtOpponent_keyPressed(e);
      }
    });
    txtOpponent.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        txtOpponent_textValueChanged(e);
      }
    });
    txtMy.setColumns(10);
    txtMy.addKeyListener(new java.awt.event.KeyAdapter() {
      public void keyPressed(KeyEvent e) {
        txtMy_keyPressed(e);
      }
    });
    txtMy.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        txtMy_textValueChanged(e);
      }
    });
    statusBar.setBackground(Color.cyan);
    cbLine.setBackground(Color.cyan);
    cbLine.setLabel("Line");
    this.add(pnlTop, new GridBagConstraints2(0, 1, 1, 1, 0.0, 0.0
            ,GridBagConstraints.NORTH, GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0));
    pnlTop.add(btnNew, null);
    pnlTop.add(lblSpeed, null);
    pnlTop.add(lblAngle, null);
    pnlTop.add(cbLine, null);
    pnlTop.add(btnRefresh, null);
    if (netGame) {
      this.add(pnlClient, new GridBagConstraints2(1, 1, 1, 1, 0.01, 0.9
            ,GridBagConstraints.NORTHEAST, GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0));
      pnlClient.add(statusBar, null);
      pnlClient.add(chatLine, null);
      pnlClient.add(taChat, null);
      pnlClient.add(list, null);
      pnlClient.add(pnlClientBtn, null);
      pnlClientBtn.add(btnSend, null);
      pnlClientBtn.add(btnLog, null);
    }  
    this.add(pnlPlayers, new GridBagConstraints2(0, 0, 2, 1, 1.0, 0.0
            ,GridBagConstraints.NORTH, GridBagConstraints.BOTH, new Insets(0, 0, 0, 10), 100, 0));
    pnlPlayers.add(txtMy, null);
    pnlPlayers.add(cbPlayer1Begins, null);
    pnlPlayers.add(cbPlayer2, null);
    pnlPlayers.add(txtOpponent, null);
    pnlPlayers.add(cbPlayer2Begins, null);
  }
  void updatePnlTop() {
    if ((inNGame)&&(isChallenged))
     updatePnlTop(false,true);
    else
     updatePnlTop(false,false);
  }
  void updatePnlTop(boolean all,boolean reverse) {
    if (WhosTurn(Turn)==tpA) {
      txtMy.setFont(fnt);
      txtOpponent.setFont(oldfnt);
    }
    else  {
      txtMy.setFont(oldfnt);
      txtOpponent.setFont(fnt);
    }
    this.txtMy.setText(a.getName());
    this.txtOpponent.setText(b.getName());
    txtMy.setBackground(a.getColor());
    txtOpponent.setBackground(b.getColor());
    if (all) {
      if (((WhoBegins==tpA)&&(!reverse))||((WhoBegins==tpB)&&(reverse))) {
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



     public void init() {
      Object ap = getParent();
       while (! (ap instanceof Frame))
         ap = ((Component)ap).getParent();
       f = (Frame) ap;
       initSounds();
       startSocket();
       this.resize(700,500);
       this.setSize(700,500);
       this.setBounds(0,0,700,500);
       cbPlayer2.setState(true);
       initGame();
       tropsInit = false;  // can't be init at 1st
       DrawLine = true;
       s.setLine(DrawLine);
       cbLine.setState(DrawLine);
       InShoot = false;
       fnt = new Font(txtMy.getFont().getName(),Font.BOLD,txtMy.getFont().getSize()+2);
       oldfnt = txtMy.getFont();
       txtMy.setFont(fnt);
       updatePnlTop(true,false);
       requestFocus();
       this.update(this.getGraphics());
     }
     public void initGame() {
       Dimension D=size();
       Point p = this.pnlClient.getLocation();
       D.width = p.x;
       Date theDate = new Date();
       Random R=new Random(theDate.getTime());
       initGame(R,D);
       if (NumPlayers==1) {
         CPU.init(b.getX(),b.getY(),a.getX(),a.getY());
         if (WhoBegins==tpB) {
           CPU.Think();
           String[] parm = new String[3];
           parm [0] = "abc";
           parm [1] = String.valueOf(CPU.getSpeed());
           parm [2] = String.valueOf(CPU.getAngle());
           this.shoot(PersistString.concat(parm));
         }
       }
     }
     public void initGame(Random R,Dimension D) {
      isChallenged=false;
      inGame = true;
      if (!logged) txtMy.setEditable(true);
      txtOpponent.setEditable(true);
      createScreen(R,D);
      initTroops(R,D);
      inNGame = false;
      myTurn = true;
      Turn = 1;
      Win = 0;
      NumPlayers = (cbPlayer2.getState()) ? 2 : 1;
      WhoBegins = (cbPlayer1Begins.getState()) ? tpA : tpB;
      updatePnlTop(true,false);
      repaint();
    }

    public void initTroops() {
      Dimension D=size();
      Point p = this.pnlClient.getLocation();
      D.width = p.x;
      Date theDate = new Date();
      Random R=new Random(theDate.getTime());
      initTroops(R,D);
    }
    public void initTroops(Random R,Dimension D) {
      int aX = (int)(R.nextDouble()*D.width)-15;
      if (aX<20) aX=20;
      String name = (tropsInit) ? a.getName() : this.challenger;
      a = new Tank(aX,scrInfo[aX],75,45,name,Color.yellow,D);
          aX = (int)(R.nextDouble()*D.width)-15;
      if (aX<20) aX=20;
      name = (tropsInit) ? b.getName() : "Mau";
      b = new Tank(aX,scrInfo[aX],75,45,name,Color.red,D);
      tropsInit = true;
    }

    private void createScreen() {
      Date theDate = new Date();
      Random R=new Random(theDate.getTime());
      createScreen(R,getSize());
    }
    private void createScreen(Random R,Dimension D) {
      int a,ai,b,i,hgt;
      i = 0;
      hgt = (int)(R.nextDouble()*D.height/2);
      do {
        a = (int)(R.nextDouble()*5)+1;
        b = (int)(R.nextDouble()*5)-2;
        ai = 0;
        do {
          hgt+=b;
          if (hgt<50) hgt = 50;
          if (hgt>(D.height-100)) hgt = D.height-100;
          scrInfo[i] = hgt;
          i++;
          ai++;
        } while ((ai!=a*5)&&(i<1200));
      } while (i<1200);
    }

    public void paint(Graphics g) {
      if (!tropsInit) initTroops();
      int i,T ;
      this.requestFocus();
      this.updatePnlTop();
      g.setColor(Color.cyan);
      Dimension d = size();
      Point p = this.pnlClient.getLocation();
      d.width = p.x;
      if (d!=dime) {
        a.setSize(d);
        b.setSize(d);
        dime = d;
      }
      g.fillRect(0,0,size().width,d.height);
      T = d.height;
      g.setColor(Color.green);
      for (i = 0;i<size().width;i++)
      {
        g.drawLine(i,T,i,T-scrInfo[i]);
      }
      a.paint(g);
      b.paint(g);
      Tank t;
      t = (WhosTurn(Turn)==tpA) ? a : b ;
      lblSpeed.setText("Speed :"+String.valueOf(t.getSpeed()));
      lblAngle.setText("Angle :"+String.valueOf(t.getAngle()));
      if (WhosTurn(Turn)==tpA) txtMy.setBackground(t.getColor());
      else                    txtOpponent.setBackground(t.getColor());
    }

    public boolean keyDown(Event evt,int key) {
      if ((!InShoot)&&(myTurn)&&(inGame)) {
        Tank t;
        if (WhosTurn(Turn)==tpA) t = a; else t = b;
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
                        try {
                          if (useSound) this.launchSound.play();
                        } catch (Error e) {};
                        s.init(size().height,t);
                        InShoot = true;
                        if (runner==null)
                           runner=new Thread(this);
                        runner.start();
                        if (useSound) {
                          Wait(400);
                          this.launchSound.stop();
                          if (InShoot) this.launch2Sound.loop();
                        }
                        if (this.inNGame) {
                          String speed = String.valueOf(a.getSpeed()),angle = String.valueOf(a.getAngle());
                          String parm[] = new String[4];
                          parm[0] = a.getName();
                          parm[1] = speed;
                          parm[2] = angle;
                          parm[3] = b.getName();
                          sendMsg("TokenMove",PersistString.concat(parm));
                          statusBar.setText("waiting for opponent move.");
                        }
                      }
        }
        lblSpeed.setText("Speed :"+String.valueOf(t.getSpeed()));
        lblAngle.setText("Angle :"+String.valueOf(t.getAngle()));
        t.paint(getGraphics());
      }
      return true;
    }

    public void shoot(String msg) {
      if ((useSound2)||((!inNGame)&&(useSound))) this.launchSound.play();
      String parm[] = PersistString.parse(msg);
      int Speed,Angle;
      Speed = Integer.parseInt(parm[1]);
      Angle = Integer.parseInt(parm[2]);
      b.setVars(Speed,Angle);
      lblSpeed.setText("Speed :"+String.valueOf(b.getSpeed()));
      lblAngle.setText("Angle :"+String.valueOf(b.getAngle()));
      b.paint(getGraphics());
      if (((useSound2)||((!inNGame)&&(useSound)))) {
        Wait(400);
        this.launchSound.stop();
        this.launch2Sound.loop();
      }
      s.init(size().height,b);
      InShoot = true;
      this.requestFocus();
      if (runner==null)
        runner=new Thread(this);
      runner.start();
    }
    public void stop() {
      if (runner!=null)
        runner = null;
      InShoot = false;
      if (((useSound2)||((!inNGame)&&(useSound)))) {
        this.launch2Sound.stop();
        this.explodeSound.play();
      }
      if (Turn==1) Turn=2;else Turn=1;
      if (inNGame) myTurn = !myTurn;
      Tank t = (WhosTurn(Turn)==tpA) ? a : b;
      lblSpeed.setText("Speed :"+String.valueOf(t.getSpeed()));
      lblAngle.setText("Angle :"+String.valueOf(t.getAngle()));
      if (WhosTurn(Turn)==tpA) {
        txtMy.setFont(fnt);
        txtOpponent.setFont(oldfnt);
      }
      else  {
        txtMy.setFont(oldfnt);
        txtOpponent.setFont(fnt);
        if ((NumPlayers==1)) {
          CPU.Think();
          String[] parm = new String[3];
          parm [0] = "abc";
          parm [1] = String.valueOf(CPU.getSpeed());
          parm [2] = String.valueOf(CPU.getAngle());
          this.shoot(PersistString.concat(parm));
        }
      }
      if (Win!=0) {
        if ((useSound2)||((!inNGame)&&(useSound))) {
          Wait(800);
          if (useSound) this.deadSound.play();
          Wait(1000);
        }
        t = (WhosTurn(Turn)==tpA) ? b : a;
        this.gameEnd(t.getName(),false);
      }
      this.launch2Sound.stop();  // if done before realy began
    }

    public void run() {
      Thread thisThread = Thread.currentThread();
      while (runner==thisThread) {
        if (InShoot) {
          s.incShoot();
          s.paint(getGraphics());
          Tank t = (WhosTurn(Turn)==tpA) ? b : a;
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
      if (str=="Refresh") repaint();
      if (str.equals("Log ON")) {
         startSocket();
      }
      if (str.equals("Log Off")) {
        sendMsg("Bye",a.getName());
        btnLog.setLabel("Log ON");
        btnSend.setLabel("Challenge");
        logged = false;
        port = 100;
        list.removeAll();
        txtMy.setEditable(true);
      }
      if (str.equals("Challenge")) {
        String rival = list.getSelectedItem();
        if ((rival!=null)&&(rival.indexOf(' ')!=-1)) {
            rival = rival.substring(0,rival.indexOf(' '));
            if (!rival.equals(a.getName())) {
               challenge(list.getSelectedItem());
            }
        }
      }
      if (str.equals("Resign")) {
        String parm[] = new String[2];
        parm[0] = a.getName();
        parm[1] = b.getName();
        sendMsg("Resign",PersistString.concat(parm));
        gameEnd(a.getName(),true);
      }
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
  private void startSocket() {
    System.out.println("startSocket");
    if (netGame) try {
      if (useSound) this.sendLogSound.play();
      Socket kkSocket =  new Socket(host,port);
      PrintWriter os = new PrintWriter(kkSocket.getOutputStream());
      //DataInputStream is = new DataInputStream(kkSocket.getInputStream());
      BufferedReader is = new BufferedReader(new InputStreamReader(kkSocket.getInputStream()));
      String fromServer;
      os.println("Hello");
      os.flush();
      if ((fromServer = is.readLine()) != null) {
        System.out.println("CV" +String.valueOf(port) + "Received: " + fromServer);
        port = new Integer(fromServer).intValue();
        connected=true;
        if (useSound) {
          Wait(300);
          this.sendLogSound.stop();
          Wait(2);
          this.connectedSound.play();
        }
      }
      os.close();
      is.close();
      kkSocket.close();
      //kkSocket = new Socket("ghamer", port);
      kkSocket = new Socket(host,port);
      ourServer = new ClientListener(this,kkSocket);
      ourServer.start();
      sender = new  ClientSender(kkSocket);
      sender.start();
      LogOnDialog log = new LogOnDialog(f,"Log to games club!!!","enter user name and password...",true);
      log.resize(280,180);
      if (useSound) {
        Wait(1200);
        this.logOnSound.play();
      }
      int i=log.go();
      if (i==0) {
         sendMsg("Name",log.getName()+'['+log.getPass()+"]2");
         this.challenger = log.getName();
      }
     }
    catch (UnknownHostException e) {
      if (useSound) this.errorSound.play();
     this.statusBar.setText("can't connect  " + e.getMessage());
//my    System.err.println(res.getString("UNKNOWN_HOST") + e);
    }
    catch (Exception e) {
      if (useSound) this.errorSound.play();
//my      statusBar.setText(res.getString("CONNECTION_ERROR") + e);
     this.statusBar.setText("can't connect  " + e.getMessage());
      System.err.println("startSocket " + e);
      e.printStackTrace();
    }
  }

  public void gameEnd(String Who,boolean resign) {
    if (inGame) {
      if ((useSound2)||((useSound)&&(!inNGame))) this.gameOverSound.play();
      inGame = false;
      isChallenged = false;
      this.txtOpponent.setEditable(true);
      String parm[] = new String[3];
      String val;
      val = myTurn ? "1" : "-1";
      if (resign) val = (Who==a.getName()) ? "1" : "-1";
      parm[0] = a.getName();
      parm[1] = b.getName();
      parm[2] = val;
      if (inNGame) sendMsg("GOver",PersistString.concat(parm));
      btnSend.setLabel("Challenge");
      String Q=new String();
      if (resign) Q=Who + " resigned,Play again?";
      else if (inNGame) Q = Who+"Wins,challenge "+b.getName()+ " for a rematch ?";
        else Q=Who + " wins,Play again ?";

      int i=-1;
      GameOver go;
      if ((inNGame)&&(!resign)) go = new GameOver(f,Q,true);
      else                      go = new GameOver(f,Q,false);
      inNGame = false;
      i = go.getResult();

      Win=0;
      Turn = 1;
      NumPlayers = (cbPlayer2.getState()) ? 2 : 1;
      WhoBegins = (cbPlayer1Begins.getState()) ? tpA : tpB;
      Turn = 1;
      if (i==1) {
        initGame();
        if ((NumPlayers==1)&&(WhoBegins==tpB)) {  //cpu
        }
      }
      if (i==2) {
        this.cbPlayer1Begins.setState(true);
        challenge(b.getName()+"  11");
      }
      if (i==3) {
        this.cbPlayer2Begins.setState(true);
        challenge(b.getName()+"  11");
      }
      repaint();
    }
  }
  void setLogged() {
    if (useSound) this.onlineSound.play();
    logged = true;
    btnLog.setLabel("Log Off");
    txtMy.setEditable(false);
  }
  void passError() {
    if (useSound) this.logOnSound.play();
    LogOnDialog log = new LogOnDialog(f,"Log to games club!!!","incorrect password...",true);
    log.resize(280,180);
    int i=log.go();
    if (i==0) {
       sendMsg("Name",log.getName()+'['+log.getPass()+"]2");
       a.setName(log.getName());
    }
  }
  void userLogged() {
    if (useSound) this.logOnSound.play();
    LogOnDialog log = new LogOnDialog(f,"Log to games club!!!","this user is already logged,enter new...",true);
    log.resize(280,180);
    int i=log.go();
    if (i==0) {
       sendMsg("Name",log.getName()+'['+log.getPass()+"]2");
       a.setName(log.getName());
    }
  }
  void sendMsg(String msgid,String[] parm) {
    String msg = PersistString.concat(parm);
    sendMsg(msgid,msg);
  }

  void sendMsg(String msgid,String msg)  {
    try {
      System.out.println("Sending " + msgid + " " + msg );
      ServerMessage smsg = new ServerMessage(0,msgid,msg);
      if (sender == null )
        System.out.println("sendMsg - sender is null??");
      else {
        synchronized (sender) {
          sender.msgque.addElement(smsg);
          sender.notify();
        }
        if (msgid.equals("Bye") || msgid.equals("Dead"))  {
          System.out.println("sendMsg setting sender to null");
          sender = null;
        }
      }
    }
    catch (Exception e ) {System.out.println("sendMsg " + e); }
  }

  void fillList(String msg) {
    System.out.println("CV processing List");
    int index = 0;
    int oldindex = 0;
    int matchchar = '?';
    String newname;
    list.removeAll();
    if (msg != null) {
      while (index != -1)  {
        index = msg.indexOf(matchchar,oldindex);
        System.out.println(index);
        if (index != -1) {
          newname = msg.substring(oldindex+1,index-1);
          oldindex = index +1;
          char c = msg.charAt(index-1);
          if ((c=='0')|(c=='2')) list.addItem(newname);  //only in this game type
          System.out.println(newname);
        }
        list.setVisible(true);
      }
    }
  }


  void chatLine_keyPressed(KeyEvent e) {
    if (e.getKeyCode()==e.VK_ENTER) {
      if (e.isShiftDown()) {
        String to = list.getSelectedItem();
        if (to!=null) {
          to = to.substring(0,to.indexOf(' ')).trim();
          sendMsg("Message",to+"<-"+a.getName()+":"+chatLine.getText());
        }
        else sendMsg("Chat",a.getName()+":"+chatLine.getText());
      }
      else sendMsg("Chat",a.getName()+":"+chatLine.getText());
      chatLine.setText("");
    }
  }
  void challenge(String linedata) {
    //strip off rating
    challenger = linedata.substring(0,linedata.indexOf(' '));
    try {
        Dimension D=size();
        Point p = this.pnlClient.getLocation();
        D.width = p.x;
        Date theDate = new Date();
        String[] parm = new String[6];
        parm[0] = String.valueOf(theDate.getTime());//gameTime.getText(); //Random -- for screencreate
        System.out.println("Challenge " + challenger + " " +  parm[0]) ;
        parm[1] =  String.valueOf(D.width);//moveTime.getText(); or WhoBegins //for createScreen
        parm[2] = challenger;
        parm[3] = a.getName();
        parm[4] =  String.valueOf(D.height);//moveTime.getText(); or WhoBegins //for createScreen
        parm[5] = (cbPlayer1Begins.getState()) ? "1" : "2";
        //String l =  gt +" " + mt +" " + challenger;
        statusBar.setText("waiting for challenger.");
        sendMsg("Challenge",PersistString.concat(parm));
      }
      catch (NumberFormatException e){
      }
  }

  void txtOpponent_textValueChanged(TextEvent e) {
     if ((!inNGame)&&(NumPlayers==2)) b.setName( txtOpponent.getText());
  }

  void txtMy_textValueChanged(TextEvent e) {
    if (!logged) a.setName(  txtMy.getText());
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
      b.setName( "White Player");
      txtOpponent.setEditable(true);
    }
    else {
      b.setName( "CPU");
      txtOpponent.setEditable(false);
    }
    repaint();
  }

  void btnNew_actionPerformed(ActionEvent e) {
    if (inNGame) {
      String parm[] = new String[3];
      String val;
      val = myTurn ? "1" : "-1";
      parm[0] = a.getName();
      parm[1] = b.getName();
      parm[2] = val;
      sendMsg("GOver",PersistString.concat(parm));
      btnSend.setLabel("Challenge");
      inNGame = false;
    }
    NumPlayers = (cbPlayer2.getState()) ? 2 : 1;
    WhoBegins = (cbPlayer1Begins.getState()) ? tpA : tpB;
    initGame();
    if ((NumPlayers==1)&&(WhoBegins==tpB)) { //cpu should begin
    }
    repaint();
  }
  int WhosTurn(int Turn) {
    if (((WhoBegins==tpA)&&(Turn%2==1))||((WhoBegins==tpB)&&(Turn%2==0))) return tpA;
    if (((WhoBegins==tpA)&&(Turn%2==0))||((WhoBegins==tpB)&&(Turn%2==1))) return tpB;
    return tpN;
  }

  void txtMy_keyPressed(KeyEvent e) {
    if (e.getKeyCode()==e.VK_ENTER) requestFocus();
  }

  void txtOpponent_keyPressed(KeyEvent e) {
    if (e.getKeyCode()==e.VK_ENTER) requestFocus();
  }
  void Wait(long mm) {
    for (double i=0;i<mm*100;i+=0.01) {};
  }

}




