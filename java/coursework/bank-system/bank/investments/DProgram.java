package bank.investments;

import java.util.Date;
import java.text.DateFormat;
import java.util.Calendar;

/**
 * DProgram class represents a deposit program in the bank
 * which is a kind of investment
 * @author Yaniv Fais
 * @version 1.0
 */
public abstract class DProgram implements Investable
{
	/**
	 * constructs object with details
	 * @param interestM - interest of program
	 * @param money - the amount of money in the program
	 * @param sellTime - time the money is to be open
	 * @param fineM - the fine in the program if customer exits before end
	 * @param numberM - the identification number of the program
	 */
	public DProgram(float interestM,float money,Date sellTime,
                        float fineM,long numberM)
	{
		interest = interestM;
		purchaseDate = new Date();
		purchaseMoney = money;
		expirationDate = sellTime;
		fine = fineM;
                number = new Long(numberM);
	}

	/**
	 * withdraw money from this program
	 * @return money withdrawn
	 */
	public float withdraw()
	{
	  update();
	  Calendar now = Calendar.getInstance();
	  Calendar expire = Calendar.getInstance();
	  expire.setTime(expirationDate);
	  if ((now.get(Calendar.DAY_OF_YEAR)==expire.get(Calendar.DAY_OF_YEAR)) &&
		  (now.get(Calendar.YEAR)==expire.get(Calendar.YEAR)))
	  {
	    purchaseMoney -= fine;
	  }
  	  interest = 0;
	  return purchaseMoney;
	}

	/**
	 * @return balance in program
	 */
	public float getValue()
	{
		update();
		return purchaseMoney;
	}

	/**
	 * @return expiration date of program
	 */
	public Date getExpiration()
	{
		update();
  	    return expirationDate;
	}

	/**
	 * @return identification number of program
	 */
	public Long getNumber()
	{
  	    return number;
	}

	/**
	 * @return purchase date of program
	 */
	public Date getPurchase()
	{
		update();
		return purchaseDate;
	}

	/**
	 * @return interest rate in program
	 */
	public float getInterest()
	{
		 return interest;
	}

	/**
	 * @return a String with main object details
	 */
	public String toString()
	{
		return "Deposit Program of " + purchaseMoney + "$ until " +
                DateFormat.getDateInstance().format(expirationDate) +
                " in interset " + interest + "%";
	}

	/**
	 * update the program balance
	 */
	public void update()
	{
		Date now = new Date();
		while (expirationDate.before(now))
		{
			long renewTime = expirationDate.getTime()-purchaseDate.getTime();
			purchaseMoney += purchaseMoney*interest;
			purchaseDate = expirationDate;
			expirationDate.setTime(expirationDate.getTime()+renewTime);
		}
	}


	/**
	 * interest of program
	 */
	private float interest;
	/**
	 * amount of money in the program
	 */
	private float purchaseMoney;
	/**
	 * fine for pre-withdraw
	 */
	private float fine;
	/**
	 * time of purchase
	 */
	private Date purchaseDate;
	/**
	 * time of expiration
	 */
	private Date expirationDate;
	/**
	 * identification number
	 */
	private Long number;
}
