
package IGame.client  ;
import java.awt.event.ActionEvent;
public interface PlayerListListener {
  public void listMessage(String msg);
  public void displayData(String[] data);

}
interface OkCancelDialog {
  public void ok(ActionEvent e) ;
  public void cancel(ActionEvent e);
}
