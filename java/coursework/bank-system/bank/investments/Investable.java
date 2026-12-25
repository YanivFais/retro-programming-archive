package bank.investments;

import java.util.Date;
/**
 * Investable interface represents something which can be invested and stored
 * in a savings account, known implementd classes Stock,DProgram,future implementations:
 * IgratChov,Matach Opzia and so on....
 * @author Yaniv Fais
 * @version 1.0
 */
public interface Investable
{

	/**
	 * @return the value of the investment
	 */
	float getValue();

	/**
	 * @return expiration date of investment
	 */
	Date getExpiration();

	/**
	 * update the object
	 */
	void update();

	/**
	 * @return the current value of the investment
	 */
	public float withdraw();

	/**
	 * @return identification number of program
	 */
	public Long getNumber();
}
