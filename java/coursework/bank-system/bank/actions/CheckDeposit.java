package bank.actions;

import bank.*;
import java.util.Date;
import java.text.DateFormat;

/**
 * CheckDeposit class represents a deposit of check in the bank
 * @author Yaniv Fais
 * @version 1.0
 */
public class CheckDeposit extends ActionLine
{

	/**
	 * constructs an action line for check deposit
	 * @param amount - the amount of money deposited
	 * @param personStr - the title of the deposit
	 */
         public CheckDeposit(float amount,long checkNum,String fromM)
	{
	   super(amount,fromM);
	   checkNumber = checkNum;
	   fee = 1.5f;
	}

	/**
	 * @return this object parameters as String
	 */
	public String toString()
	{
		return DateFormat.getDateInstance().format(date) +
                " Check Deposit of " + amount +  "$ from " + title +
                ",check number: " + checkNumber;
	}

        /**
	 * @return deposited check number
	 */
    public long getCheckNumber()
    {
        return checkNumber;
    }
        /**
	 * deposited check number
	 */
    private long checkNumber;
	/**
	 * type of action const definer
	 */
	public final static int CHECK_DEPOSIT = 3;
}
