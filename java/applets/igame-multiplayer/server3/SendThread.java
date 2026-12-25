
package IGame.server3;

import java.net.*;
import java.util.*;
import java.io.*;

class SendThread extends Thread {
  ServerSocket serverSocket = null;
  String socketNum;
  int portNum;
  String outputLine;
  private Vector msgque = null;
  PrintWriter os;

  SendThread(int port) {
    outputLine = "?";
    try {
      portNum = port;
      socketNum = String.valueOf(port);
      serverSocket = new ServerSocket(port);
      msgque = new Vector(5,5);
    }
    catch (IOException e) {
      System.out.println("Could not listen on port:"+4444+", "+e);
      System.exit(1);
    }
  }

  void handleBye(ServerMessage smsg) {
    String name = smsg.msg;
    System.out.println(name + "was not playing");
    if (name!="") {
        if (GameServer.players.isPlayerPlaying(name)) {
        SendThread opponent = GameServer.players.getPlayerSend(name);
        String parm[] = new String[2];
        parm[0] = name;
        parm[1] = GameServer.players.getPlayer(name).getOpponent();
        smsg.msgid = "Resign";
        smsg.msg = PersistString.concat(parm);
        opponent.addMsg(smsg);
        System.out.println("removed "+parm[0]);
      }
    }
    else  if (GameServer.players.getPlayerByPort(portNum)!=null)
      if (GameServer.players.getPlayerByPort(portNum).isPlaying()) {
        SendThread opponent = GameServer.players.getPlayerByPort(portNum).send;
        String parm[] = new String[2];
        parm[0] = GameServer.players.getPlayerByPort(portNum).getUser();
        parm[1] = GameServer.players.getPlayerByPort(portNum).getOpponent();
        smsg.msgid = "Resign";
        smsg.msg = PersistString.concat(parm);
        opponent.addMsg(smsg);
        System.out.println("removed "+parm[0]);
      }
    if (GameServer.players.removePlayer(name)==-1)
      GameServer.players.removePlayer(this.portNum);
    updateLists();
  }

  void addMsg(int portNum,String msgid,String msg) {
    addMsg(new ServerMessage(portNum,msgid,msg));
  }
  synchronized void addMsg(ServerMessage msg) {
    msgque.addElement(msg);
    notify();
  }

  //void handlemove -- don't handle

  void handleInfo(ServerMessage smsg) {
/*    PlayerId p = (PlayerId) PlayerId.usersByUser.get(smsg.msg);
    if (p!=null) {
      String temp = p.password;
      if (smsg.msgid.equals("Info"))
        p.password = " ";
      os.println(smsg.msgid + " " + p.output());
      os.flush();
      p.password = temp;
    }
    else
      System.out.println("Don't know " + smsg.msg);*/
  }

  void handleUpdateInfo(ServerMessage smsg) {
/*    String oldId = name.id;
    String oldUser = name.user;
    int oldRating = name.rating;
    int oldGamesPlayed = name.gamesPlayed;
    name.read(smsg.msg);
    name.id = oldId;
    name.user = oldUser;
    name.rating = oldRating;
    name.gamesPlayed = oldGamesPlayed;
    name.isDirty();*/
  }

  //Offer draw or abort
  void handleOffers(ServerMessage smsg) {
/*    if (smsg.port != portNum)  {
      os.println(smsg.msgid);
      os.flush();
    }
    else {
      if (opponent != null) {
        opponent.addMsg(smsg);
        //synchronized (opponent) {
       //	  opponent.msgque.addElement(smsg);
       	//  opponent.notify();
        //}
      }
      System.out.println("remembering the offer until it is refused");
      //gameover takes care of itself
      int offer = Game.DRAWOFFER;
      if (smsg.msg.equals("OfferAbort"))
        offer = Game.ABORTOFFER;
      game.setOffer(name.user,offer);
    }*/
  }
  void handleChat(ServerMessage smsg) {
    if (smsg.port != portNum)  {
      System.out.println("ST report Chat" );
      os.println(smsg.msgid + " " + smsg.msg);
      os.flush();
    }
    else {
      os.println(smsg.msgid+" "+smsg.msg);
      os.flush();
      for (int e=0;e<GameServer.players.getNumPlayers();e++) {
          SendThread t = GameServer.players.getPlayerAt(e).send;
          if (t!=this) t.addMsg(smsg);
      }
    }
  }
  void handleMessage(ServerMessage smsg) {
    if (smsg.port != portNum)  {
      System.out.println("ST report Chat" );
      os.println(smsg.msgid + " " + smsg.msg);
      os.flush();
    }
    else {
      String to = smsg.msg;
      to = to.substring(0,to.indexOf("<-"));
      smsg.msg = smsg.msg.substring(smsg.msg.indexOf("<-")+2);
      smsg.msgid = "Chat";
      SendThread t = GameServer.players.getPlayerSend(to);
      if (t!=this) t.addMsg(smsg);
      os.println(smsg.msgid+" "+smsg.msg);
      os.flush();
    }
  }

