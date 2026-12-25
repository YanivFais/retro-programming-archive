//import com.sun.java.swing.*;
import java.awt.*;
//import borland.jbcl.layout.*;

public class gameStatus extends Dialog {
//  JProgressBar jProgressBar = new JProgressBar();
  Label lblLoading = new Label();
  FlowLayout FlowLayout1 = new FlowLayout();
  int value=0,max=0;

//  public gameStatus() {
//  }

  public gameStatus(Frame f,String S,int Num) {
    super(f,S,false);
    try  {
      jbInit();
    }
    catch (Exception e) {
      e.printStackTrace();
    }
    this.resize(400,150);
//    this.jProgressBar.setMinimum(0);
//    this.jProgressBar.setMaximum(Num);
    max = Num;
  }

  private void jbInit() throws Exception {
    this.setLayout(FlowLayout1);
    lblLoading.setText("Loafing Files,Please wait...                                   ");
    this.add(lblLoading, null);
//    this.add(jProgressBar, null);
  }

  public void paint(Graphics g) {
    if (value>0) {
      g.setColor(Color.white);
      g.fillRect(15,50,350,20);
      g.setColor(Color.blue);
      int x = 15;
      for (int i=0;i<value;i++,x+=(350/max)) {
        g.fillRect(x,50,(350/max)-1,20);
      }
    }
  }
  void goOn() {
    value++;
    this.invalidate();
    this.validate();
    this.repaint();
  }
  void setDone() {
    hide();
  }
  void setOver() {
    value = 0 ;
    this.lblLoading.setText("Game Over,use browser to reload or go back...");
    this.invalidate();
    this.validate();
    this.repaint();
    show();
  }
  void destroy() {
	hide();
  }


}