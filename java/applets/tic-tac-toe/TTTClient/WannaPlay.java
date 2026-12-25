
import java.awt.*;
import java.util.*;
import java.awt.event.ActionEvent;
import java.awt.event.WindowEvent;
import java.awt.event.ActionListener;
/**Displays the Dialog when a player has been challenged for a game
* initiates a message to the server with the players response
*/
public class WannaPlay extends Dialog //implements OkCancelDialog
{
  Panel dlgPanel = new Panel();
  Button yes = new Button();
  Button no = new Button();
  String opponent;
  byte WB;
  String[] parm;
  Label timeControlLabel = new Label();
  GridLayout dialogLayout = new GridLayout();
  Panel buttonBar = new Panel();
  Label text1 = new Label();
  Label text2 = new Label();
  String timeControl;
  Panel panel1 = new Panel();
  GridLayout gridLayout1 = new GridLayout();
  TTTClient dlgParent;
  /**Constructor
  *param Frame parent The Frame of this dialogs parent
  *param ChessViewer theapp
  *param String[] parm the parsed message data from the Challenge message
  */
  public WannaPlay(Frame parent,TTTClient theapp,String [] parm) {
    super(parent,"",false);
    setTitle("Want to play?");
    enableEvents(AWTEvent.WINDOW_EVENT_MASK);
    if (parm.length < 6)
      System.out.println("WannaPlay expected six parameters, found " + parm.length);
    dlgParent =  theapp;
    opponent = parm[2];
    WB = Byte.parseByte(parm[1]);
    this.parm = parm;
    jbInit();
    add(dlgPanel);
    timeControlLabel.setText("");  //don't care about times it's TTT game
    if (WB==dlgParent.tpO)  {
      text2.setText("You get O,you get to begin...");
    }
    else {
      text2.setText("You get O,you don't get to begin...");
    }
    text1.setText("Do you want to play "+opponent+" ?");
  }

  private void jbInit() {
    dialogLayout.setRows(4);
    dialogLayout.setColumns(1);
    gridLayout1.setHgap(6);
    buttonBar.setLayout(gridLayout1);
    dlgPanel.setLayout(dialogLayout);
    dlgPanel.add(text1);
    dlgPanel.add(text2);
    timeControlLabel.setText(""/*,"ime Control"*/);
    text2.setText("You get O");
    text1.setText("Do you want to play ?") ;
    dlgPanel.add(timeControlLabel);
    dlgPanel.add(panel1, null);
    panel1.add(buttonBar);
    buttonBar.add(yes);
    buttonBar.add(no);
    yes.setLabel("Yes");
//my  yes.addActionListener(new OkButtonListener(this));
    no.setLabel("No");
//my  no.addActionListener(new CancelButtonListener(this));
  }
  /**So System Close acts like pressing No
  */
  protected void processWindowEvent(WindowEvent e)  {
    if (e.getID() == WindowEvent.WINDOW_CLOSING)
      cancel();
    else
      super.processWindowEvent(e);
  }

  /**the OkCancelDialog method that the OkButtonListener calls when its receives an action
  */
  public void ok() {
    parm[0] = String.valueOf(WB);
    dlgParent.sendMsg("GameAccept",parm);
    dlgParent.opponentName = opponent;
    dlgParent.NP = 2;
    dlgParent.WB = WB; // this is TTT WB
    dlgParent.initGame();
    dlgParent.inNGame = true;
    dlgParent.playing = true;
    dlgParent.whoBegins = WB;  // this is TTT WB
    dlgParent.txtMy.setEditable(false);
    dlgParent.txtOpponent.setEditable(false);
    dlgParent.isChallenged = true;
    dlgParent.updatePnlTop(true,true);
    dlgParent.btnSend.setLabel("Resign");
    dlgParent.repaint();
    if (WB == dlgParent.tpO) {
      dlgParent.myTurn = true;
      dlgParent.statusLine.setText("Game ON!!!,you begin...");
    }
    else {
      dlgParent.myTurn=false;
      dlgParent.statusLine.setText("Game ON!!!,wait for opponent's move...");
    }
    dispose();
  }

  /**The OkCancelInterface method that the CancelButtonListener calls when its receives an action
  */
  public void cancel() {
  String parm[] = new String[2];
  parm[0] = dlgParent.myName;
  parm[1] = opponent;
    dlgParent.sendMsg("RefuseChallenge",PersistString.concat(parm)) ;
//    dlgParent.opponentName = null; // dont erase
    //  synchronized (dlgParent){
    //    dlgParent.notify();

    // }
    hide();
    dispose();
  }
  public boolean action(Event evt,Object arg) {
    if (evt.target instanceof Button) {
       String text = (String)arg;
       if (text.equals("Yes")) ok();
       if (text.equals("No")) cancel();
       return true;
    }
    return false;
  }
}


