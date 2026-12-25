package bank.accounts;

import bank.*;
import bank.investments.*;
import bank.stocks.*;
import java.util.Hashtable;
import java.util.Enumeration;

/**
 * SavingsAccount represent a special type of account which allows customer
 * to invest in Investable objects
 * @author Yaniv Fais
 * @version 1.0 *
 */
public class SavingsAccount extends Account
{

	/**
	 * constructs account with details
	 * @param customer - owner of account
	 * @param ID - account number
         * @exception BankException if account can't be added to customer due to existing ID
	 */
	public SavingsAccount(Customer customer,long ID) throws BankException
	{
		super(customer,ID,-10000,10000,0.1f);
		savings = new Hashtable();
	}

	/**
	 * invest in an Investable object (stock,deposit program)
	 * @param investment - investment object
	 * @return ActionLine with the investment added
         * @exception BankException if unable to draw money
	 */
	public ActionLine invest(Investable investment) throws BankException
	{
            if (savings.containsKey(investment.getNumber()))
               throw new BankException(this,"investment with number " +
                                   investment.getNumber() + " exists!");
            ActionLine line = withdraw(investment.getValue(),
                                  " buy of "+investment.toString());
            savings.put(investment.getNumber(),investment);
            fees +=  3.5f;
     	    return line;
	}

	/**
	 * close investment of an Investable object (stock,deposit program)
	 * @param investment - investment object
	 * @return ActionLine with the un-investment added
         * @exception BankException if unable to deposit
	 */
	public ActionLine unInvest(Investable investment)
        throws BankException
	{
   	   if (savings.remove(investment.getNumber())==null)
               throw new BankException(this,"investment with number " +
                                   investment.getNumber() + " doesn't exist!");
	   return deposit(investment.getValue(),"sell of " + investment.toString());
	}

	/**
	 * get value of total saving account belongins
	 * @return the amount of money the account worth
	 */
	public float getValue()
	{
	   float total = balance;
	   for (Enumeration e = savings.elements();e.hasMoreElements();)
	   {
              float price = 0;
              total+=((Investable)e.nextElement()).getValue();
	   }
	   return total;
	}


    /**
     * get stock from this saving account investments
     * @param number - identification number of investmeny
     * @exception BankException if investment not found
     * @return invesment if found,null o.w
     */
    public Investable getInvestment(long number) throws BankException
    {
        Investable inv = (Investable) savings.get(new Long(number));
        if (inv == null)
          throw new BankException(this,"investment #"+number+" not found!");
        return inv;
    }


	/**
	 * prints account details and all action lines
	 * @param owner - flag for printing owners ID number
	 */
   public void print(boolean owner)
   {
      super.print(owner);
      if (savings.size()!=0)
        System.out.println("*****savings*******");
      for (Enumeration e = savings.elements(); e.hasMoreElements() ; )
      {
           System.out.println(e.nextElement());
      }
   }

	/**
	 * cast account details to String
	 */
   public String toString()
   {
      return "Savings " + super.toString(true,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
	 */
   public String toString(boolean owner)
   {
      return "Savings " + super.toString(owner,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
         * @param moneye - flag for printing balance
	 */
   public String toString(boolean owner,boolean money)
   {
      return "Savings " + super.toString(owner,money);
   }
	/**
	 * investments data structure
	 */
	private Hashtable savings;
}
