package bank;

import bank.actions.*;
import java.util.Vector;
import java.util.Date;
import java.util.Enumeration;

/**
 * Account class - abstract class for an account in the bank
 */
public abstract class Account
{

   /**
    * constructs a new bank account with parameters
    * adds this account to customer accounts
    * @param customer - owner of this account
    * @param ID - the account ID number
    * @param allowedMinusM  - account allowed minus state
    * @param allowedWithdrawM - account allowed withdraw limit
    * @param interest - interest the bank makes on over draft (0-1)
    * @exception BankException if account can't be added to customer due to existing ID
    */
   public Account(Customer customer,long ID,float allowedMinusM,
                  float allowedWithdrawM,float interest) throws BankException
   {
           ownersID = customer.getID().longValue();
	   number = new Long(ID);
	   allowedMinus = allowedMinusM;
	   allowedWithdraw = allowedWithdrawM;
           overDraftInterest = interest;
           customer.addAccount(this);
   }

   /**
    * withdraw amount of mopney from this account,
    * add action to lines of account
    * if amount is greater than allowed will do nothing
    * if account is in greater over draft than allowed action is aborted
    * @param amount - the amount of money to be withdrawn
    * @param title - title of action
    * @return an ActionLine with the performed withdraw
    * @see ActionLine
    * @exception BankException if illegal withdraw(over draft or out of limit for withdraw)
    */
    public ActionLine withdraw(float amount,String title) throws BankException
   {
	 if (amount > allowedWithdraw)
		 throw new BankException(this," unable to withdraw "+
                                     amount+"$:out of withdraw limit!");
         ActionLine line = new Withdraw(amount,title);
	 if ( allowedMinus < (balance-fees-line.getFee()) )
	 {
           lines.addElement(line);
 	       this.balance-= amount;
           fees += line.getFee();
           return line;
	 }
	 throw new BankException(this," unable to withdraw "+
                                    amount+"$:over draft!");
   }

   /**
    * deposit amount of money in check to this account with specific title
    * @param amount - positive amount of money to be deposited to account
    * @param checkNum - check number that was deposited (if < 0 than cash)
    * @param from - title of depositer
    * @return an ActionLine with the performed deposit
    * @see ActionLine
    * @exception BankException if negative amount
    */
   public ActionLine deposit(float amount,int checkNum,String from)
                             throws BankException
   {
	if (amount<0)
   	   throw new BankException(this," unable to deposit "+
                                    amount+"$:must be positive amount!");
        ActionLine line;
	if (checkNum<0)
   	   line = new CashDeposit(amount,from);
	else
	   line = new CheckDeposit(amount,checkNum,from);
	lines.addElement(line);
	balance += amount;
        fees += line.getFee();
	return line;
   }

   /**
    * deposit amount of money to this account with specific title
    * @param amount - positive amount of money to be deposited to account
    * @param from - title of depositer
    * @return an ActionLine with the performed deposit,null if fail
    * @see ActionLine
    * @exception BankException if negative amount
    */
    public ActionLine deposit(float amount,String from) throws BankException
    {
		return deposit(amount,-1,from);
    }

   /**
    * transfer amount of money from this account to another with specific title
    * @param amount - positive amount of money to be transfered to account
    * @param from - title of transfer
    * @param accountTo - account to transfer to
    * @return an ActionLine with the performed deposit,null if fail
    * @see ActionLine
    * @exception BankException if negative amount, or other error (in accountTo)
    */
    public ActionLine transfer(float amount,String from,Account accountTo)
                              throws BankException
    {
       withdraw(amount,"transfer to "+from);
       accountTo.deposit(amount,"transfer from " + from);
       ActionLine transfer = new TransferAction(amount,this,accountTo);
       fees += transfer.getFee();
       return transfer;
    }

    /**
     * update - a function to be called every interval (month) to calculate
     * interest for over draft, reduces account by this
     * @return the money the bank made
     */
    public float update()
    {
        float earn = 0;
        if (balance<0)
          earn =(overDraftInterest*(-balance));
        fees += earn;
        return earn;
    }
	/**
	 * @return the account ID number
	 */
         public Long getID()
	 {
		 return number;
	 }

  /**
   * @return the account balance of money
   */
   public float getBalance()
   {
		 return balance-fees ;
   }

	/**
	 * cast account details to String
	 */
   public String toString()
   {
      return toString(true,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
	 */
   public String toString(boolean owner)
   {
      return toString(owner,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
         * @param moneye - flag for printing balance
	 */
   public String toString(boolean owner,boolean money)
   {
	   return "Account #" + number +
                 (owner ? " of customer #" + ownersID : "") +
                 (money ? " :Balance " + (balance-fees) +"$": "");
   }

	/**
	 * prints account details and all action lines
	 * @param owner - flag for printing owners ID number
	 */
   public void print(boolean owner)
   {
	   System.out.println(toString(owner));
	   for (Enumeration e = lines.elements(); e.hasMoreElements() ; )
	   {
		   ActionLine line = (ActionLine) e.nextElement();
		   System.out.println(line);
	   }
           System.out.println("Bank Action Fees:"+fees+"$");
   }

   /**
    *  allowed minus state
    */
     protected final float allowedMinus;
    /**
     *  interest on the over draft
     */
     protected final float overDraftInterest;
    /**
     *  allowed withdraw limit
     */
     protected final float allowedWithdraw;
	 /**
	  *  bank fees
	  */
	 protected float fees=0;
	 /**
	  *  account balance
	  */
	 protected float balance=0;
	 /**
	  * ID number
	  */
	 protected Long number;
	 /**
	  * owners ID data
	  */
	 protected long ownersID;
	 /**
	  * action lines data
	  */
	 protected Vector lines = new Vector();

}
