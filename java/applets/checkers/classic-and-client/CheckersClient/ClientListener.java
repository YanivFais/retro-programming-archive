
import java.net.*;
import java.io.*;
import java.awt.Dimension;

import java.util.*;
/**Receives messages from the ChessServer
 * This thread is created at logon and listens and processes messages from the server
*/
public class ClientListener extends Thread {
//ChessViewer app;
  CheckersClient app;
  String msg;
  Socket kkSocket;
  DataInputStream is;
//my  PlayerListListener listListener = null;
//my  ResourceBundle res = ResourceBundle.getBundle("IGame.client.Res");

  public ClientListener(CheckersClient app,Socket kkSocket) {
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
             if (smsg.msgid.equals(ServerMessage.WELCOME)) {
               app.setLogged();
             }
             if (smsg.msgid.equals(ServerMessage.PASS_ERROR)) {
               app.passError();
             }
             if (smsg.msgid.equals(ServerMessage.USER_LOGGED)) {
               app.userLogged();
             }
             if (smsg.msgid.equals(ServerMessage.CHAT)) {
                app.taChat.append(smsg.msg + "\n");
                app.statusBar.setText("recieved chat message.");
                app.statusBar.update(app.getGraphics());
               app.repaint();
               if (app.useSound2)
                 app.notifySound.play();
             }
             if (smsg.msgid.equals(ServerMessage.LIST)) {
               app.fillList(smsg.msg);
               app.statusBar.setText("users list changed.");
               app.repaint();
               if (app.useSound2)
                 app.notifySound.play();
             }
             if (smsg.msgid.equals(ServerMessage.TOKEN_MOVE)) {
               app.makeMove(smsg.msg);
               app.statusBar.setText("opponent moved.");
               app.repaint();
             }
             if (smsg.msgid.equals(ServerMessage.RESIGNED)) {
               app.statusBar.setText("opponent resigned.");
               app.statusBar.update(app.getGraphics());
               app.repaint();
               app.gameEnd(app.opponentName,true);
             }
             if (smsg.msgid.equals(ServerMessage.CHALLENGED)) {
               String[] parm = PersistString.parse(smsg.msg);
               synchronized (this){
                 int index = smsg.msg.indexOf(' ');
                 int index2 = smsg.msg.indexOf(' ',index+1);
                 app.challenger = parm[2];
                 WannaPlay wannaplay  = new WannaPlay(app.f,app,parm);
                 wannaplay.pack();
                 wannaplay.setBounds(200,200,350,170);
                 wannaplay.setVisible(true);
                 if (app.useSound2)
                   app.notifySound.play();
               }
             }
             if (smsg.msgid.equals(ServerMessage.GAME_ACCEPTED)) {
               String parm[] = PersistString.parse(smsg.msg);
               app.opponentName=app.challenger;
//my               app.opponentName = opponent;
               app.initGame();
               app.inNGame = true;
               app.NumPlayers = 2;
               app.txtMy.setEditable(false);
               app.txtOpponent.setEditable(false);
               app.btnSend.setLabel("Resign");
               app.WhoBegins =  Byte.valueOf(parm[1]).intValue();  // this is TTT WB
               if (app.WhoBegins == app.Red) app.myTurn = true; else app.myTurn=false;
               app.updatePnlBottom(true,false);
               app.statusBar.setText(app.challenger+" accepted challenge,good luck!");
               app.repaint();
               if (app.useSound2)
                 app.notifySound.play();
             }
             if (smsg.msgid.equals(ServerMessage.REFUSED)) {
               app.statusBar.setText(app.challenger+" refused.");
               app.repaint();
               if (app.useSound2)
                 app.notifySound.play();
             }
           }
       }
    }
    catch (Exception e) {
      if (app.sender != null) {
        e.printStackTrace();
        System.err.println("CV Exception:  " + e);
      }
    }
    try {
      is.close();
      kkSocket.close();
    }
    catch (Exception e) {}
  } //end of method run

}   //end of class ClientListener

