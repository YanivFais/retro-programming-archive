

/**
 * Title:        Bank Of The Programmers
 * Description:  Bank Example of OOP in Java
 * Copyright:    Copyright (c) 2002
 * Company:      Java Banking
 * @author Yaniv Fais
 * @version 1.0
 */
import bank.*;
import bank.accounts.*;
import bank.investments.*;
import bank.stocks.*;

/**
 * Tester of bank package
 */
public class BankTester
{

    public BankTester()
    {
    }

	/**
	 * start test lines
	 */
    private static void test()
    {
        // creates and init stock exchange (inited randomly..)
      StockExchange lowStocks = new StockExchange();
        // creates the main bank
      Bank javaBank = new Bank();
      PrivateAccount private1=null;
      PrivateAccount private3=null;
      BusinessAccount business2=null;
      SavingsAccount savings2=null;
      SavingsAccount savings3=null;
      Customer customer1=null;
      Customer customer2=null;
      Customer customer3=null;

      System.out.println("Bank Test Example, check errors and success actions:");

            try {
              customer1 = new Customer("Yaniv","Fais","03-000000",
                                      "Tel Aviv,Example Street 1",11111111);
              customer2 = new Customer("John","Doe","09-123456",
                                      "Tel Aviv,Rechov giburim 45",12345678);
              customer3 = new Customer("Jane","Doe","04-643546",
                                      "Rishon Lezion,Rechov rishonim 15",87654321);

              javaBank.addCustomer(customer1);
              javaBank.addCustomer(customer2);
              javaBank.addCustomer(customer3);
               // fail here due to same ID
              javaBank.addCustomer(new Customer("George","Bush","053-45345345",
                                      "White House",87654321));
            } catch (BankException e) {
                 e.printMessage();
            }
            try {
              private1 = new PrivateAccount(javaBank.getCustomer(11111111),11);
              business2 = new BusinessAccount(javaBank.getCustomer(12345678),22);
              // fail here same ID
              SavingsAccount savingss2 = new SavingsAccount(javaBank.getCustomer(12345678),22);
            } catch (BankException e) {
                e.printMessage();
            }
            try {
              savings2 = new SavingsAccount(javaBank.getCustomer(12345678),23);
              private3 = new PrivateAccount(javaBank.getCustomer(87654321),31);
              savings3 = new SavingsAccount(javaBank.getCustomer(87654321),33);
              System.out.println(private1.deposit(500,"Self Deposit"));
              private1.print(false);
              // fail here,actualy withdraw..??..
              System.out.println(private1.deposit(-100,1234,"check from work but wrong amount"));
            } catch (BankException e) {
                e.printMessage();
            }
            try {
               // fail here, can't withdraw so much at one time
               System.out.println(private1.withdraw(10000,"ATM 12343"));
            } catch (BankException e) {
                e.printMessage();
            }
            try {
              System.out.println(private1.withdraw(1500,"self withdraw"));
              private1.print(true);
              // start test stock investments
              System.out.println(savings2.invest(lowStocks.buy(123,100)));
              // fail here - can't buy out of withdraw limit !
              savings2.invest(lowStocks.buy(5,1000000));
            } catch (BankException e) {
                e.printMessage();
            }
            try {
              // no such investment..
              System.out.println(savings2.unInvest(savings2.getInvestment(5)));
            } catch (BankException e) {
                e.printMessage();
            }
            try {
                lowStocks.recreateStocks(); // simulate stock exchange price changes
              System.out.println(savings2.unInvest(savings2.getInvestment(123)));
              savings2.print(true);
              System.out.println(savings3.invest(lowStocks.buy(555,23)));
              PakamHodshi ph = new PakamHodshi(100,1);
              System.out.println(savings3.invest(ph));
              customer3.print(true);
              System.out.println(savings3.deposit(100,50634234,"Work"));
              PakamHodshi ph1 = new PakamHodshi(30000,2);
              // fail here (no such amount in account)
              System.out.println(savings3.invest(ph1));
            } catch (BankException e) {
                e.printMessage();
            }
            try {
              System.out.println(savings2.transfer(140,"black money movement",private3));
              javaBank.update();
              customer1.print(true);
              customer2.print(true);
              customer3.print(true);
              // fail here,over dravt limit..
              System.out.println(private1.withdraw(1000,"self withdraw"));
            } catch (BankException e) {
                e.printMessage();
            }

            System.out.println("the bank made:"+javaBank.getBankMoney()+"$ !!!");
	}
	/**
	 * The main entry point for the application.
	 *
	 */
    public static void main(String[] args)
    {
        BankTester tester = new BankTester();

        tester.test();

    }
}