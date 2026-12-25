package bank.actions;

import bank.*;
import java.util.Date;
import java.text.DateFormat;

/**
 * CashDeposit class represents a type of action line in an account
 * this action represents a deposit to an account of cash money
 * @author Yaniv Fais
 * @version 1.0
 */
public class CashDeposit extends ActionLine
{

	/**
	 * constructs an action line for cash deposit
	 * @param amount - the amount of money deposited
	 * @param personStr - the title of the deposit
	 */
	public CashDeposit(float amount,String personStr)
	{
	   super(amount,personStr);
	   fee = 1;
	}

	/**
	 * @return the object details as String
	 */
	public String toString()
	{
		return DateFormat.getDateInstance().format(date) +
                " Cash Deposit of "  + amount + "$ from " + title;
	}

	/**
	 * type of action const definer
	 */
	public final static int CASH_DEPOSIT = 2;
}
