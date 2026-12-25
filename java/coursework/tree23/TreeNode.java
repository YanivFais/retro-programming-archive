import java.lang.*;
import java.util.*;

public class TreeNode extends Node
{
    private Node _leftChild = null;
    private Node _middleChild = null;
    private Node _rightChild = null;
    //public int leftVal = -1;
    public int rightVal = -1;

    public TreeNode()
    {
    }

    public int getNumberOfChildNodes()
    {
        if (_leftChild == null) return 0;
        else if (_middleChild == null) return 1;
        else if (_rightChild == null) return 2;
        else return 3;
    }

   public Node getLeftChild()
    {
            return _leftChild;
    }

    public Node getMiddleChild()
    {
        return _middleChild;
    }

    public Node getRightChild()
    {
        return _rightChild;
    }

    public void setLeftChild(Node child)
    {
       // if (_leftChild != null) numberOfValues -= (_leftChild.numberOfValues);
        _leftChild = child;
        if (child != null) child.parent = this;
       // if (child != null) numberOfValues += child.numberOfValues;
    }

    public void setMiddleChild(Node child)
    {
      //  if (_middleChild != null) numberOfValues -= (_middleChild.numberOfValues);
        _middleChild = child;
        if (child != null) child.parent = this;
      //  if (child != null) numberOfValues += child.numberOfValues;
    }

    public void setRightChild(Node child)
    {
      //  if (_rightChild != null) numberOfValues -= (_rightChild.numberOfValues);
        _rightChild = child;
        if (child != null) child.parent = this;
      //  if (child != null) numberOfValues += child.numberOfValues;
    }

    public void insert(int value)
    {
        insert(new ValueLeaf(value));
    }

