
package bank;

import bank.stocks.*;
import bank.investments.*;
import bank.accounts.*;
import bank.actions.*;

import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Date;
import java.util.Calendar;



/**
 * Bank class representing a bank actions and data
 * responsible for handling customers accounts and money
 * @author Yaniv Fais
 * @version 1.0
 */
public class  Bank
{
    /**
     * adds new customer in the bank system if doesn't exist yet
     * @param customer - new customer to be added
     * @exception BankException if customer already exist
     */
     public void addCustomer(Customer customer) throws BankException
     {
        if (!customers.containsKey(customer.getID()))
			customers.put(customer.getID(),customer);
	else throw new BankException("customer with ID " + customer.getID() +
                                 " already exist!");
     }

    /**
     * remove customer from bank systems
     * @param ID customer ID number
     * @exception BankException if customer doesn't exist
     */
     public void removeCustomer(long ID) throws BankException
     {
	 if (customers.remove(new Long(ID))==null)
	   throw new BankException("cant remove:customer with ID " +
                      ID + " doesn't exist!");
     }

         /**
          * update - take interest from customer !
          * (should be invoked monthly by a thread)
          */
          public void update()
          {
            bankMoney = 0;
            for (Enumeration e = customers.elements(); e.hasMoreElements(); )
            {
                Customer c = (Customer) e.nextElement();
                bankMoney+=c.update();
            }
          }

        /**
         * get account of customer
         * @param customerID - ID of owner
         * @param accountID - ID of account
         * @see Account
         * @exception BankException if not found cusotmer or account
         */
         public Account getCustomerAccount(long customerID,long accountID)
                         throws BankException
         {
	   Customer customer =  getCustomer(customerID);
           Long aID = new Long(accountID);
           Account account = customer.getAccount(aID);
           if (account==null)
		 throw new BankException("customer with ID " + customerID +
                 " doesn't have account with ID " + accountID+ "!");
           return account;
         }
        /**
         * get customer
         * @param customerID - id of owner
         * @see Customer
         * @exception BankException if not found cusotmer
         */
         public Customer getCustomer(long customerID)
                         throws BankException
         {
           Long cID = new Long(customerID);
	   Customer customer =  ((Customer)customers.get(cID));
           if (customer==null)
		 throw new BankException("customer with ID " + customerID +
			 " doesn't exist!");
           return customer;
         }

        /**
         * @return the amount of money the bank has ! (just for test)
         */
         public float getBankMoney()
         {
            return bankMoney;
         }
        /**
         * hold customers data
         */
	private Hashtable customers = new Hashtable();
        /**
         * holds the bank money (which keeps growing at every action!!!)
         */
	private float bankMoney;
}
