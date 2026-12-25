import java.util.*;

public class Lesson extends Course 
{
	public Lesson(String name,long number)
	{
		super(name,number);
	}
	
    public Lesson(String name,long number,Lecturer lect,Assistant ast) 
    {
      super(name,number);
	  lect.addCourse(this);
	  ast.addCourse(this);
    }

	public String toString()  
	{
		return "Lesson Course:" + name + " #" +  ID;
    }
   
}