    public void insert(Node newNode)
    {
        //numberOfValues += newNode.numberOfValues;
        //System.out.println("Inserting :"+newNode+" with value:"+newNode.value);
        if (newNode instanceof ValueLeaf && _leftChild != null && !(_leftChild instanceof ValueLeaf))
        {
            // go down..
            numberOfValues++;
            if (newNode.value < value)
            {
                //System.out.print("left..");
                _leftChild.insert(newNode);
            }
            else if (newNode.value >= rightVal && rightVal >= 0)
            {
                //System.out.print("right..");
                _rightChild.insert(newNode);
            }
            else
            {
                //System.out.print("middle..");
                _middleChild.insert(newNode);
            }
        }
        else
        {
            switch (getNumberOfChildNodes())
            {
                case 0:
                     setLeftChild(newNode);
                     newNode.parent = this;
                     low = newNode.low;
                     max = newNode.max;
                     numberOfValues += newNode.numberOfValues;
                     break;
                case 1:
                     if (newNode.value < _leftChild.value)
                     {
                        setMiddleChild(_leftChild);
                        setLeftChild(newNode);
                     }
                     else
                     {
                        setMiddleChild(newNode);
                     }
                     numberOfValues += newNode.numberOfValues;
                     value = Math.min(_middleChild.low, _middleChild.value);
                     low = Math.min(value, low);
                     max = Math.max(newNode.max, max);
                     newNode.parent = this;
                     break;
                case 2:
                     if (newNode.low < _leftChild.low)
                     {
                         setRightChild(_middleChild);
                         setMiddleChild(_leftChild);
                         setLeftChild(newNode);
                     }
                     else if (newNode.low >= _middleChild.low)
                     {
                         setRightChild(newNode);
                     }
                     else
                     {
                         setRightChild(_middleChild);
                         setMiddleChild(newNode);
                     }
                     numberOfValues += newNode.numberOfValues;
                     value = _middleChild.low;
                     rightVal = _rightChild.low;
                     low = _leftChild.low;
                     max = _rightChild.max;
                     newNode.parent = this;
                     break;
                case 3:
                     TreeNode temp = new TreeNode();
                     if (newNode.low < _leftChild.low)
                     {
                        temp.setLeftChild(_middleChild);
                        temp.setMiddleChild(_rightChild);
                        temp.value = _rightChild.low;
                        temp.low = temp.getLeftChild().low;
                        temp.max = temp.getMiddleChild().max;
                        _middleChild.parent = temp;
                        _rightChild.parent = temp;
                        temp.numberOfValues = _rightChild.numberOfValues + _middleChild.numberOfValues;
                        numberOfValues -= _rightChild.numberOfValues + _middleChild.numberOfValues - newNode.numberOfValues;

                        setMiddleChild(_leftChild);
                        setRightChild(null);
                        setLeftChild(newNode);
                        newNode.parent = this;
                        this.value = _middleChild.value;
                        rightVal = -1;
                        low = Math.min(newNode.low,newNode.value);
                        max = _middleChild.max;
                     }
                     else if (newNode.low < _middleChild.low)
                     {
                        temp.setLeftChild(_middleChild);
                        temp.setMiddleChild(_rightChild);
                        temp.value = _rightChild.low;
                        temp.low = temp.getLeftChild().low;
                        temp.max = temp.getMiddleChild().max;
                        _middleChild.parent = temp;
                        _rightChild.parent = temp;
                        temp.numberOfValues = _rightChild.numberOfValues + _middleChild.numberOfValues;
                        numberOfValues -= _rightChild.numberOfValues + _middleChild.numberOfValues - newNode.numberOfValues;

                        setMiddleChild(newNode);
                        newNode.parent = this;
                        setRightChild(null);
                        value = Math.min(newNode.low,newNode.value);
                        rightVal = -1;
                        low = Math.min(newNode.low, _leftChild.low);
                        max = _middleChild.max;
                     }
                     else if (newNode.low < _rightChild.low)
                     {
                            temp.setLeftChild(newNode);
                            temp.setMiddleChild(_rightChild);
                            temp.value = _rightChild.low;
                            newNode.parent = temp;
                            _rightChild.parent = temp;
                            temp.numberOfValues = _rightChild.numberOfValues + newNode.numberOfValues;
                            numberOfValues -= _rightChild.numberOfValues;
                            setRightChild(null);
                            rightVal = -1;
                            temp.low = Math.min(newNode.low,newNode.value);
                            temp.max = temp.getMiddleChild().max;
                            max = _middleChild.max;
                     }
                     else if (newNode.low >= _rightChild.low)
                     {
                            temp.setLeftChild(_rightChild);
                            temp.setMiddleChild(newNode);
                            temp.value = newNode.low;
                            temp.numberOfValues = _rightChild.numberOfValues + newNode.numberOfValues;
                            numberOfValues -= _rightChild.numberOfValues;
                            _rightChild.parent = temp;
                            newNode.parent = temp;
                            temp.low = Math.min(newNode.low,_rightChild.low);
                            temp.max = temp.getMiddleChild().max;
                            setRightChild(null);
                            rightVal = -1;
                            max = _middleChild.max;
                     }
                     insertToParent(temp);
                     break;
                }
        }
    }

