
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
  String[] parm;
  int WB;
  Label timeControlLabel = new Label();
  GridLayout dialogLayout = new GridLayout();
  Panel buttonBar = new Panel();
  Label text1 = new Label();
  Label text2 = new Label();
  String timeControl;
  Panel panel1 = new Panel();
  GridLayout gridLayout1 = new GridLayout();
  CheckersClient dlgParent;
  /**Constructor
  *param Frame parent The Frame of this dialogs parent
  *param ChessViewer theapp
  *param String[] parm the parsed message data from the Challenge message
  */
  public WannaPlay(Frame parent,CheckersClient theapp,String [] parm) {
    super(parent,"",false);
    setTitle("Want to play?");
    enableEvents(AWTEvent.WINDOW_EVENT_MASK);
    dlgParent =  theapp;
    opponent = parm[2];
    WB = Integer.parseInt(parm[1]);
    this.parm = parm;
    jbInit();
    add(dlgPanel);
    timeControlLabel.setText("");  //don't care about times it's TTT game
    if (WB==theapp.Red)  text2.setText("you get white,you don't get to begin...");else text2.setText("you get white,you'll get to begin...");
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
    text2.setText("");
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
      dlgParent.sendMsg("GameAccept",parm);
      dlgParent.opponentName=opponent;
      dlgParent.WhoBegins =  WB; // this is WB
      dlgParent.inNGame = true;
      dlgParent.NumPlayers = 2;
      if (dlgParent.WhoBegins == dlgParent.Red) dlgParent.myTurn = false; else dlgParent.myTurn=true;

      dlgParent.initGame();
      dlgParent.txtMy.setEditable(false);
      dlgParent.txtOpponent.setEditable(false);
      dlgParent.isChallenged = true;
      dlgParent.btnSend.setLabel("Resign");
      dlgParent.repaint();
      if (WB==dlgParent.Red) {
        dlgParent.myTurn = false;
        dlgParent.statusBar.setText("Game ON!!!,wait for opponent move...");
      }
      else {
        dlgParent.myTurn = true;
        dlgParent.statusBar.setText("Game ON!!!,you begin...");
      }
      dlgParent.updatePnlBottom(true,true);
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




