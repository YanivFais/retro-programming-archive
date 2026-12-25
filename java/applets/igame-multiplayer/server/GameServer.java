
package IGame.server;

import java.net.*;
import java.util.*;
import java.io.*;
import IGame.client.ServerMessage;

public class GameServer extends Thread
{
  static Hashtable playerList = new Hashtable();
  static Hashtable gameList = new Hashtable();
  static boolean availablePort[];
  static int maxConnections = 50;
  final static int basePort = 101;
  static boolean shutDown = false;
  static int warningTime = 2;
  static int socketNum;

  public static void main(String args[]) {
    GameServer sm = new GameServer();
    for (int i=0;i<args.length;i++) {
      if (args[i].startsWith("connections=")) {
        try {
          maxConnections = Integer.parseInt(args[i].substring(12));
        }
        catch (Exception e) {
          System.out.println("connections param " + args[i] + "not a valid int");
        }
      }
      else System.out.println("don\'t know what to do with " + args[i]);
    }
    socketNum=basePort;
    sm.start();
  }
  static void portIdle(int portNum) {
    System.out.println("giving back port " +portNum);
    availablePort[portNum-basePort] = true;
  }
  static int getPortNumber() {
    for (int i=socketNum-basePort;i<maxConnections;i++) {
      if (availablePort[i]) {
        socketNum = i + basePort + 1;
        availablePort[i] = false;
        return i + basePort;
      }
    }
    System.out.println("looking from the beginning");
    for (int i=0;i<maxConnections;i++) {
      if (availablePort[i]) {
        socketNum = i + basePort + 1;
        availablePort[i] = false;
        return i + basePort;
      }
    }
    return 0;
  }

  public void run() {
    File shutDownFile = new File("shutdown.txt");
    if (shutDownFile.exists())
      shutDownFile.renameTo(new File("shutdown.abc"));
    PlayerId.readUserFile();
    Thread h = new HelloThread();
    h.start();
    while (true) {
      synchronized (this) {
        try {
          wait(60000);
        }
        catch (InterruptedException e) {
        }
      }
      if (shutDownFile.exists()) {
        System.out.println("we be shutting down now...");
        shutDown = true;
        synchronized (h) {
          h.stop();
        }
//        sendWarning(shutDownFile);
//          suspendGames();
        PlayerId.writeUserList();
        break;
      }
      PlayerId.writeUserList();
    }
    System.out.println("TTFN");
    System.exit(0);
  }

  public void suspendGames() {
    SendThread np;
    for (Enumeration e = GameServer.playerList.elements();e.hasMoreElements();) {
      np = (SendThread)e.nextElement();
      np.addMsg(0,"Bye","");
    }
  }

  public void sendWarning(File shutDownFile) {
    SendThread np;
    System.out.println("tell people they have " +warningTime+ " minutes");
    for (Enumeration e = GameServer.playerList.elements(); e.hasMoreElements();) {
      np = (SendThread)e.nextElement();
      if (np!=null) {
        np.addMsg(0,"Status","Game Server shutting down in " + warningTime+ " minutes - sorry");
      }
    }
    synchronized (this) {
      try {
        wait(60000*warningTime);
      }
      catch (InterruptedException e) {}
    }
  }

}

