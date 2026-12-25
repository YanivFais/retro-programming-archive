import java.util.*;
import java.lang.*;

/**
 * Title:
 * Description:
 * Copyright:    Copyright (c) 2002
 * Company:
 * @author
 * @version 1.0
 */

public class ValueLeaf extends Node
{
    int index = -1;
    public ValueLeaf(int val)
    {
        value = val;
        low = val;
        max = val;
        numberOfValues = 1;
        sumOfValues = val;
    }

    public ValueLeaf(int val, int index)
    {
       this(val);
       this.index = index;
    }

    public void insert(Node value)
    {
        System.err.println("cant insert into a leaf");
    }

    public void print()
    {
        System.out.println("*** Value: "+value+this);
    }

    public ValueLeaf findKthLeaf(int k)
    {
       return this;
    }

    public ValueLeaf findOldestLeaf(int key)
    {
       if (key == value)
              return this;
       return null;
    }

   /* public String toString()
    {
           return new String("Leaf:"+value);
    }*/

    public void printTree(Vector v,int level)
    {
      if (v.size()<=level)
      {
        Vector Vlevel = new Vector(1);
        v.addElement(Vlevel);
      }
      Integer Ivalue = new Integer(value);
      ((Vector)v.elementAt(level)).addElement(Ivalue);
    }

}