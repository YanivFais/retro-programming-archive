import java.util.*;

public abstract class Node
{
    public TreeNode parent;


    public Node()
    {

    }

    public int value = -1;

    public int low = Integer.MAX_VALUE;

    public int max = -1;

    public int numberOfValues = 0;

    public int sumOfValues = 0;

    public abstract void insert(Node node);

    public abstract ValueLeaf findKthLeaf(int k);

    public abstract ValueLeaf findOldestLeaf(int key);

    public abstract void print();

    public abstract void printTree(Vector v,int level);

}