    private void insertToParent(Node node)
    {
        if (parent != null)
        {
            TreeNode p = (TreeNode) parent;
            p.numberOfValues = 0;
            if (p.getLeftChild() != null)
            {
               p.low = p.getLeftChild().low;
               p.numberOfValues += p.getLeftChild().numberOfValues;
            }
            if (p.getMiddleChild() != null)
            {
               p.numberOfValues += p.getMiddleChild().numberOfValues;
            }
            if (p.getRightChild() != null)
            {
               p.numberOfValues += p.getRightChild().numberOfValues;
               p.max = p.getRightChild().max;
            }
            parent.insert(node);
        }
        else
        {
            TreeNode p = new TreeNode();
            TreeNode myClone = new TreeNode();
            myClone.setLeftChild(_leftChild);
            myClone.setRightChild(_rightChild);
            myClone.setMiddleChild(_middleChild);
            myClone.low = low;
            myClone.max = max;
            myClone.numberOfValues = numberOfValues;
            if (_leftChild != null)
                _leftChild.parent = myClone;
            if (_middleChild != null)
                _middleChild.parent = myClone;
            if (_rightChild != null)
                _rightChild.parent = myClone;
            myClone.value = value;
            myClone.rightVal = rightVal;
            myClone.parent = p;
            p.setLeftChild(myClone);
            p.numberOfValues = myClone.numberOfValues;
            p.low = p.getLeftChild().low;
            if (p.getRightChild() != null)
               p.max = p.getRightChild().max;
            else if (p.getMiddleChild() != null)
               p.max = p.getMiddleChild().max;
            else if (p.getLeftChild() != null)
               p.max = p.getLeftChild().max;
            p.insert(node);
            setLeftChild(p.getLeftChild());
            setMiddleChild(p.getMiddleChild());
            setRightChild(p.getRightChild());
            numberOfValues = p.numberOfValues;
            if (_leftChild != null)
                _leftChild.parent = this;
            if (_middleChild != null)
                _middleChild.parent = this;
            if (_rightChild != null)
                _rightChild.parent = this;
            low = p.low;
            max = p.max;
            value = p.value;
            rightVal = p.rightVal;
            parent = null;
        }
    }

    public Node delete(Node node)
    {
        //TreeNode parent = (TreeNode) node.parent;
        if (node instanceof TreeNode)
        {
           TreeNode t = (TreeNode) node;
           if (t.getLeftChild() != null)
                      t.getLeftChild().parent = this;
           if (t.getMiddleChild() != null)
                      t.getMiddleChild().parent = this;
           if (t.getRightChild() != null)
                      t.getRightChild().parent = this;

        }
        switch (getNumberOfChildNodes())
        {
            case 3:
                 if (_leftChild.equals(node))
                 {
                    numberOfValues -= _leftChild.numberOfValues;
                    // frei left kinder
                    setLeftChild(_middleChild);
                    setMiddleChild(_rightChild);
                    setRightChild(null);
                    value = _middleChild.value;
                    rightVal = -1;
                    low = _leftChild.low;
                    updateParent();
                 }
                 else if (_middleChild.equals(node))
                 {
                    numberOfValues -= _middleChild.numberOfValues;
                    // frei mittel kinder, schnell, jude
                    setMiddleChild(_rightChild);
                    setRightChild(null);
                    value = _middleChild.value;
                    rightVal = -1;
                    updateParent();
                 }
                 else if (_rightChild.equals(node))
                 {
                    numberOfValues -= _rightChild.numberOfValues;
                    // frei racht kinder
                    setRightChild(null);
                    max = _middleChild.max;
                    rightVal = -1;
                    updateParent();
                 }
                 return this;
                 //break;
            case 2:
                 if (_leftChild.equals(node))
                 {
                    numberOfValues -= _leftChild.numberOfValues;
                    if (parent != null)
                    {
                       Node t = ((TreeNode)parent).delete(this);
                       _middleChild.parent = null;

                       //((TreeNode)parent).insert(_middleChild);
                       t.insert(_middleChild);
                      return _middleChild; //(TreeNode)parent;
                   }
                    else
                    {
                       if (_middleChild instanceof TreeNode)
                       {
                           value = _middleChild.value;
                           rightVal = ((TreeNode)_middleChild).rightVal;
                           low = _middleChild.low;
                           max = _middleChild.max;
                           numberOfValues = _middleChild.numberOfValues;
                           setLeftChild(((TreeNode)_middleChild).getLeftChild());
                           setRightChild(((TreeNode)_middleChild).getRightChild());
                           setMiddleChild(((TreeNode)_middleChild).getMiddleChild());
                       }
                       else
                       {
                           setLeftChild(_middleChild);
                           setMiddleChild(null);
                           setRightChild(null);
                           value = -1;
                           rightVal = -1;
                           low = _leftChild.low;
                           max = _leftChild.max;
                       }
                       return this;
                    }
                 }
                 else if  (_middleChild.equals(node))
                 {
                    numberOfValues -= _middleChild.numberOfValues;
                    if (parent != null)
                    {

                       Node t = ((TreeNode)parent).delete(this);
                       _leftChild.parent = null;
                       //((TreeNode)parent).insert(_leftChild);
                       t.insert(_leftChild);
                       return _leftChild; //(TreeNode) parent;
                    }
                    else
                    {
                       if (_leftChild instanceof TreeNode)
                       {
                           value = _leftChild.value;
                           rightVal = ((TreeNode)_leftChild).rightVal;
                           low = _leftChild.low;
                           max = _leftChild.max;
                           numberOfValues = _leftChild.numberOfValues;
                           setRightChild(((TreeNode)_leftChild).getRightChild());
                           setMiddleChild(((TreeNode)_leftChild).getMiddleChild());
                           setLeftChild(((TreeNode)_leftChild).getLeftChild());
                       }
                       else
                       {
                           setMiddleChild(null);
                           setRightChild(null);
                           value = -1;
                           rightVal = -1;
                           low = _leftChild.low;
                           max = _leftChild.max;
                       }
                       return this;
                    }
                 }
            case 1:
                 setLeftChild(null);
                 setRightChild(null);
                 setMiddleChild(null);
                 low = -1;
                 max = -1;
                 value = -1;
                 rightVal = -1;
                 return this;
                 //break;
       }
       return null;
    }

