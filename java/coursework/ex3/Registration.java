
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
	    courses.put(hash,course);
	}
	public void removeCourse(Course course) {
	  if (courses.contains(course))
	    courses.remove(course);
	}
	public void print() 
	{
	  System.out.println("Courses:");
	  for (Enumeration e = courses.elements() ; e.hasMoreElements();) {
		  System.out.println(e.nextElement());
	  }
	}
	
    protected void finalize() throws Throwable {
	   System.out.println("Destructing registration courses....");
	   super.finalize();
    }
	
	public static void main (String[] args) 
	{
		Registration reg = new Registration();
		Lecturer javaLect = new Lecturer("Lecturer One",10000001);
		Lecturer cppLect = new Lecturer("Lecturer Two",10000002);
		Lecturer ooLect = new Lecturer("Lecturer Three", 10000003);
		LectureAssistant j_n_oMetargel = new LectureAssistant("Assistant One",1000004);
		LectureAssistant ooMetargel = new LectureAssistant("Assistant Two",1000005);
		LabAssistant pLabAst = new LabAssistant("Lab Assistant",1000006);
		Student student1= new Student("Fais Yaniv",11111111);
		Student student2= new Student("John Doe",12345678);
		Student student3= new Student("James Bond",70070070);
		
		Lesson javaLesson = new Lesson("java",3481100,javaLect,j_n_oMetargel);
		Lesson cppLesson = new Lesson("c++",3482200,ooLect,ooMetargel);
		Lesson OOADLesson = new Lesson("OOAD",3483300,ooLect,j_n_oMetargel);
		Lab    pLab = new Lab("progamming lab",3484400,javaLect,pLabAst);

		javaLesson.addStudnet(student1);
		javaLesson.addStudnet(student2);
		cppLesson.addStudnet(student3);
		OOADLesson.addStudnet(student1);
		OOADLesson.addStudnet(student2);
		pLab.addStudnet(student2);
		pLab.addStudnet(student3);
		
		reg.addCourse(javaLesson);
		reg.addCourse(cppLesson);
		reg.addCourse(OOADLesson);
		reg.addCourse(pLab);
		
		System.out.println("Student Registration example:");
		reg.print();
		
		System.out.println("\nCourses list:");
		javaLesson.print();
		cppLesson.print();
		OOADLesson.print();
		pLab.print();
		System.out.println("\nsample lecturer:");
		javaLect.print();
		System.out.println("\nsample metargel:");
		ooMetargel.print();
		System.out.println("\nsample student:");
		student1.print();
		System.gc();
    }
}
