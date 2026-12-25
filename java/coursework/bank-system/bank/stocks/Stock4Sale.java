package bank.stocks;

/**
 * Title:        Bank Of The Programmers
 * Description:  Bank Example of OOP in Java
 * Copyright:    Copyright (c) 2002
 * Company:      Java Banking
 * @author Yaniv Fais
 * @version 1.0
 */

import bank.investments.*;
 /**
 * Stock4Sale represents a stock in the stock exchange
 */
public class Stock4Sale
{

    /**
     * construct a newly stock for sale with stock and units of it
     * @param stock - stock which is for sale
     * @param units - units of stock for sale
     */
    public Stock4Sale(Stock stock,long units)
    {
        this.stock = new StockHold(stock,units);
    }

        /**
	 * buy stock and add to stock exchange stocks
	 * @param stock - a stock object with the same ID
	 * @return the amount of money the stock worth
	 */
	public float buy(StockHold stockH)
	{
          if (stockH.getNumber()==stock.getNumber())
             stock = new StockHold(stock.getStock(),
                                   stock.getQuantity() + stockH.getQuantity());
	  return stockH.getPrice()*stockH.getQuantity();
	}

	/**
	 * sell a stock from stock exchange stocks
	 * @param amount - number of units to sell
	 * @return Stock object for customer
	 */
	public StockHold sell(long amount)
	{
          stock = new StockHold(stock.getStock(),
                        stock.getQuantity() - amount);
	  return new StockHold(stock.getStock(),amount);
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
           return stock.getStock();
	}

	/**
	 * @return amount of stock
	 */
	public long getQuantity()
	{
		return stock.getQuantity();
	}
	/**
	 * @return number of stock hold
	 */
	public Long getNumber()
	{
		return stock.getNumber();
	}

	/**
	 * @return String of main Stock4Sale object parametes
	 */
	public String toString()
	{
		return stock.toString();
	}

        /**
         * holds stock
         */
        private StockHold stock;
}