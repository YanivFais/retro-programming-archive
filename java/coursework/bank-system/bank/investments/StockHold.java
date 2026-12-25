package bank.investments;

import java.util.Date;
import bank.stocks.*;
/**
 * StockHold repersents a stock to be invested in a savings account
 * @author Yaniv Fais
 * @version 1.0
 */
public class StockHold implements Investable
{

	/**
	 * construct with stock details
	 * @param stock - stock to hold
	 * @param quantity - amount of units of stock
	 */
	public StockHold(Stock stock,long quantity)
	{
           this.stock = stock;
	   this.units = quantity;
	}

	/**
	 * @return the current value of the investment
	 */
	public float getValue()
	{
           return stock.getPrice()*units;
	}

	/**
	 * @return the current price of the stock
	 */
	public float getPrice()
	{
           return stock.getPrice();
	}

	/**
	 * @return the stock held
	 */
	public Stock getStock()
	{
           return stock;
	}


	/**
	 * withdraw money of the stock
         * this will destroy stock (it will contain no units)
	 * @return the current value of the investment
	 */
	public float withdraw()
	{
		float q = stock.getPrice()*units;
		units = 0; // end this investment
		return q;
	}

	/**
	 * @return expiration date of investment which is null
	 */
	public Date getExpiration()
	{
  	    return null;
	}

        /**
         * update investment - null
         */
        public void update()
        {
        }

	/**
	 * @return amount of stock
	 */
	public long getQuantity()
	{
		return units;
	}
	/**
	 * @return number of stock hold
	 */
	public Long getNumber()
	{
		return stock.getNumber();
	}

	/**
	 * @return String of main StockHold object parametes
	 */
	public String toString()
	{
		return units + " of " + stock.toString();
	}

	/**
	 * stock to hold
	 */
	private Stock stock;
	/**
	 * @param units of stock
	 */
         private long units;
}