  void handleResign(ServerMessage smsg) {
    if (smsg.port != portNum) {
      os.println(smsg.msgid + " " +smsg.msg);
      os.flush();
    }
    else  {
      smsg.msgid= ("Resigned");
      String msgData[] = PersistString.parse(smsg.msg);
      String s1=msgData[0],s2=msgData[1];
      SendThread opponent = GameServer.players.getPlayerSend(s2);
      if (opponent != null)
        opponent.addMsg(smsg);
        //synchronized (opponent) {
        //  opponent.msgque.addElement(smsg);
        //  opponent.notify();
       // }
    }
  }

  void handleTokenMove(ServerMessage smsg) {
    if (smsg.port != portNum) {
      os.println(smsg.msgid + " " + smsg.msg);
      os.flush();
    }
    else {
      String msgData[] = PersistString.parse(smsg.msg);
      String name = msgData[0];
      String Sopponent = msgData[3];
      SendThread opponent = GameServer.players.getPlayerSend(Sopponent);
      if (opponent != null)
        opponent.addMsg(smsg);
        //synchronized (token) {
        //  token.msgque.addElement(smsg);
       	//  token.notify();
        //}*/
    }
  }
  void handleGameOver(ServerMessage smsg)
  {
    String msgData[] = PersistString.parse(smsg.msg);
    String s1=msgData[0],s2=msgData[1];
    int val = Integer.parseInt(msgData[2]);
    APlayer p1 = GameServer.players.getPlayer(s1);
    APlayer p2 = GameServer.players.getPlayer(s2);
    if (p1!=null) p1.endGame(-val);
    if (p2!=null) p2.endGame(+val);
  }        //end this game

  void handleGameAccept(ServerMessage smsg) {
    if (smsg.msgid.equals("GameAccept")) {
      String [] parm = PersistString.parse(smsg.msg);
      String s1,s2;
      s1=parm[2];
      s2=parm[3];
      GameServer.players.setPlayerGame(s2,s1);
      GameServer.players.setPlayerGame(s1,s2);
      smsg.msgid= ("GameAccepted");
      SendThread st = GameServer.players.getPlayerSend(s1);
      st.addMsg(smsg); //see it's realy p2 ! p1 (/???)
    }
    else { //tell the criginator the good news
      os.println(smsg.msgid + " " + smsg.msg);
      os.flush();
    }
  }

  void handleAccepts(ServerMessage smsg) {
    if (smsg.port != portNum) {
      os.println(smsg.msgid);
      os.flush();
    }
    else {
      String p1,p2;
      p1=smsg.msg.substring(0,smsg.msg.indexOf(" "));
      p2=p1.substring(smsg.msg.indexOf(" "),smsg.msg.length()-smsg.msg.indexOf(" "));
      SendThread opponent = GameServer.players.getPlayerSend(p2);
      if (opponent != null)
        opponent.addMsg(smsg);
       // synchronized (opponent) {
       //	  opponent.msgque.addElement(smsg);
       //   opponent.notify();
       // }
    }
  }

  void handleName(ServerMessage smsg) {
    System.out.println("MS"  + socketNum + " Name " + smsg.msg);
    int canLog = isGoodLogon(smsg.msg);
    if (canLog==0) {
      os.println("Welcome");
      os.flush();
      //deliver messages , if any
/* my   int count =  name.message.size();
      if (count > 0) {
        for (int i=0;i<count;i++) {
          os.println("Chat " + name.message.elementAt(i));
          os.flush();
        }
        name.message.removeAllElements();
        name.isDirty();
      }*/
    }
    else {
      if (canLog==-1) os.println("PassError");
      if (canLog==-2) os.println("UserLogged");
      os.flush();
    }
  }

