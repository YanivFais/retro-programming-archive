import java.util.*;

public class Assistant extends Person 
{

	public Assistant(String name,long iNum) 
	{
		super(name,iNum);
	}

	public String toString()  
	{
		return "Course Assistant:" + name + " #" +  ID;
    }
    
	public void addCourse(Course course) 
	{
		if (super.addACourse(course))
		  course.setAssistant(this);
    }
     
	public void removeCourse(Course course) 
	{
	  if (super.removeACourse(course))
	    course.unsetAssistant(this);
    }

}
