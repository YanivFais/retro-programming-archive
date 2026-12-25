import java.util.*;

public class Person
{
	
	protected String name;
	protected long ID;
	protected Hashtable courses;
	
	public long getID() { return ID; }
	public String getName() { return name; }

	public Person(String name,long iNum) 
	{
		courses = new Hashtable();
		this.name = name;
		ID = iNum;
  	    System.out.println(toString() + " Constructed!");
	}
	
    protected void finalize() throws Throwable 
	{
       System.out.println(toString() + " Destructed!");
	   super.finalize();
    }

	protected boolean addACourse(Course course) 
	{
      Long hash = new Long(course.getID());
	  if (!courses.contains(course)) 
	  {
		  courses.put(hash,course);
		  return true;
	  }
	  return false;
    }
     
	protected boolean removeACourse(Course course) 
	{
	  if (courses.contains(course))
	  {
  	      courses.remove(course);
		  return true;
	  }
	  return false;
    }

	public String toString()  {
		return "Person:" + name + " #" +  ID;
    }

	public void print() 
    {
	  System.out.println(toString());
	  System.out.println("Registerd courses:");
	  for (Enumeration e = courses.elements() ; e.hasMoreElements();) {
		  System.out.println(e.nextElement());
	  }
    }
}
