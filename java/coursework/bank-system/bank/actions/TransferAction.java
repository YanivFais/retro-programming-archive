package bank.actions;

import bank.*;
import java.util.Date;
import java.text.DateFormat;

/**
 * TransferAction is a class representing a action in a account of transfer
 * between two account
 * @author Yaniv Fais
 * @version 1.0
 */
public class TransferAction extends ActionLine
{

	/**
	 * construct action with details
	 * @param amount - amount of money to transfer
	 * @param fromAccount - account to transfer money from
	 * @param toAccount - account to trnasfer money to
	 */
	public TransferAction(float amount,Account fromAccount,Account toAccount)
	{
		super(amount, " Transfer to " + toAccount.toString(true,false)
                      + " from " + fromAccount.toString(true,false));
		this.toAccountID = toAccount.getID();
		this.fromAccountID = fromAccount.getID();
                fee = 0.4f;
	}

	/**
	 * @return String representing main transfer action object details
	 */
	public String toString()
	{
		return DateFormat.getDateInstance().format(date) + title +" of "
                                 + amount + "$";
	}

	/**
	 * @return ID of account money was transfered from
	 */
	public long getFromAccountID()
        {
            return fromAccountID.longValue();
        }

        /*
	 * @return ID of account money was transfered ro
	 */
	public long getToAccountID()
        {
            return toAccountID.longValue();
        }
	/**
	 * ID of account money was transfered from
	 */
	private Long fromAccountID;
	/**
	 * ID of account money was transfered to
	 */
	private Long toAccountID;
	/**
	 * type of action const
	 */
    public final static int TRANSFER = 4;
}
