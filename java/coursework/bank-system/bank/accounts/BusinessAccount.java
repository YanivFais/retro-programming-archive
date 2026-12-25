package bank.accounts;

import bank.*;

/**
 * BussinessAccount class
 * represents an account in the bank belonging to bussiness purpose
 * @author Yaniv Fais
 * @version 1.0
 */
public class BusinessAccount extends Account
{
   /**
    * constructs account with specific limitations
    * @param customer - owner of account
    * @param ID - account number
    * @exception BankException if account can't be added to customer due to existing ID
    */
   public BusinessAccount(Customer customer,long ID) throws BankException
   {
       super(customer,ID,-50000,80000,0.05f);
   }
	/**
	 * cast account details to String
	 */
   public String toString()
   {
      return "Business " + super.toString(true,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
	 */
   public String toString(boolean owner)
   {
      return "Business " + super.toString(owner,true);
   }
	/**
	 * cast account details to String
         * @param owner - flag for printing owner ID
         * @param moneye - flag for printing balance
	 */
   public String toString(boolean owner,boolean money)
   {
      return "Business " + super.toString(owner,money);
   }

}