  void handleChallenges(ServerMessage smsg) {
    if (smsg.msgid.equals("Challenge")) {
      try {
        String msgData[] = PersistString.parse(smsg.msg);
        String s1=msgData[2],s2=msgData[3];
        if ((!GameServer.players.isPlayerPlaying(s1))
        &&(!GameServer.players.isPlayerPlaying(s2))
        &&(GameServer.players.getPlayerGameType(s1)==GameServer.players.getPlayerGameType(s2))) {
          GameServer.players.setPlayerPlaying(s1,true);  //so no one will challenge him now
          SendThread opponent = GameServer.players.getPlayerSend(s1);
//my chkopponent.Playing = true;
          os.println("Status Challenged " + s1);
          os.flush();
/*          String[] parameter = new String[5];
          parameter[0] = msgData[0]; //time per game
          parameter[1] = msgData[1]; //added time per move | Whobegins
          parameter[2] = s2; //challenger
          parameter[3] = String.valueOf(GameServer.players.getPlayerRating(s1));//challenger rating
          parameter[4] = s1; //challengee
          parameter[5] = String.valueOf(GameServer.players.getPlayerRating(s2)); //challengee rating*/
          msgData[2] = msgData[3];
          msgData[3] = s1;
          smsg.msg =  PersistString.concat(msgData);
          smsg.msgid = "Challenged";
            //smsg.msg = key + name.user;
          opponent.addMsg(smsg);
            //synchronized (opponent) {
              //opponent.msgque.addElement(smsg);
              //opponent.opponent = this;
              //opponent.notify();
            //}
        }
  //      else //do nothing - you are about to be challenged
        } catch (ArrayIndexOutOfBoundsException e) {};
      }
      else {
        os.println(smsg.msgid + " " + smsg.msg);
        os.flush();
      }
  }
  void handleRefuseChallenge(ServerMessage smsg) {
    smsg.msgid = "RefusedChallenge";
    String msgData[] = PersistString.parse(smsg.msg);
    String s1=msgData[0],s2=msgData[1];
    GameServer.players.setPlayerPlaying(s1,false);
    SendThread opponent = GameServer.players.getPlayerSend(s2);
    if (opponent != null)
      opponent.addMsg(smsg);
      //synchronized (opponent) {
      //  opponent.msgque.addElement(smsg);
      //  opponent.notify();
      //}
  }

  void handleRefused(ServerMessage smsg)   {
//    game.setOffer(name.user,0);
/*    if (smsg.port != portNum) {
      os.println(smsg.msgid);
      os.flush();
    }
  /*  else {
      if (opponent != null)
        opponent.addMsg(smsg);
        //synchronized (opponent) {
        //  opponent.msgque.addElement(smsg);
        //  opponent.notify();
        //}
    }*/
  }

  void handleRefusedChallenge(ServerMessage smsg)     {
    //GameServer.playerList.put(name.user,this);
/*    isPlaying = false;
    opponent = null;*/
    os.println("Refused " + smsg.msg);
    os.flush();
    System.out.println("refused");
  }