    public ValueLeaf findOldestLeaf(int key)
    {
           if (value == -1) // katze
           {
              if (_leftChild != null)
                 return _leftChild.findOldestLeaf(key);
              else
                  return null;
           }
           if (key < value)
              return _leftChild.findOldestLeaf(key);
           if (key == value)
           {
              if (key <= _leftChild.max)
                 return _leftChild.findOldestLeaf(key);
              else
                 return _middleChild.findOldestLeaf(key);
           }
           if (key < rightVal)
              return _middleChild.findOldestLeaf(key);
           if (rightVal == -1)
              return _middleChild.findOldestLeaf(key);
           if (key == rightVal)
           {
              if (key <= _middleChild.max)
                 return _middleChild.findOldestLeaf(key);
              else
                 return _rightChild.findOldestLeaf(key);
           }
           if (key > rightVal && rightVal >= 0)
              return _rightChild.findOldestLeaf(key);
           return null;
    }

    private void updateParent()
    {
        TreeNode p = (TreeNode) parent;
        while (p != null)
        {
            p.numberOfValues = _leftChild.numberOfValues;
            if (p.getLeftChild() != null)
               p.numberOfValues += p.getLeftChild().numberOfValues;
            if (p.getMiddleChild() != null)
               p.numberOfValues += p.getMiddleChild().numberOfValues;
            if (p.getRightChild() != null)
               p.numberOfValues += p.getRightChild().numberOfValues;
            p.low = p.getLeftChild().low;
            p.value = p.getMiddleChild().low;
            if (p.getRightChild() != null)
               p.rightVal = p.getRightChild().low;
            p = (TreeNode) p.parent;
        }
    }

    public ValueLeaf findKthLeaf(int k)
    {
           if (k == 0) return null;
           if (numberOfValues < k) return null;
           if (_leftChild != null && _leftChild.numberOfValues >= k)
              return _leftChild.findKthLeaf(k);
           if (_middleChild != null)
           {
                k -= _leftChild.numberOfValues;
                if (_middleChild.numberOfValues >= k)
                    return _middleChild.findKthLeaf(k);
                if (_rightChild != null)
                {
                     k -= _middleChild.numberOfValues;
                     if (_rightChild.numberOfValues >= k)
                        return _rightChild.findKthLeaf(k);
                }
           }
           return null;
    }


