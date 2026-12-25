import java.awt.*;
//import borland.jbcl.layout.*;
//import borland.jbcl.control.*;
import java.awt.event.*;

public class gameInfo extends Dialog {
  GridBagLayout gridBagLayout1 = new GridBagLayout();
  Label lblWin = new Label();
  TextField textFieldX = new TextField();
  TextField textFieldY = new TextField();
  Scrollbar scrollbarX = new Scrollbar();
  Scrollbar scrollbarY = new Scrollbar();
  Button btnNew = new Button();
  Button btnQuit = new Button();
  Label lblY = new Label();
  Label lblX = new Label();

  TextField textMonsters = new TextField("    ",10);
  Label lblNumMonsters = new Label();
  Scrollbar scrollbarMonsters = new Scrollbar();

  private int result = 0;
  int getResult() { return result; }
  int getMazeX() { return scrollbarX.getValue(); }
  int getMazeY() { return scrollbarY.getValue(); }
  int getNumMonsters() { return scrollbarMonsters.getValue(); }

  public gameInfo(Frame f,String s,long secs,int MazeX,int MazeY,int numMonsters,long points) {
    super(f,s,true);
    try  {
      jbInit();
    }
    catch (Exception e) {
      e.printStackTrace();
    }
    if (secs>0) {
      if (points>=0) lblWin.setText("You win,your score:"+String.valueOf(points)+",your time:"+String.valueOf(secs)+" seconds!!!");
      else           lblWin.setText("You lose,your score:"+String.valueOf(-points)+",your time:"+String.valueOf(secs)+" seconds!!!");
    }
    else        lblWin.setText("New Game");
    this.scrollbarX.setValue(MazeX);
    this.textFieldX.setText(String.valueOf(MazeX));
    this.scrollbarY.setValue(MazeY);
    this.textFieldY.setText(String.valueOf(MazeY));
    this.textMonsters.setText(String.valueOf(numMonsters));
    this.scrollbarMonsters.setValue(numMonsters);
    this.resize(300,230);
  }
  public int go() {
    show();
    return result;
  }
  GridBagConstraints setConstraints(int x,int y,int w,int h) {
    GridBagConstraints gbc = new GridBagConstraints ();
    gbc.gridx = x;
    gbc.gridy = y;
    gbc.gridheight = h;
    gbc.gridwidth = w;
    return gbc;
//    gbc.insets = i;
//    gbc.weightx = wx;
//    gbc.weighty = wy;
//    gbc.fill = fill;
//    gbc.anchor = anchor;
  }
  private void jbInit() throws Exception {
    lblWin.setText("You win in 10000 secons!!!");
    textFieldX.setColumns(5);
    textFieldX.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        textFieldX_textValueChanged(e);
      }
    });
    textFieldY.setColumns(5);
    textFieldY.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        textFieldY_textValueChanged(e);
      }
    });
    textMonsters.setColumns(5);
    textMonsters.addTextListener(new java.awt.event.TextListener() {
      public void textValueChanged(TextEvent e) {
        textFieldMonsters_textValueChanged(e);
      }
    });
    scrollbarX.setOrientation(0);
    scrollbarX.setMinimum(5);
    scrollbarX.setMaximum(256);
    scrollbarX.setUnitIncrement(1);
    scrollbarX.setBlockIncrement(10);
    scrollbarX.setVisibleAmount(0);
    scrollbarX.addAdjustmentListener(new java.awt.event.AdjustmentListener() {
      public void adjustmentValueChanged(AdjustmentEvent e) {
        scrollbarX_adjustmentValueChanged(e);
      }
    });
    scrollbarY.setOrientation(0);
    scrollbarY.setMinimum(5);
    scrollbarY.setMaximum(256);
    scrollbarY.setUnitIncrement(1);
    scrollbarY.setBlockIncrement(10);
    scrollbarY.setVisibleAmount(0);
    scrollbarY.addAdjustmentListener(new java.awt.event.AdjustmentListener() {
      public void adjustmentValueChanged(AdjustmentEvent e) {
        scrollbarY_adjustmentValueChanged(e);
      }
    });
    scrollbarMonsters.setOrientation(0);
    scrollbarMonsters.setMinimum(0);
    scrollbarMonsters.setMaximum(11);
    scrollbarMonsters.setLineIncrement(1);
    scrollbarMonsters.setBlockIncrement(5);
    scrollbarMonsters.setVisibleAmount(0);
    scrollbarMonsters.addAdjustmentListener(new java.awt.event.AdjustmentListener() {
      public void adjustmentValueChanged(AdjustmentEvent e) {
        scrollbarMonsters_adjustmentValueChanged(e);
      }
    });
    btnNew.setLabel("New Game");
    btnNew.addActionListener(new java.awt.event.ActionListener() {
      public void actionPerformed(ActionEvent e) {
        btnNew_actionPerformed(e);
      }
    });
    btnQuit.setLabel("Quit");
    lblY.setText("Maze height:");
    lblX.setText("Maze width:");
    lblNumMonsters.setText("Number of monsters:");
    btnQuit.addActionListener(new java.awt.event.ActionListener() {
      public void actionPerformed(ActionEvent e) {
        btnQuit_actionPerformed(e);
      }
    });
    this.setLayout(gridBagLayout1);
    this.add(lblWin, setConstraints(0, 0, 2, 1));
    this.add(textFieldX, setConstraints(0, 2, 1, 1));
    this.add(textFieldY, setConstraints(1, 2, 1, 1));
    this.add(scrollbarX, setConstraints(0, 3, 1, 1));
    this.add(scrollbarY, setConstraints(1, 3, 1, 1));
    this.add(btnNew, setConstraints(0, 6, 1, 1));
    this.add(btnQuit, setConstraints(1, 6, 1, 1));
    this.add(lblY, setConstraints(1, 1, 1, 1));
    this.add(lblX, setConstraints(0, 1, 1, 1));
    this.add(lblNumMonsters, setConstraints(0, 4, 1, 2));
    this.add(textMonsters, setConstraints(1, 4, 1, 1));
    this.add(scrollbarMonsters, setConstraints(1, 5, 1, 1));
  }

  void textFieldMonsters_textValueChanged(TextEvent e) {
    try {
      int i = Integer.parseInt(textMonsters.getText());
      this.scrollbarMonsters.setValue(i);
    }
    catch (NumberFormatException err) {};
  }
  void textFieldX_textValueChanged(TextEvent e) {
    try {
      int i = Integer.parseInt(textFieldX.getText());
      this.scrollbarX.setValue(i);
    }
    catch (NumberFormatException err) {};
  }

  void textFieldY_textValueChanged(TextEvent e) {
    try {
      int i = Integer.parseInt(textFieldY.getText());
      this.scrollbarY.setValue(i);
    }
    catch (NumberFormatException err) {};

  }

  void scrollbarX_adjustmentValueChanged(AdjustmentEvent e) {
    this.textFieldX.setText(String.valueOf(scrollbarX.getValue()));
  }

  void scrollbarY_adjustmentValueChanged(AdjustmentEvent e) {
    this.textFieldY.setText(String.valueOf(scrollbarY.getValue()));
  }

  void scrollbarMonsters_adjustmentValueChanged(AdjustmentEvent e) {
    this.textMonsters.setText(String.valueOf(scrollbarMonsters.getValue()));
  }

  void btnNew_actionPerformed(ActionEvent e) {
    result = 2;
    hide();
  }

  void btnQuit_actionPerformed(ActionEvent e) {
    result = 1;
    hide();
  }


/*  public boolean action(Event evt,Object arg) {
    if (evt.target instanceof Button) {
      String label = (String)arg;
      if (label=="New Game") result=2;
      if (label=="Quit")   result=1;
      hide();
      return true;
    }
    return false;
  }*/
}


