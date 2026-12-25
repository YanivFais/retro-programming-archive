package bank.investments;

import java.util.Calendar;
import java.util.Date;
/**
 * Title:        Bank Of The Programmers
 * Description:  Bank Example of OOP in Java
 * Copyright:    Copyright (c) 2002
 * Company:      Java Banking
 * @author Yaniv Fais
 * @version 1.0
 */

/**
 * this class implements DProgram and represents a deposit program for
 * one month
 */
public class PakamHodshi extends DProgram
{

    /**
     * construct a new pakam (deposit program) with amount and ID number
     * @param amount - amount of money to put in progam
     * @param number - deposit program identification number
     */
    public PakamHodshi(float amount,long number)
    {
        super(1.2f,amount,getDatePlusMonth(),300f,number);
    }

    private static Date getDatePlusMonth()
    {
       Calendar c = Calendar.getInstance();
       c.add(Calendar.MONTH,1);
       return c.getTime();
    }
}