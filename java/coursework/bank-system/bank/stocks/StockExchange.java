package bank.stocks;

import java.util.Vector;
import bank.investments.*;
/**
 * StockExchange class represents a data structure for stock exchange
 * @author Yaniv Fais
 * @version 1.0
 */
public class StockExchange
{

	/**
	 * construct a stock exchange (in this version not implements since out of scope
	 * then randomly create stocks)
	 */
	public StockExchange()
	{
		stocks = new Vector(1000);
                for (int i=0; i<=1000; i++)
		{
			Stock s = new Stock(i,(float)Math.random()*10,"stock Name" + i);
                        stocks.addElement(new Stock4Sale(s,(long)Math.random()*100000));
		}
	}

        public void recreateStocks()
        {
          for (int i=0; i<=1000; i++)
             ((Stock4Sale)stocks.get(i)).getStock().setPrice((float)Math.random()*10);
        }

	/**
	 * buy stock from stock exchange
	 * @param ID - number of stock
	 * @param quantity - amount of units to buy
	 * @return StockHold object bought for customer
	 */
	public StockHold buy(long ID,long quantity)
	{
	  return ( (Stock4Sale) stocks.elementAt((int)ID)).sell(quantity);
        }

	/**
	 * sell stock to stock exchange
	 * @param stockH - stock for sale
	 * @return amount of money stock worth
	 */
	public float sell(StockHold stockH)
	{
	  return ( (Stock4Sale) stocks.elementAt(
                             (int)stockH.getNumber().longValue())).buy(stockH);
        }

	/**
	 * check out price of stock
	 * @param ID - number of stock
	 * @return price of stock
	 */
	public float getPrice(long ID)
	{
		return ( (Stock4Sale) stocks.elementAt((int)ID)).getPrice();
	}

	/**
	 * stocks data structure
	 */
	private Vector stocks;
}
