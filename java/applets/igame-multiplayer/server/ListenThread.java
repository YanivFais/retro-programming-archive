
package IGame.server;

import java.net.*;
import java.io.*;
import java.util.Enumeration;
import IGame.client.ServerMessage;

public class ListenThread extends Thread
{
  SendThread t;
  DataInputStream is;
  ServerMessage smsg;
  Socket s;

  ListenThread(Socket s ,SendThread t) {
    this.t = t;
    this.s = s;
  }

  public void run() {
    try{
      is = new DataInputStream(new BufferedInputStream(s.getInputStream()));
      InputStreamReader isr  = new InputStreamReader(is);
      BufferedReader br = new BufferedReader(isr);
      String inputLine = new String();
      int port;
      String msgid = new String();
      String message = new String();
      int offset;
      //int blank = 32;
      System.out.println("ListenThread - we are listening to " + String.valueOf(t.portNum));
      while ((inputLine = br.readLine()) != null && !inputLine.startsWith("Bye ")) {
        offset = inputLine.indexOf(' ');
       	//System.out.println("LT-"  + String.valueOf(t.portNum) + " Received:" + inputLine);
        if (offset  > 0) {
          msgid = inputLine.substring(0,offset);
          //System.out.println("LT smsg   msgid:" + msgid);
          message = inputLine.substring(offset+1); //don't store the space
          smsg = new ServerMessage(t.portNum,msgid,message);
          System.out.println("ListenThread smsg " + String.valueOf(t.portNum)  +" msgid:" +
                             smsg.msgid + "msg:" + smsg.msg);
          t.addMsg(smsg);
          //synchronized (t) {
          //  t.msgque.addElement(smsg);
          //  t.notify();
          //}
        }
        else
          System.out.println("ListenThread read weird line"  );
      }
      is.close();
    }
    catch (IOException e) {
      System.out.println("ListenThread " + t.portNum + e  );
      //e.printStackTrace();
    }
    catch (Exception e) {
      System.out.println("ListenThread " + t.portNum + e  );
      e.printStackTrace();
    }
    System.out.println("ListenThread " + t.portNum + "going byebye"  );
    smsg = new ServerMessage(t.portNum,"dead","");
    t.addMsg(smsg);
    //synchronized (t) {
    //  t.msgque.addElement(smsg);
    //  t.notify();
    //}
  }
}
