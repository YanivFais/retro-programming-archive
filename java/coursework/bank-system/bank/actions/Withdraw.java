package bank.actions;

import bank.*;
import java.util.Date;
import java.text.DateFormat;

/**
 * Withdraw is a class representing an action in an account of money withdraw
 * @author Yaniv Fais
 * @version 1.0
 */
public class Withdraw extends ActionLine
{

	/**
	 * construct withdraw action with details
	 * @param amount - amount of money withdrawn
	 */
	public Withdraw(float amount,String title)
	{
	   super(amount,title);
           fee = 2f;
	}


	/**
	 * @return String representing main withdraw action details
	 */
	public String toString()
	{
                return DateFormat.getDateInstance().format(date) +
                       " Withdraw of " + amount + "$," + title;
	}

	/**
	 * type of action
	 */
	public final static int WITHDRAW = 1;
}
