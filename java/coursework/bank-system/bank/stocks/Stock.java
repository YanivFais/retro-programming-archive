package bank.stocks;

import java.util.Date;

/**
 * Stock class represents a stock in a savings account
 * @author Yaniv Fais
 * @version 1.0
 *
 */
public class Stock
{

	/**
	 * constructor with details
	 * @param ID - number of stock
	 * @param price - price of unit of stock
	 * @param name - name of stock
	 */
	public Stock(long ID,float price,String name)
	{
		this.number = new Long(ID);
		this.price = price;
		this.name = name;
	}

	/**
	 * @return name of stock
	 */
	public String getName()
	{
		return name;
	}

	/**
	 * @return number of stock
	 */
	public Long getNumber()
	{
		return number;
	}

	/**
	 * @return price of unit of stock
	 */
	public float getPrice()
	{
		return price;
	}

	/**
	 * @param price - price of unit of stock
	 */
	public void setPrice(float price)
	{
		this.price = price;
	}

	/**
	 * @return String of main object details
	 */
	public String toString()
	{
		return name + " #" + number + " at " + price + "$";
	}

	/**
	 * id number of stock
	 */
	protected Long number;
	/**
	 * price  of stock
	 */
	protected float price;
	/**
	 * name of stock
	 */
	protected String name;
}
