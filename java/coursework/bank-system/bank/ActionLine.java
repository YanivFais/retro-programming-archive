package bank;

import java.util.Date;

/**
 * ActionLine abstrat class
 * a line of a customer command in the account
 * @author Yaniv Fais
 * @version 1.0
 */
public abstract class ActionLine
{
    /**
     * constructs the ActionLine with type and amount of money
     * @param amountM - the amount of money in the action
     * @param title - title of action
     */
	public ActionLine(float amountM,String titleM)
	{
		amount = amountM;
                title = titleM;
		date = new Date();
		fee = 0f;
	}

	/**
	 * @return the fee of the action
	 */
	public float getFee()
        {
            return fee;
        }

	/**
	 * @return the amount of the action
	 */
	public float getAmount() { return amount; }

	/**
	 * the title of the action
	 */
	protected String title;
	/**
	 * the amount of money in the action
	 */
	protected float amount;

	/**
	 * the date of the action
	 */
	protected Date date;

	protected float fee;

}
