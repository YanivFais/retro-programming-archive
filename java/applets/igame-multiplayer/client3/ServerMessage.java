

package IGame.client3  ;

/** The data stucture used by the classes that send/receive messages as sent between client and server
* @param int port the port number of the originator of the message (used by server only)
* @param String msgid The message type (cannot contain any spaces)
* @param String msg The message type specific data
*/
public class ServerMessage
{
  public int    port;    //who sent it
  public String msgid;   //message type
  public String msg;     //message type specific data
  public static String  BYE = "Bye";
  public static String  TOKEN = "Token";
  public static String  REFUSED = "Refused";
  public static String  STATUS = "Status";
  public static String  CHAT = "Chat";
  public static String  LIST = "List";
  public static String  WELCOME = "Welcome";
  public static String  PLAYER_LIST = "PlayerList";
  public static String  LIBRARY_LIST = "LibraryList";
  public static String  MOVE_LIST = "MoveList";
  public static String  RESUME = "Resume";
  public static String  LIBRARY_GAME = "LibraryGame";
  public static String  RESIGNED = "Resigned";
  public static String  MOVED = "Moved";
  public static String  TOKEN_MOVE = "TokenMove";
  public static String  ACCEPT_ABORT = "AcceptAbort";
  public static String  ACCEPT_DRAW = "AcceptDraw";
  public static String  GAME_ACCEPTED = "GameAccepted";
  public static String  INFORMATION = "Information";
  public static String  INFO = "Info";
  public static String  OFFER_DRAW = "OfferDraw";
  public static String  OFFER_ABORT = "OfferAbort";
  public static String  CHALLENGED = "Challenged"  ;
  public static String  DEAD = "Dead"  ;


  public ServerMessage(int port,String messageId,String message) {
    this.port  = port;
    this.msgid = messageId;
    this.msg   = message;
  }
}
