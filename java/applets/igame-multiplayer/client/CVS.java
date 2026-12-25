
package IGame.client;

/**Contains all the strings used in the ChessViewer package that need localization...
*/
public class CVS
{


  /**Helper method for sticking variables into the string.
  * Searches the string for a % and then substitutes the variable
  */
  public static String Insert(String template, String snippet) {
    int index = template.indexOf('%') ;
    return template.substring(0, index) + snippet + template.substring(index+1);
  }
  
  /**Helper method for sticking variables into the string.
  * Searches the string for a % and then substitutes the variable
  */
  public static String Insert(String template, String snippet1, String snippet2) {
    return Insert(Insert(template, snippet1), snippet2);
  }
}
