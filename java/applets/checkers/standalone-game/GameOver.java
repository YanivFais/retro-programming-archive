
import java.awt.*;
import java.applet.*;
//import borland.jbcl.layout.*;

public class GameOver extends Dialog {
//    VerticalFlowLayout verticalFlowLayout1 = new VerticalFlowLayout();
    FlowLayout verticalFlowLayout1 = new FlowLayout();
    Button btnOK;
    Button btnCancel;
    Button btnChallengeI;
    Button btnChallengeHe;
    int result=0;
    GameOver(Frame frame,String S1,boolean Net) {
      super(frame,S1,true);
      btnOK = new Button("New Game");
      btnCancel = new Button("Cancel");
      if (Net) {
        btnChallengeI = new Button("Challenge!!!,I Begin...");
        btnChallengeHe = new Button("Challenge!!!,S/He Begins...");
        this.add(btnChallengeI, null);
        this.add(btnChallengeHe, null);
      }
      this.setLayout(verticalFlowLayout1);
      add(btnOK);
      add(btnCancel);
      if (!Net) resize(200,140);else resize(350,350);
      show();
    }
    public boolean action(Event evt,Object arg) {
      if (evt.target instanceof Button) {
        String label = (String) arg;
        if (label.equals("New Game")) {
          result = 1;
          hide();
          return true;
        }
        if (label.equals("Challenge!!!,I Begin...")) {
          result = 2;
          hide();
          return true;
        }
        if (label.equals("Challenge!!!,S/He Begins...")) {
          result = 3;
          hide();
          return true;
        }
        if (label.equals("Cancel")) {
          result = 0;
          hide();
          return true;
        }
      }
      return false;
    }
    public int getResult() { return result; };
    public Insets insets() {
      return new Insets(30,50,50,50);
    }



}

