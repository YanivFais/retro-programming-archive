package bank.accounts;

import bank.*;
/**
 * PrivateAccount class represents a checking accout of a private person
 * @author Yaniv Fais
 * @version 1.0
 */
public class PrivateAccount extends Account
{

   /**
    * constructs account with details
    * @param customer - owner of account
    * @param ID - number of account
    * @exception BankException if account can't be added to customer due to existing ID
    */
   public PrivateAccount(Customer customer,long ID) throws BankException
   {
       super(customer,ID,-1000,2000,0.08f);
   }

	/**
	 * cast account details to String
	 */
   public String toString()
   {
      return "Private " + super.toString(true,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
	 */
   public String toString(boolean owner)
   {
      return "Private " + super.toString(owner,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
         * @param moneye - flag for printing balance
	 */
   public String toString(boolean owner,boolean money)
   {
      return "Private " + super.toString(owner,money);
   }
}
