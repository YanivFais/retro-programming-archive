import java.util.*;
import java.net.*;
import java.io.*;
import java.applet.*;
import java.awt.*;
import com.sun.java.swing.*;
import borland.jbcl.layout.*;
import java.awt.event.*;

public class Conn extends Applet {
  String host="localhost";
  int port = 100;
  ClientListener ourServer;
  ClientSender sender;

  GridBagLayout gridBagLayout1 = new GridBagLayout();
  Label lblName = new Label();
  TextField tfName = new TextField();
  Label lblPass = new Label();
  TextField tfPass = new TextField();
  Button btnLog = new Button();
  TextField tfStr = new TextField();
  Button btnChat = new Button();
  List list = new List();
  TextArea textArea = new TextArea();
  Button btnUpdate = new Button();


  private void LogOn(String login,String pass) {
    sendMsg("Name",login + "[" + pass) ;
  }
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
      sender = new  ClientSender(kkSocket);
      sender.start();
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
       if (text.equals("Log ON!")) {
         LogOn(tfName.getText(),tfPass.getText());
         btnLog.setLabel("Log Off!");
       }
       if (text.equals("Log Off!")) {
         sendMsg("Bye","Bye") ;
         btnLog.setLabel("Log ON!");
       }
       if (text.equals("Send!")) {
         sendMsg("Chat",tfName.getText()+":"+tfStr.getText()) ;
       }
       if (text.equals("Update!")) {
         sendMsg(ServerMessage.LIST,"") ;
       }
    }
    return false;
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

//    Vector v = listContents;

    list.removeAll();
//    v.removeAllElements();
    if (msg != null) {
      while (index != -1)  {
        index = msg.indexOf(matchchar,oldindex);
        System.out.println(index);
        if (index != -1) {
//          v.addElement(msg.substring(oldindex,oldindex+1));
          newname = msg.substring(oldindex+1,index);
          oldindex = index +1;
	        list.addItem(newname);
          System.out.println(newname);
        }
        list.setVisible(true);
      }
    }
  }



  public Conn() {
    try  {
      jbInit();
      startsocket();
//    logon("orit","yf1");
      resize(400,400);
    }
    catch (Exception e) {
      e.printStackTrace();
    }
  }

  private void jbInit() throws Exception {
    lblName.setText("Name:");
    tfName.setText("my name");
    lblPass.setText("Password:");
    tfPass.setEchoChar('*');
    tfPass.setColumns(10);
    btnLog.setLabel("Log ON!");
    tfStr.setText("Chat Here");
    btnChat.setLabel("Send!");
    textArea.setText("");
    btnUpdate.setLabel("Update!");
    this.setLayout(gridBagLayout1);
    this.add(lblName, new GridBagConstraints2(0, 0, 1, 1, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0));
    this.add(tfName, new GridBagConstraints2(1, 0, 1, 1, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.NONE, new Insets(10, 10, 10, 10), 0, 0));
    this.add(lblPass, new GridBagConstraints2(2, 0, 1, 1, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.NONE, new Insets(10, 10, 10, 10), 0, 0));
    this.add(tfPass, new GridBagConstraints2(3, 0, 1, 1, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.NONE, new Insets(10, 10, 10, 10), 0, 0));
    this.add(btnLog, new GridBagConstraints2(5, 0, 1, 1, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.NONE, new Insets(10, 10, 10, 10), 0, 0));
    this.add(tfStr, new GridBagConstraints2(0, 1, 5, 1, 0.5, 0.0
            ,GridBagConstraints.WEST, GridBagConstraints.BOTH, new Insets(10, 10, 10, 10), 0, 0));
    this.add(btnChat, new GridBagConstraints2(5, 1, 1, 2, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.BOTH, new Insets(0, 10, 10, 10), 1, 1));
    this.add(list, new GridBagConstraints2(6, 1, 1, 4, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.BOTH, new Insets(10, 10, 10, 10), 10, 0));
    this.add(textArea, new GridBagConstraints2(0, 3, 6, 1, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.BOTH, new Insets(0, 0, 0, 0), 0, 0));
    this.add(btnUpdate, new GridBagConstraints2(6, 0, 1, 1, 0.0, 0.0
            ,GridBagConstraints.CENTER, GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0));
    this.resize(400,400);
  }

}
