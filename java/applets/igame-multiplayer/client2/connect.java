
package IGame.client2;

import java.awt.* ;
import java.awt.event.*;
import java.net.*;
import java.applet.*;
import java.io.*;
import java.util.*;
import java.beans.*;

//import IGame.client.*;
//import IGame.client.board.*;

//import IGame.client.PersistString;
//import IGame.client.ServerMessage;
//import IGame.client.ClientSender;

public class connect extends com.sun.java.swing.JApplet implements Runnable {

  ClientSender sender;      //This thread sends data to server
//  ClientListener ourServer; //the thread that listens to the sever
//  boolean imageLoadError = false;
  ResourceBundle res = ResourceBundle.getBundle("IGame.client2.Res");
  String host = "localhost"; //HOST parameter default data
  ClientListener ourServer; //the thread that listens to the sever


  connect() {
    startsocket();
    chat();
  }
  public void run() {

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

  public void startsocket() {
    int port = 100;
    System.out.println("startsocket");
    try {
//my      statusLine.setText(res.getString("Connecting_"));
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
//my      pDialog = new LogonDialog(this);
//my      pDialog.setVisible(true);
    }
    catch (UnknownHostException e) {
//  my    statusLine.setText(res.getString("CONNECTION_ERROR") + e);
      System.err.println(res.getString("UNKNOWN_HOST") + e);
    }
    catch (Exception e) {
//my      statusLine.setText(res.getString("CONNECTION_ERROR") + e);
      System.err.println("startsocket " + e);
      e.printStackTrace();
    }
  }

  public void chat() {
      sendMsg("Chat","Player" + ":" + "Hey") ;
  }
  public static void main(String[] arguments) {
    connect t = new connect();
  }

}
