import java.util.*;

public class Lecturer extends Person 
{
	private Hashtable courses;
	
	public Lecturer(String name,long iNum) 
	{
		super(name,iNum);
		courses = new Hashtable();
	}

	public String toString()  
	{
		return "Lecturer:" + name + " #" +  ID;
    }
    
	public void addCourse(Course course) 
	{
		if (super.addACourse(course))
		  course.setLecturer(this);
    }
     
	public void removeCourse(Course course) 
	{
        if (super.removeACourse(course))
		  course.unsetLecturer(this);
    }
}
