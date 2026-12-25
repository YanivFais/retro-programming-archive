package IGame.server3;

import java.io.*;
import java.util.*;
import java.lang.*;

class LPlayers {
  private static Vector players   = new Vector();
  private static Vector users   = new Vector();
  private final static File userlist     = new File("users.txt");  //file that holds player list
  private static int numPlayers = 0;
  private static int numUsers = 0;

  void LPlayers() {
    readUserList();
  }

  static public void readUserList() {
    try {
      if (userlist.exists()) {
        FileInputStream fs = new FileInputStream(userlist);
        DataInputStream ds = new DataInputStream(fs);
        InputStreamReader isr  = new InputStreamReader(ds);
        BufferedReader br = new BufferedReader(isr);
        APlayer temp;
        String inputData;
        while (true) {
          inputData =  br.readLine();
          if (inputData == null || inputData.length() < 10)
            break;
          else  {
            //System.out.println(inputData);
            temp = new APlayer(inputData) ;
            users.addElement(temp);
            numUsers++;
          }
        }
        fs.close();
      }
      else
        System.out.println("player database " + userlist.getAbsolutePath() + " not found ");

        System.out.println("Read " + numUsers + " playerId records from " + userlist.getAbsolutePath());
    }
    catch (Exception e) {System.out.println("Exception  after reading " + numUsers + " " + e);}
  }

  static public void writeUserList() {
    FileOutputStream fo = null;
    PrintWriter ps = null;
    //System.out.println("Trying to write out updated player List")  ;
    try {
      fo = new FileOutputStream(userlist);
      ps = new PrintWriter(fo);
    }
    catch (Exception e) {System.out.println("Things look bad for the home team");}
    APlayer p = null;
    if (ps != null) {
      for (int e = 0;e<numUsers;e++) {
         p=(APlayer)users.elementAt(e);
        //System.out.println("Writing " + p.player );
        ps.println(p.output());
      }
      System.out.println("Updated the player List");
      ps.flush();
      ps.close();
    }
  }

  int addPlayer(String GUser,String GPass,int GT) {//must fix to get all data
    APlayer p = new APlayer(GUser,GPass,GT);
    players.addElement(p);
    numPlayers++;
    return numPlayers-1;
  }
  int addPlayer(APlayer p) {  //must fix to get all data
    players.addElement(p);
    numPlayers++;
    return numPlayers-1;
  }
  int addUser(String GUser,String GPass) {  //must fix to get all data
    APlayer p = new APlayer(GUser,GPass,0);
    users.addElement(p);
    numUsers++;
    return numUsers-1;
  }

  APlayer getPlayer(String Guser) {
    int j=-1;
    for (int i=0;i<numPlayers;i++) {
      APlayer p = (APlayer)players.elementAt(i);
      String GU = p.getUser();
      if (GU.equals(Guser)) j=i;
    }
    if (j!=-1) return (APlayer)players.elementAt(j);else return null;
  }
  APlayer getPlayerByPort(int Port) {
    int j=-1;
    for (int i=0;i<numPlayers;i++) {
      APlayer p = (APlayer)players.elementAt(i);
      int GU = p.send.portNum;
      if (GU==Port) j=i;
    }
    if (j!=-1) return (APlayer)players.elementAt(j);else return null;
  }
  APlayer getUser(String Guser) {
    int j=-1;
    for (int i=0;i<numUsers;i++) {
      APlayer p = (APlayer)users.elementAt(i);
      String GU = p.getUser();
      if (GU.equals(Guser)) j=i;
    }
    if (j!=-1) return (APlayer)users.elementAt(j);else return null;
  }
  APlayer getPlayerAt(int i) {
    return (APlayer)players.elementAt(i);
  }
  int getPlayerI(String Guser) {
    int j=-1;
    for (int i=0;i<numPlayers;i++) {
      APlayer p = (APlayer)players.elementAt(i);
      String GU = p.getUser();
      if (GU.equals(Guser)) j=i;
    }
    return j;
  }
  int removePlayer(String Guser) {
    int j=getPlayerI(Guser);
    if (j!=-1) {
      numPlayers--;
      players.removeElementAt(j);
    }
    return j;
  }
  int removePlayer(int portNum) {
    int j=-1;
    for (int i=0;i<numPlayers;i++) {
      if (portNum==((APlayer)players.elementAt(i)).send.portNum) j=i;
    }
    if (j!=-1) {
      numPlayers--;
      players.removeElementAt(j);
      return j;
    }
    return j;
  }
  int setPlayerGame(String Guser,String opponent) {
    APlayer p=getPlayer(Guser);
    int j=getPlayerI(Guser);
    if (p!=null) {
      p.setGame(opponent);
      players.setElementAt(p,j);
      return 0;
    }
    return -1;
  }

  SendThread getPlayerSend(String Guser) {
    APlayer p = getPlayer(Guser);
    if (p!=null) return p.send; else return null;
  }
  boolean isPlayerPlaying(String Guser) {
    APlayer p = getPlayer(Guser);
    if (p!=null) return p.isPlaying(); else return false;
  }
  int getPlayerRating(String Guser) {
    APlayer p = getPlayer(Guser);
    if (p!=null) return p.getRating(); else return -1;
  }
  int getPlayerGameType(String Guser) {
    APlayer p = getPlayer(Guser);
    if (p!=null) return p.getGameType(); else return -1;
  }
  int setPlayerGameType(String Guser,int GT) {
    APlayer p = getPlayer(Guser);
    if (p!=null) { p.setGameType(GT); return 0; } else return -1;
  }

  int setPlayerSend(String Guser,SendThread st) {
    APlayer p = getPlayer(Guser);
    if (p!=null) {
      p.send = st;
      return 0;
    } else return -1;
  }

  int setPlayerPlaying(String Guser,boolean l) {
    APlayer p = getPlayer(Guser);
    if (p!=null) {
      p.setPlaying(l);
      return 0;
    } else return -1;
  }

  int checkUser(String Guser,String GPass) {
    APlayer p = getUser(Guser);
    if (p!=null) return p.checkUser(Guser,GPass);else return -1;
  }

  boolean getPlayerLogged(String Guser) {
    APlayer p = getPlayer(Guser);
    if (p!=null) return true;else return false;
  }

  public int getNumPlayers() { return numPlayers; }

  public int getNumUsers() { return numUsers; }
}
