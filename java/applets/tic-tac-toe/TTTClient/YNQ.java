
import java.awt.*;

public class YNQ extends Dialog {
  Button Yes = new Button("Yes!");
  Button No = new Button("No");
    GridBagLayout grd = new GridBagLayout();
    GridBagConstraints gbc = new GridBagConstraints();
    CheckboxGroup wbns=new CheckboxGroup();
    CheckboxGroup plrs=new CheckboxGroup();
    Checkbox p1 = new Checkbox("X  - Player 1:",true);
    Checkbox p2 = new Checkbox("O  - Player 2:",true);
    Checkbox wb2 = new Checkbox("Begins ",true,wbns);
    Checkbox wb1 = new Checkbox("Begins",false,wbns);
    Checkbox p2net = new Checkbox("net player",false);
    TextField tp1= new TextField("Player 1",20);
    TextField tp2= new TextField("Player 2",20);

  private int rvl=0;
  byte NP,WB;
  boolean net;
  String S1,S2;

  YNQ(Frame parent,String title,String Q,boolean modal) {
    super(parent,title,modal);
    buildC(gbc,0,0,1,1,100,100);
    grd.setConstraints(p1,gbc);
    p1.disable();
    add(p1);
    buildC(gbc,1,0,1,1,100,100);
    gbc.anchor = GridBagConstraints.WEST;
    grd.setConstraints(tp1,gbc);
    add(tp1);
    buildC(gbc,2,0,1,1,100,100);
    gbc.anchor = GridBagConstraints.WEST;
    grd.setConstraints(wb1,gbc);
    add(wb1);

    buildC(gbc,0,1,1,1,100,100);
    gbc.anchor = GridBagConstraints.CENTER;
    grd.setConstraints(p2,gbc);
    add(p2);
    buildC(gbc,1,1,1,1,100,100);
    gbc.anchor = GridBagConstraints.WEST;
    grd.setConstraints(tp2,gbc);
    add(tp2);
    buildC(gbc,2,1,1,1,100,100);
    grd.setConstraints(wb2,gbc);
    add(wb2);
    buildC(gbc,3,1,1,1,100,100);
    grd.setConstraints(p2net,gbc);
    add(p2net);

    buildC(gbc,0,2,2,1,100,100);
    gbc.anchor = GridBagConstraints.CENTER;
    Label lbl = new Label(Q);
    grd.setConstraints(lbl,gbc);
    add(lbl);
    setLayout(grd);
    buildC(gbc,0,3,1,1,50,50);
    gbc.fill = GridBagConstraints.HORIZONTAL;
    grd.setConstraints(Yes,gbc);
    add(Yes);
    buildC(gbc,2,3,1,1,50,50);
    gbc.fill = GridBagConstraints.HORIZONTAL;
    grd.setConstraints(No,gbc);
    add(No);
    updateCbx();
  }

  public void paint(Graphics g) {
    wb1.move(wb2.getLocation().x,wb1.getLocation().y);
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
      S1 = tp1.getText();
      S2 = tp2.getText();
      if (wb1.getState()==true) WB=1;else WB=2;
      if (p2.getState()==true) NP=2;else NP=1;
      net = p2net.getState();
      String label = (String)arg;
      if (label=="Yes!") rvl=0;
      if (label=="No")   rvl=-1;
      hide();
      return true;
    }
    if (evt.target instanceof Checkbox) {
      updateCbx();
      return true;
    }
    return false;
  }
  private void updateCbx() {
    if ((p2.getState()==true)&&(NP!=2)) {
      NP = 2;
      tp2.setText("Player O");
      tp2.enable();
      p2net.enable();
    }
    if ((p2.getState()==false)&&(NP!=1)) {
      NP = 1;
      tp2.setText("CPU");
      tp2.disable();
      p2net.disable();
      p2net.setState(false);
    }
    if ((wb1.getState()==false)&&WB!=2) {
      WB = 2;
      wb1.setLabel("           ");
      wb2.setLabel("Begins");
    }
    if ((wb2.getState()==false)&&WB!=1) {
      WB = 1;
      wb2.setLabel("           ");
      wb1.setLabel("Begins");
    }
  }
  public int go(byte wb,byte np,String s1,String s2) {
    NP = np;
    WB = wb;
    S1 = s1;
    S2 = s2;
    if (WB==1) {
      wb2.setLabel("               ");
      wb1.setLabel("Begins");
      wb2.setState(false);
      wb1.setState(true);
    }
    else if (WB==2) {
      wb1.setLabel("               ");
      wb2.setLabel("Begins");
      wb1.setState(false);
      wb2.setState(true);
    }
    if (NP==1) {
      p2.setState(false);
      p2net.setState(false);
      tp2.setText("CPU");
      tp2.disable();
      p2net.disable();
      p2net.setState(false);
    }
    if (NP==2) {
      p2.setState(true);
      tp2.setText(s2);
      tp2.enable();
    }
    tp1.setText(s1);
    show();
    return rvl;
  }
  public byte getNP() {return NP;}
  public byte getWB() {return WB;}
  public boolean getNet() {return net;}
  public String gets1() {return S1;}
  public String gets2() {return S2;}
}


