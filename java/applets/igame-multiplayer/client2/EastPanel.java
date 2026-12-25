
package IGame.client2;

import java.awt.*;

public class EastPanel extends Panel {
  Component sibling;
  public EastPanel() {

  }
  public EastPanel(Component c) {
    sibling = c;
  }
  public void setSibling(Component sibling) {
    this.sibling = sibling;
  }
  public Dimension getPreferredSize()   {
    int siblingHeight = 280;
    if (sibling != null)
      siblingHeight = sibling.getPreferredSize().height;
    //System.out.println("east Panel prefered size = 280," +( siblingHeight + 60));
    return new Dimension(280, siblingHeight + 60);
  }
}
