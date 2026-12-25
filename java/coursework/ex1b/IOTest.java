/**
 *  Title:        ex1b
 * Author:       yaniv fais
 * Description:  input/output test
 */
				   
import java.io.*;

public class IOTest
{
	String str;
	public IOTest() {
		str = new String();
		System.out.println("**** INPUT/OUTPUT test program ****");
	}
	public void Input()
	{
		int ch;
		System.out.println("please type in a test string:");
		try {
			
  		  do {
		  	ch = System.in.read();
			str = str + (char) ch;
		  } while ( (ch!=-1) && (ch != '\n'));
		} catch (IOException e) {
			System.out.println("Error: " + e.toString());
		}
	}
	public void Output() 
	{
		System.out.println("the string you have typed is:");
		System.out.print(str);
	}
	public static void main (String[] args)
	{
		IOTest io = new IOTest();
		io.Input();
		io.Output();
	}
}
