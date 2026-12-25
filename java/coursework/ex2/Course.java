import java.util.*;

public class Course
{
  Hashtable students;
  String name;
  long ID;
  public Course(String name,long ID) {
	  students = new Hashtable();
	  this.name = name;
	  this.ID = ID;
  }
  public void addStudnet(Student student) {
	  Long hash = new Long(student.getID());
	  if (!students.contains(student))
	    students.put(student,hash);
  }
  public void removeStudnet(Student student) {
	  if (students.contains(student))
	    students.remove(student);
  }
  public long getID() { return ID; }
  public String getName() { return name; }

  public String toString()  {
	  return "Course " + name + " #" + ID;
  }
				 
  public void print() {
	  System.out.println("Course :" + name + " #" + ID);
	  System.out.println("Registerd students:");
	  for (Enumeration e = students.keys() ; e.hasMoreElements();) {
		  System.out.println(e.nextElement());
	  }
  }
}



