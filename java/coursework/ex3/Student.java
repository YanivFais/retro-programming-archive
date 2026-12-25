
public class Student extends Person 
{
	
	public Student(String name,long iNum) 
	{
		super(name,iNum);
	}

	public String toString()  
	{
		return "Student:" + name + " #" +  ID;
    }

	public void addCourse(Course course) 
	{
		if (super.addACourse(course))
		  course.addStudnet(this);
    }
     
	public void removeCourse(Course course) 
	{
	  if (super.removeACourse(course))
	    course.removeStudnet(this);
    }
}

