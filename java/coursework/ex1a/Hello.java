
//Title:        ex1a
//Version:
//Copyright:    Copyright (c) 2001
//Author:       yaniv fais
//Company:      yaniv fais
//Description:  ex1a
package ex1a;

class Hello {
  public Hello() {
    System.out.println("Constructing...!!");
  }
  public void print()  
  {
    System.out.println("printing from public method...");
  }
  protected void finalize() throws Throwable 
  {
	 System.out.println("Destructing....");
	 super.finalize();
  }
								  
  public static void main(String[] args) 
  {
    Exception e;
    System.out.println("Hello!!!,launching program...");
	Hello hello = new Hello();
	hello.print();
		
    System.out.println("Goodbye!!!,program over...");
  }
}