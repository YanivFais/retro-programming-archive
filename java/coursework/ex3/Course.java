import java.util.*;

public abstract class Course
{
  protected String name;
  protected long ID;
  protected Hashtable students;
  protected Lecturer lecturer;
  protected Assistant assistant;
  
  public Course(String name,long ID) {
	  students = new Hashtable();
	  lecturer = new Lecturer("UNDEFINED",0);
	  assistant = new Assistant("UNDEFINED",0);
	  this.name = name;
	  this.ID = ID;
	  System.out.println(toString() + " Constructed!");
  }

  protected void finalize() throws Throwable 
  {
       System.out.println(toString() + " Destructed!");
	   super.finalize();
  }

  public long getID() { return ID; }
  public String getName() { return name; }
  public Lecturer getLecturer() { return lecturer; }
  public Assistant getAssistant() { return assistant; }
  
  public void addStudnet(Student student) {
	  Long hash = new Long(student.getID());
	  if (!students.contains(student))
	  {
	    students.put(hash,student);
		student.addCourse(this);
	  }
  }
  public void removeStudnet(Student student) 
  {
	  if (students.contains(student))
	  {
	    students.remove(student);
		student.removeCourse(this);
	  }
  }

  public void setLecturer(Lecturer lecturer) 
  {
	  this.lecturer = lecturer;
	  lecturer.addCourse(this);
  }
  
  public void unsetLecturer(Lecturer lecturer) 
  {
	  this.lecturer = null;
	  lecturer.removeCourse(this);
  }

  protected void setAssistant(Assistant assistant) 
  {
	  this.assistant = assistant;
	  assistant.addCourse(this);
  }
  
  protected void unsetAssistant(Assistant assistant) 
  {
	  this.assistant = null;
	  assistant.removeCourse(this);
  }

  public String toString()  {
	  return "Course " + name + " #" + ID;
  }
				 
  public void print() 
  {
	  System.out.println("\n"+ toString());
	  System.out.println(lecturer);
	  System.out.println(assistant);
	  System.out.println("Students:");
	  for (Enumeration e = students.elements() ; e.hasMoreElements();) {
		  System.out.println(e.nextElement());
	  }
  }
}