  public void run() {
    System.out.println("MS running" + socketNum);
    if (serverSocket == null)
      return;
    Socket clientSocket = null;
    try {
      clientSocket = serverSocket.accept();
    }
    catch (IOException e) {
      System.out.println("Accept failed: " + 1957 + ", " + e);
      System.exit(1);
    }
    try {
      //System.out.println("set up data streams");
      new ListenThread(clientSocket,this).start();
      os = new PrintWriter(clientSocket.getOutputStream());
      //os = new PrintStream(new BufferedOutputStream(clientSocket.getOutputStream(), 1024), false);

//      suspendList = new Vector(10);
      String inputLine;
      ServerMessage smsg;
      String oldname;
      System.out.println("ST Waiting for Stuff to do" + socketNum);
      if (msgque == null)
        System.out.println("ST null msgque?? - crash coming");
alive: {
      while (true) {
        synchronized (this) {
          if (msgque.isEmpty()) {
            try {
              System.out.println("ST waiting");
              wait();
            }
            catch  (InterruptedException e){System.out.println("ST woke up");}
          }
          else
            System.out.println("ST queued up");
          smsg = (ServerMessage) msgque.firstElement();
          System.out.println("ST msg" + String.valueOf(portNum) + String.valueOf(smsg.port) + smsg.msgid + " " + smsg.msg);
          msgque.removeElementAt(0);
        }
        if (smsg.msgid.equals("Bye") || smsg.msgid.equals("dead")) {
          handleBye(smsg);
          if (smsg.msgid.equals("dead"))
            break alive; //if they said bye, they can logon again
        }
        else
      //if (smsg.msgid.equals("Move"))
//        handleMove(smsg);
  //else
        if (smsg.msgid.equals("Moved")) {
          if (smsg.port != portNum) {
            os.println(smsg.msgid + " " + smsg.msg);
            os.flush();
          }
      	}
        else
        if (smsg.msgid.startsWith("GOver")) {
          handleGameOver(smsg);
        }
        else
        if (smsg.msgid.startsWith("Info"))
          handleInfo(smsg) ;
        else
        if (smsg.msgid.equals("UpdateInfo"))
          handleUpdateInfo(smsg) ;
        else
        if (smsg.msgid.equals("TokenMove"))
          handleTokenMove(smsg)  ;
        else
        if (smsg.msgid.equals("LogonList")){
          os.println("playerList " + getInfoList());
          os.flush();
        }
        else
        if (smsg.msgid.equals("playerList")){

          //os.println("playerList " +
          getplayerList();
          //os.flush();
        }
        else
        if (smsg.msgid.equals("Token"))
          opponentParted(smsg);
        else
        if (smsg.msgid.equals("Name"))
          handleName(smsg);
        else
        if (smsg.msgid.equals("List")) {
          os.println(getList());
          os.flush();
          System.out.println("MS"  + socketNum + " ListF:" );
        }
        else
        if (smsg.msgid.startsWith("Offer"))
          handleOffers(smsg);
        else
        if (smsg.msgid.equals("Chat"))
          handleChat(smsg) ;
        else
        if (smsg.msgid.equals("Message"))
          handleMessage(smsg) ;
        else
        if (smsg.msgid.startsWith("Resign"))
          handleResign(smsg)  ;
        else
        if (smsg.msgid.startsWith("GameAccept"))
          handleGameAccept(smsg);
        else
        if (smsg.msgid.startsWith("Accept"))
          handleAccepts(smsg);
        else
        if (smsg.msgid.startsWith("Challenge"))
          handleChallenges(smsg);
        else
        if (smsg.msgid.equals("RefuseChallenge"))
          handleRefuseChallenge(smsg);
        else
        if (smsg.msgid.equals("Refused"))
          handleRefused(smsg)  ;
        else
        if (smsg.msgid.equals("RefusedChallenge"))
          handleRefusedChallenge(smsg) ;
        else
        if (smsg.msgid.equals("UpdateUser"))
          updateUser(smsg.msg);
	else
          System.out.println("MS ignored " + smsg.msgid);
      	}
      }
      System.out.println("closing socket " + portNum);
//my    if (name != null)
// my     GameServer.playerList.remove(name.user) ;  //should be gone by now anyway
      if (GameServer.players.getPlayerByPort(this.portNum)!=null)
        if (GameServer.players.getPlayerByPort(this.portNum).isPlaying()) {
          SendThread opponent = GameServer.players.getPlayerByPort(portNum).send;
          String parm[] = new String[2];
          parm[0] = GameServer.players.getPlayerByPort(portNum).getUser();
          parm[1] = GameServer.players.getPlayerByPort(portNum).getOpponent();
          smsg.msgid = "Resign";
          smsg.msg = PersistString.concat(parm);
          opponent.addMsg(smsg);
          System.out.println("removed "+parm[0]);
        }
      GameServer.players.removePlayer(this.portNum);
      os.close();
      clientSocket.close();
    }
    catch (IOException e) {
      e.printStackTrace();
    }
    finally {
      GameServer.portIdle(portNum);
      updateLists();
      if (serverSocket != null) {
        try {
          serverSocket.close();
        }
        catch (IOException e) {
          e.printStackTrace();
        }
        serverSocket = null;
      }
    }
  }

