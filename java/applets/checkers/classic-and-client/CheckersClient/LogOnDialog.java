
import java.awt.*;

public class LogOnDialog extends Dialog {
  Label lblQ = new Label("                                              ");
  Button btnLog = new Button("Log ON");
  Button btnCancel = new Button("Cancel");
  GridBagLayout grd = new GridBagLayout();
  GridBagConstraints gbc = new GridBagConstraints();
  TextField tName= new TextField("",20);
  TextField tPass= new TextField("",20);
  Label lblName = new Label("User Name:");
  Label lblPass = new Label("Password:");
  private int rvl=0;
  String Name,Pass;

  LogOnDialog(Frame parent,String title,String Q,boolean modal) {
    super(parent,title,modal);
    this.setLayout(grd);
    buildC(gbc,0,0,2,1,100,100);
    grd.setConstraints(lblQ,gbc);
    lblQ.setText(Q);
    add(lblQ);
    buildC(gbc,0,1,1,1,100,100);
    grd.setConstraints(lblName,gbc);
    add(lblName);
    buildC(gbc,1,1,1,1,100,100);
    grd.setConstraints(tName,gbc);
    add(tName);
    buildC(gbc,0,2,1,1,100,100);
    grd.setConstraints(lblPass,gbc);
    add(lblPass);
    buildC(gbc,1,2,1,1,100,100);
    grd.setConstraints(tPass,gbc);
    add(tPass);
    buildC(gbc,0,3,1,1,100,100);
    grd.setConstraints(btnLog,gbc);
    add(btnLog);
    buildC(gbc,1,3,1,1,100,100);
    grd.setConstraints(btnCancel,gbc);
    add(btnCancel);
    tPass.setEchoChar('*');
  }

  private void buildC(GridBagConstraints gbc,int gx,int gy,int gw,int gh,int wx,int wy) {
    gbc.gridx = gx;
    gbc.gridy = gy;
    gbc.gridwidth = gw;
    gbc.gridheight = gh;
    gbc.weightx = wx;
    gbc.weighty = wy;
  }
  public Insets insets() {
    return new Insets(30,10,10,10);
  }
  public boolean action(Event evt,Object arg) {
    if (evt.target instanceof Button) {
      String label = (String)arg;
      if (label=="Log ON") rvl=0;
      if (label=="Cancel")   rvl=-1;
      Name = tName.getText();
      Pass = tPass.getText();
      hide();
      return true;
    }
    return false;
  }

  public int go() {
    show();
    return rvl;
  }

  public String getName() { return Name; };
  public String getPass() { return Pass; };

}


