
import java.net.*;
import java.io.*;

import java.util.*;
/**Receives messages from the ChessServer
 * This thread is created at logon and listens and processes messages from the server
*/
public class ClientListener extends Thread {
//ChessViewer app;
  Conn app;
  String msg;
  Socket kkSocket;
  DataInputStream is;
//my  PlayerListListener listListener = null;
//my  ResourceBundle res = ResourceBundle.getBundle("IGame.client.Res");

  public ClientListener(Conn app,Socket kkSocket) {
    super("ClientListener");
    this.kkSocket = kkSocket;
    this.app = app;
  }

  public  ClientListener() {
    super("ClientListener");
  }

  public  void run() {
    try{
      String fromServer;
      DataInputStream is = new DataInputStream(kkSocket.getInputStream());
      Reader reader = new InputStreamReader(is);
      BufferedReader bufferedReader = new BufferedReader(reader);
      int blank = 32;
      int offset = 0;
      ServerMessage smsg = new ServerMessage(0,"","");
      while (true) {
        if ((fromServer = bufferedReader.readLine()) != null) {
          System.out.println("CV Received: " + fromServer);
          offset = fromServer.indexOf(blank);
          if (offset > 0) {
            smsg.msgid = fromServer.substring(0,offset);
            smsg.msg = fromServer.substring(offset+1); //don't want the space char
          }
          else {
            smsg.msgid = fromServer;
           	smsg.msg = null;
          }
          if (smsg.msgid.equals(ServerMessage.CHAT)) {
              app.textArea.append(smsg.msg + "\n");
          }
          if (smsg.msgid.equals(ServerMessage.LIST)) {
            app.fillList(smsg.msg);
          }
        }
      }
//    }
    }
    catch (Exception e) {
/*my      if (app.sender != null) {
        e.printStackTrace();
        System.err.println("CV Exception:  " + e);
      }*/
    }
    try {
      is.close();
      kkSocket.close();
    }
    catch (Exception e) {}
  } //end of method run

}   //end of class ClientListener

