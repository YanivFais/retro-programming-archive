package IGame.client3;

import java.util.*;
import java.net.*;
import java.io.*;
import java.applet.*;
import java.awt.*;

public class test extends Applet {
  String host="localhost";
  int port = 100;
  ClientListener ourServer;
  Button schat = new Button("SChat");
  Button exit = new Button("Exit");

  test() {
     init();
  }
  public void init() {
//    startsocket();
    add(schat);
    add(exit);
  }

/*  public static void main(String[] arguments) {
    test t = new test();
   // init();
  }*/
  private void startsocket() {
    System.out.println("startsocket");
    try {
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
///my      sender = new  ClientSender(kkSocket);
//my      sender.start();
//my      pDialog = new LogonDialog(this);
//my      pDialog.setVisible(true);*/
    }
    catch (UnknownHostException e) {
//  my    statusLine.setText(res.getString("CONNECTION_ERROR") + e);
//my    System.err.println(res.getString("UNKNOWN_HOST") + e);
    }
    catch (Exception e) {
//my      statusLine.setText(res.getString("CONNECTION_ERROR") + e);
      System.err.println("startsocket " + e);
      e.printStackTrace();
    }
  }

  public boolean action(Event evt,Object arg) {
    if (evt.target instanceof Button) {
       String text = (String)arg;
//       if (text.equals("SChat")) Schat;
       if (text.equals("Exit")) repaint();
    }
    return false;
  }
  public void paint(Graphics g) {
    repaint();
  }

}