  String getInfoList() {
/*    int playerCount = GameServer.playerList.size();
    System.out.println("getInfoList -playercount = " + playerCount);
    String[] dataArray = new String[playerCount * 3] ;
    int i = 0;
    for (Enumeration e = GameServer.playerList.elements() ; e.hasMoreElements() ;) {
      SendThread np = (SendThread)e.nextElement();
      //PlayerId player = (PlayerId)e.nextElement();
      dataArray[i++] = String.valueOf(np.name.rating);
      dataArray[i++] = np.name.user;
      dataArray[i++] = np.name.name;
    }
    return PersistString.concat(dataArray);*/
    return "";
  }

  void getplayerList() {
/*    int userCount =   PlayerId.usersByUser.size();
    System.out.println("getplayerList playerCount=" + userCount);

    Enumeration e = PlayerId.usersByUser.elements();
    while (e.hasMoreElements()) {
      int count = userCount;
      if (userCount > 30)
      count = 30;
      String[] dataArray = new String[count * 3] ;
      int i = 0;
      for ( ; e.hasMoreElements() && i < 30;) {
        PlayerId player = (PlayerId)e.nextElement();
        dataArray[i++] = String.valueOf(player.rating);
        dataArray[i++] = player.user;
        dataArray[i++] = player.name;
        userCount--;
      }
      os.println("playerList " + PersistString.concat(dataArray));
      os.flush();
      yield();
    }*/
  }

  String getList()   {
    String outputLine = "List ";
    for (int j=0;j<GameServer.players.getNumPlayers();j++) {
      outputLine = outputLine + 'G' + GameServer.players.getPlayerAt(j).toString() + '?';
    }
    return outputLine;
  }


  protected void opponentParted(ServerMessage msg) {
    os.println(msg.msgid );
    os.flush();
    os.println("Chat " + msg.msg);
    os.flush();
    //String oppName = token.name.user;
    System.out.println("OpponentParted " + msg.msg ) ;
//    opponent = null;
//    token = null;
//    game.chat(new ServerMessage(msg.port,"Chat",msg.msg));
  }


  void updateUser(String msg) {
/*    int index = msg.indexOf('[');
    String password = msg.substring(0,index);
    int index1 = msg.indexOf(index+1,'[');
    String email = msg.substring(index+1,index1);
    index =  msg.indexOf(index1+1,'[');
    String name = msg.substring(index1+1,index);
    index1 = msg.indexOf(index+1,'[');
    String location = msg.substring(index+1,index1);
    String extra = msg.substring(index1+1);
    this.name.update(password,email,name,location,extra);*/
  }

  int isGoodLogon(String msg){
    int index = msg.indexOf('[');
    int index2 = msg.indexOf(']');
    String password = msg.substring(index +1,index2).trim();
    String user = msg.substring(0,index).trim();
    String GT = msg.substring(index2+1).trim();
    int gameType = Integer.parseInt(GT);
    //check her for user
    int found = GameServer.players.checkUser(user,password);
    if (found==-1) {
      System.out.println("Adding " + user + " " + password);
      GameServer.players.addUser(user,password);
      GameServer.players.addPlayer(GameServer.players.getUser(user));
      GameServer.players.setPlayerSend(user,this);
      GameServer.players.setPlayerGameType(user,gameType);
      GameServer.players.setPlayerPlaying(user,false);
      updateLists();
      return 0;
    }
    else if ((found==0)&&(GameServer.players.getPlayerLogged(user)==false)) {
      GameServer.players.addPlayer(GameServer.players.getUser(user));
      GameServer.players.setPlayerSend(user,this);
      GameServer.players.setPlayerGameType(user,gameType);
      GameServer.players.setPlayerPlaying(user,false);
      updateLists();
      return 0;
    }
    else if (GameServer.players.getPlayerLogged(user)==true) return -2;
    else return -1;
  }

  public void updateLists() {
    SendThread np;
    String l = getList();
    l = l.substring(l.indexOf(' '));
    for (int e = 0; e<GameServer.players.getNumPlayers();e++) {
      np = ((APlayer)GameServer.players.getPlayerAt(e)).send;
      if (np!=null) {
        np.addMsg(0,"List",l);
      }
    }
  }
} //end of class


