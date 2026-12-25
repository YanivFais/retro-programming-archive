package bank;

/**
 * Title:        Bank Of The Programmers
 * Description:  Bank Example of OOP in Java
 * Copyright:    Copyright (c) 2002
 * Company:      Java Banking
 * @author Yaniv Fais
 * @version 1.0
 */

/**
 * An Exception of the Bank
 * holds exception details
 */
public class BankException extends Throwable
{

    /**
     * constructor of exception with title only
     * @param title - message of exception
     */
    public BankException(String title)
    {
        message = title;
    }

    /**
     * constructor of exception with title and customer details
     * @param title - message of exception
     * @param c - customer which threw exception
     */
    public BankException(Customer c,String title)
    {
        customer = c;
        message = title;
    }

    /**
     * constructor of exception with title and account details
     * @param title - message of exception
     * @param a - account which threw exception
     */
    public BankException(Account a,String title)
    {
        account = a;
        message = title;
    }

    /**
     * to String caster
     * @return String with main exception details
     */
    public String toString()
    {
        return ((customer!=null) ? customer.toString() +", " : "") +
               ((account!=null) ? account.toString(true,false)+", " : "") +
               message;
    }

    /**
     * prints error message for exception
     */
    public void printMessage()
    {
        System.err.println("Bank Error:"+toString());
    }

    /**
     * get the error Message
     * @return error message
     */
     public String getMessage()
     {
        return message;
     }

    /**
     * get the throwing account
     * @return throwing account
     */
     public Account getAccount()
     {
        return account;
     }
    /**
     * get the throwing customer
     * @return throwing customer
     */
     public Customer getCustomer()
     {
        return customer;
     }


    private Account account=null;
    private Customer customer=null;
    private String message;
}