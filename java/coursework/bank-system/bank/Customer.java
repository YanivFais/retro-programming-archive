package bank;

import java.util.Hashtable;
import java.util.Enumeration;

/**
 * Customer class representing a customer of the bank
 * @author Yaniv Fais
 * @version 1.0
 */
public class Customer
{

  /**
   * constructs object for Customer with person details
   * @param fName - first Name
   * @param lName - last Name
   * @param tel - telephone number
   * @param addrs - address
   * @param ID - ID number
   */
  public Customer(String fName,String lName,String tel,String addrs,
				  long ID)
  {
	  firstName = fName;
	  lastName = lName;
	  telNumber = tel;
	  address = addrs;
	  this.ID = new Long(ID);
	  accounts = new Hashtable(5);
  }

  /**
   * sets first name
   * @param str - first name string of customer
   */
  public void setFirstName(String str)
  {
	  firstName = str;
  }
  /**
   * sets last name
   * @param str - last name string of customer
   */
  public void setLastName(String str)
  {
	  lastName = str;
  }
  /**
   * sets telephone number
   * @param str - telephone number of customer (as String)
   */
  public void setTelNo(String str)
  {
	  telNumber = str;
  }
  /**
   * sets address
   * @param str - address of customer
   */
  public void setAddress(String str)
  {
	  address = str;
  }

  /**
   * @return first name of customer
   */
  public String getFirstName()
  {
	  return firstName;
  }
  /**
   * @return last  name of customer
   */
  public String getLastName()
  {
	  return lastName;
  }
  /**
   * @return address of customer
   */
  public String getAddress()
  {
	  return address;
  }
  /**
   * @return telephone number of customer
   */
  public String getTelNo()
  {
	  return telNumber;
  }
  /**
   * @return ID number of customer
   */
  public Long getID()
  {
	  return ID;
  }

  /**
   * adds an account to this customer
   * @param account - the account to be added
   * @exception BankException - if account ID exists
   */
  public void addAccount(Account account) throws BankException
  {
          if (!accounts.containsKey(account.getID()))
		  accounts.put(account.getID(),account);
          else throw new BankException(this," already has account " +
                                   account.getID());
  }
  /**
   * removes an account from this customer
   * @param accountID - the accout number to be removes
   * @return true if removed or false if didn't (account doesn't exist)
   */
  public boolean removeAccount(Long accountID)
  {
	  return (accounts.remove(accountID)==null);
  }

  /**
   * retrieves account from customer details
   * @param ID - account ID
   * @return Account with requested ID
   */
  public Account getAccount(Long ID)
  {
	  return (Account)accounts.get(ID);
  }

  /**
   * update - take interest from customer !
   * (should be invoked monthly by a thread)
   * @return the amount of money the bank made..
   */
   public float  update()
   {
     float sum=0;
     for (Enumeration e = accounts.elements(); e.hasMoreElements(); )
     {
       Account account = (Account) e.nextElement();
       sum += account.update();
     }
     return sum;
   }
  /**
   * prints all customer details and accounts
   * @param all - flag for printing all accounts lines
   */
  public void print(boolean all)
  {
	  System.out.println(toString());
	  System.out.println("***************************");
	  for (Enumeration e = accounts.elements(); e.hasMoreElements() ; )
	  {
		  Account account = (Account)e.nextElement();
		  if (all)
		  {
		    account.print(false);
                    System.out.println("**************************");
		  }
		  else
                  {
			System.out.println(account.toString(false));
		  }
	  }
	  System.out.println("--------------------------------");
  }

  /**
   * @return String of customers main details
   */
  public String toString()
  {
	  return firstName + " " + lastName + " " + ID;
  }

  /**
   * first name of customer
   */
  private String firstName;
  /**
   *last name of customer
   */
  private String lastName;
  /**
   * telephone number of customer
   */
  private String telNumber;
  /**
   * address of customer
   */
  private String address;
  /**
   * ID number of customer
   */
  private Long ID;
  /**
   * accounts of customer
   */
  private Hashtable accounts;
}