    public void print()
    {
        System.out.println();
        //System.out.println("Left Value:"+value+", Right Value:"+rightVal);
        //System.out.println("Number of children:"+numberOfValues);
        if (getLeftChild() != null)
        {
            //System.out.println("-- Left Child:");
            getLeftChild().print();
        }
        if (getMiddleChild() != null)
        {
            //System.out.println("-- Middle Child:");
            getMiddleChild().print();
        }
        if (getRightChild() != null)
        {
            //System.out.println("-- Right Child:");
            getRightChild().print();
        }
    }

    public void remove(Node node)
    {
        switch (getNumberOfChildNodes())
        {
            case 3:
                 if (_leftChild.equals(node))
                 {
                    numberOfValues -= _leftChild.numberOfValues;
                    // frei left kinder
                    setLeftChild(_middleChild);
                    setMiddleChild(_rightChild);
                    setRightChild(null);
                    value = _middleChild.value;
                    rightVal = -1;
                    low = _leftChild.low;
                    updateParent();
                 }
                 else if (_middleChild.equals(node))
                 {
                    numberOfValues -= _middleChild.numberOfValues;
                    // frei mittel kinder, schnell, jude
                    setMiddleChild(_rightChild);
                    setRightChild(null);
                    value = _middleChild.value;
                    rightVal = -1;
                    updateParent();
                 }
                 else if (_rightChild.equals(node))
                 {
                    numberOfValues -= _rightChild.numberOfValues;
                    // frei racht kinder
                    setRightChild(null);
                    max = _middleChild.max;
                    rightVal = -1;
                    updateParent();
                 }
                 break;

            case 2:
                 if (_leftChild.equals(node))
                 {
                    _leftChild = _middleChild;
                    setMiddleChild(null);
                 }
                 else if (_middleChild.equals(node))
                 {
                    setMiddleChild(null);
                 }
                 if (parent == null)
                 {
                    if (_leftChild instanceof TreeNode)
                    {
                        setRightChild(((TreeNode)_leftChild).getRightChild());
                        setMiddleChild(((TreeNode)_leftChild).getMiddleChild());
                        setLeftChild(((TreeNode)_leftChild).getLeftChild());
                    }
                    calculateValues();
                 }
                 else if (parent.getLeftChild().equals(this))
                 {
                    TreeNode middleFrere = (TreeNode)parent.getMiddleChild();
                    TreeNode rightFrere = (TreeNode)parent.getRightChild();
                    if (middleFrere.getNumberOfChildNodes() == 3)
                    {
                       setMiddleChild(middleFrere.getLeftChild());
                       middleFrere.setLeftChild(middleFrere.getMiddleChild());
                       middleFrere.setMiddleChild(middleFrere.getRightChild());
                       middleFrere.setRightChild(null);
                       calculateValues();
                       middleFrere.calculateValues();
                    }
                    else if (rightFrere != null && rightFrere.getNumberOfChildNodes() == 3)
                    {
                       setMiddleChild(middleFrere.getLeftChild());
                       middleFrere.setLeftChild(middleFrere.getMiddleChild());
                       middleFrere.setMiddleChild(rightFrere.getLeftChild());
                       rightFrere.setLeftChild(rightFrere.getMiddleChild());
                       rightFrere.setMiddleChild(rightFrere.getRightChild());
                       rightFrere.setRightChild(null);
                       calculateValues();
                       middleFrere.calculateValues();
                       rightFrere.calculateValues();
                    }
                    else
                    {
                       middleFrere.setRightChild(middleFrere.getMiddleChild());
                       middleFrere.setMiddleChild(middleFrere.getLeftChild());
                       middleFrere.setLeftChild(_leftChild);
                       middleFrere.calculateValues();
                       parent.remove(this);
                    }
                 }
                 else if (parent.getMiddleChild().equals(this))
                 {
                    TreeNode leftFrere = (TreeNode)parent.getLeftChild();
                    TreeNode rightFrere = (TreeNode)parent.getRightChild();
                    if (leftFrere.getNumberOfChildNodes() == 3)
                    {
                       setMiddleChild(_leftChild);
                       setLeftChild(leftFrere.getRightChild());
                       leftFrere.setRightChild(null);
                       calculateValues();
                       leftFrere.calculateValues();
                    }
                    else if (rightFrere != null && rightFrere.getNumberOfChildNodes() == 3)
                    {
                       setMiddleChild(rightFrere.getLeftChild());
                       rightFrere.setLeftChild(rightFrere.getMiddleChild());
                       rightFrere.setMiddleChild(rightFrere.getRightChild());
                       rightFrere.setRightChild(null);
                       calculateValues();
                       rightFrere.calculateValues();
                    }
                    else
                    {
                       leftFrere.setRightChild(_leftChild);
                       leftFrere.calculateValues();
                       parent.remove(this);
                    }
                 }
                 else if (parent.getRightChild().equals(this))
                 {
                    TreeNode leftFrere = (TreeNode)parent.getLeftChild();
                    TreeNode middleFrere = (TreeNode)parent.getMiddleChild();
                    if (middleFrere.getNumberOfChildNodes() == 3)
                    {
                       setMiddleChild(_leftChild);
                       setLeftChild(middleFrere.getRightChild());
                       middleFrere.setRightChild(null);
                       calculateValues();
                       middleFrere.calculateValues();
                    }
                    else if (leftFrere != null && leftFrere.getNumberOfChildNodes() == 3)
                    {
                       setMiddleChild(_leftChild);
                       setLeftChild(middleFrere.getMiddleChild());
                       middleFrere.setMiddleChild(middleFrere.getLeftChild());
                       middleFrere.setLeftChild(leftFrere.getRightChild());
                       leftFrere.setRightChild(null);
                       calculateValues();
                       middleFrere.calculateValues();
                       leftFrere.calculateValues();
                    }
                    else
                    {
                       middleFrere.setRightChild(_leftChild);
                       middleFrere.calculateValues();
                       parent.remove(this);
                    }
                 }
                 break;

            case 1:
                 setLeftChild(null);
                 setRightChild(null);
                 setMiddleChild(null);
                 calculateValues();
                 break;
        }
    }

