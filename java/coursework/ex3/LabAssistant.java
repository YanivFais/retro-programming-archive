import java.util.*;

public class LabAssistant extends Assistant
{
    public LabAssistant(String name,long iNum) 
	{
		super(name,iNum);
	}
	
	public String toString() 
	{
		return "Lab Assistant:" + name + " #"+ID;
	}

}
