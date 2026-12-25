
public class Student
{
	String name;
	long ID;
	public Student(String name,long iNum) {
		this.name = name;
		ID = iNum;
	}
    public String toString()  {
		return "Student:" + name + " #" +  ID;
    }
	public long getID() { return ID; }
	public String getName() { return name; }
}