    private void calculateValues()
    {
       low = -1;
       max = -1;
       value = -1;
       rightVal = -1;
       numberOfValues = 0;
       if (_leftChild != null)
       {
          low = _leftChild.low;
          numberOfValues += _leftChild.numberOfValues;
       }
       if (_middleChild != null)
       {
          max = _middleChild.max;
          value = _middleChild.low;
          numberOfValues += _middleChild.numberOfValues;
       }
       if (_rightChild != null)
       {
          max = _rightChild.max;
          rightVal = _rightChild.low;
          numberOfValues += _rightChild.numberOfValues;
       }
    }

    public String toString()
    {
           return new String(low+"|"+value+"|"+((_leftChild!=null)?_leftChild.toString():"")+((_middleChild!=null)?_middleChild.toString():"")+((_rightChild!=null)?_rightChild.toString():"")+rightVal+"|"+max);
    }


    public void printTree(Vector v,int level)
    {
      if (v.size()<=level)
      {
        Vector Vlevel = new Vector(1);
        v.addElement(Vlevel);
      }
      Integer Ivalue = new Integer(value);
      Integer Irvalue = new Integer(rightVal);
      ((Vector)v.elementAt(level)).addElement(Ivalue);
      ((Vector)v.elementAt(level)).addElement(Irvalue);
      if (_leftChild!=null)
      {
        if (_leftChild.parent!=this)
          System.out.println("ERROR IN PARENTS!!");
        _leftChild.printTree(v,level+1);
      }
      if (_middleChild!=null)
      {
        if (_leftChild.parent!=this)
          System.out.println("ERROR IN PARENTS!!");
        _middleChild.printTree(v,level+1);
      }
      if (_rightChild!=null)
      {
        if (_leftChild.parent!=this)
          System.out.println("ERROR IN PARENTS!!");
        _rightChild.printTree(v,level+1);
      }
    }
}


