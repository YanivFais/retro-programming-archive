import java.util.*;

public class Lab extends Course 
{
	public Lab(String name,long number)
	{
		super(name,number);
	}
	
    public Lab(String name,long number,Lecturer lect,Assistant ast) 
    {
      super(name,number);
	  lect.addCourse(this);
	  ast.addCourse(this);
    }

	public String toString()  
	{
		return "Lab Course:" + name + " #" +  ID;
    }
   
}
