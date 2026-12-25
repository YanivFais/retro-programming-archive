
import java.net.*;
import java.io.*;

import java.util.*;
/**Receives messages from the ChessServer
 * This thread is created at logon and listens and processes messages from the server
*/
public class ClientListener extends Thread {
//ChessViewer app;
  TTTClient app;
  String msg;
  Socket kkSocket;
  DataInputStream is;
//my  PlayerListListener listListener = null;
//my  ResourceBundle res = ResourceBundle.getBundle("IGame.client.Res");

  public ClientListener(TTTClient app,Socket kkSocket) {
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
               if (app.useSound2)
                 app.notifySound.play();
               app.taChat.append(smsg.msg + "\n");
               app.statusLine.setText("recieved chat message.");
               app.validate();
               app.update(app.getGraphics());
               app.repaint();
             }
             if (smsg.msgid.equals(ServerMessage.LIST)) {
               if (app.useSound2)
                 app.notifySound.play();
               app.fillList(smsg.msg);
               app.statusLine.setText("users list changed.");
               app.update(app.getGraphics());
               app.repaint();
             }
             if (smsg.msgid.equals(ServerMessage.TOKEN_MOVE)) {
               app.addMove(smsg.msg);
               app.statusLine.setText("opponent moved.");
               app.validate();
               app.update(app.getGraphics());
               app.repaint();
             }
             if (smsg.msgid.equals(ServerMessage.RESIGNED)) {
               app.statusLine.setText("opponent resigned.");
               app.update(app.getGraphics());
               app.repaint();
               app.gameEnd(app.opponentName,true);
             }
             if (smsg.msgid.equals(ServerMessage.CHALLENGED)) {
               if (app.useSound2)
                 app.notifySound.play();
               String[] parm = PersistString.parse(smsg.msg);
               synchronized (this){
                 int index = smsg.msg.indexOf(' ');
                 int index2 = smsg.msg.indexOf(' ',index+1);
                 app.challenger = parm[2];
                 WannaPlay wannaplay  = new WannaPlay(app.f,app,parm);
                 wannaplay.pack();
                 wannaplay.setBounds(200,200,350,170);
                 wannaplay.setVisible(true);
               }
             }
             if (smsg.msgid.equals(ServerMessage.GAME_ACCEPTED)) {
               if (app.useSound2)
                 app.notifySound.play();
               String parm[] = PersistString.parse(smsg.msg);
               app.opponentName = app.challenger;
//my               app.opponentName = opponent;
               app.NP = 2;
               app.initGame();
               app.updatePnlTop(true,false);
               app.txtOpponent.setEditable(false);
               app.inNGame = true;
               app.playing = true;
               app.btnSend.setLabel("Resign");
//               app.whoBegins =  Byte.valueOf(parm[1]).byteValue();  // this is TTT WB
               if (app.whoBegins == app.tpX) app.myTurn = true; else app.myTurn=false;
               app.statusLine.setText(app.challenger+" accepted challenge,good luck!");
               app.update(app.getGraphics());
               app.repaint();
             }
             if (smsg.msgid.equals(ServerMessage.REFUSED)) {
               if (app.useSound2)
                 app.notifySound.play();
               app.statusLine.setText(app.challenger+" refused.");
               app.update(app.getGraphics());
               app.repaint();
             }
           }
       }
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

