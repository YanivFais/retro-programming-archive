
/**
 */
import java.util.*;

public class Registration
{
	Hashtable courses;
	public Registration() {
		courses = new Hashtable();
	}
	public void addCourse(Course course) 
	{
	  Long hash = new Long(course.getID());
	  if (!courses.contains(course))
	    courses.put(course,hash);
	}
	public void removeCourse(Course course) {
	  if (courses.contains(course))
	    courses.remove(course);
	}
	public void print() 
	{
	  System.out.println("Courses:");
	  for (Enumeration e = courses.keys() ; e.hasMoreElements();) {
		  System.out.println(e.nextElement());
	  }
	}
	public static void main (String[] args)
	{
		Registration reg = new Registration();
		Course course1 = new Course("java",3481100);
		Course course2 = new Course("c++",3482200);
		Student student1= new Student("Fais Yaniv",11111111);
		Student student2= new Student("John Doe",12345678);
		Student student3= new Student("James Bond",70070070);
		course1.addStudnet(student1);
		course1.addStudnet(student2);
		course2.addStudnet(student3);
		course2.addStudnet(student1);
		reg.addCourse(course1);
		reg.addCourse(course2);
		System.out.println("Student Registration example:");
		reg.print();
		System.out.println("Courses students list:");
		course1.print();
		course2.print();
    }
}
