import java.util.*;


public class Tree23
{

  TreeNode mainTree;

  TreeNode otherTree;

  int counter = 0;

  public Tree23()
  {
      mainTree = new TreeNode();
      otherTree = new TreeNode();
  }

  public void Insert(int k)
  {
         ValueLeaf newLeaf = new ValueLeaf(k, ++counter);
         System.out.println(newLeaf);
         mainTree.insert(newLeaf);
         PointerLeaf pointer = new PointerLeaf(counter, newLeaf);
         otherTree.insert(pointer);
  }

  public int FindOldest(int k)
  {
         PointerLeaf p = (PointerLeaf) otherTree.findKthLeaf(k);
         if (p != null)
                  return p.pointedNode.value;
         return -1;
  }

  public int Delete(int k)
  {
        ValueLeaf leafToDelete = mainTree.findOldestLeaf(k);
        if (leafToDelete != null)
        {
           ((TreeNode)leafToDelete.parent).remove(leafToDelete);
           ValueLeaf leafToDelete2 = otherTree.findOldestLeaf(leafToDelete.index);
           ((TreeNode)leafToDelete2.parent).remove(leafToDelete2);
           return leafToDelete.value;
        }
        return -1;
  }

  public void paintTree()
  {
    Vector printedTree = new Vector(1);
    mainTree.printTree(printedTree,0);
    int l = 30;
    for (int i=0;i<printedTree.size();i++)
    {
      for (int j=0;j<((Vector)printedTree.elementAt(i)).size();j++)
      {
        if (j%2==0)
          for (int k=0;k<l;k++)
            System.out.print(" ");
        System.out.print(((Integer)((Vector)printedTree.elementAt(i)).elementAt(j)).intValue()+" ");
      }
      System.out.println();
      l/=2;
    }

  }

  public static void main(String args[])
  {
        System.setErr(System.out);
        Tree23 tree = new Tree23();
        tree.Insert(1);
        tree.Insert(2);
        tree.Insert(3);
        tree.Insert(4);
        tree.Insert(5);
        tree.Insert(6);
        tree.Insert(7);
        tree.Insert(8);
        tree.Insert(9);
        tree.Insert(10);
        tree.Insert(11);
        tree.Insert(12);
        tree.Insert(13);
        tree.Insert(14);
        tree.Insert(15);
        tree.Insert(16);
        tree.paintTree();
        //tree.mainTree.print();
        //tree.otherTree.print();
        System.out.println("\n\nDeleting...");
        String s = tree.mainTree.toString();
        /*System.out.println(tree.Delete(6));*/
        for (int k=1; k<17; k++)
        {
           System.out.println(k);
           /*if (k == 6)
              tree.mainTree.print();*/
           System.out.println(tree.Delete(k));
           tree.Insert(k);
        }
        System.out.println("After Delete...");
        tree.paintTree();
        //tree.otherTree.print();
        //System.out.println(tree.Delete(18));
        //tree.mainTree.print();
        //System.out.println(tree.Delete(3));
        //System.out.println(tree.Delete(6));
        //System.out.println(tree.Delete(12));
        //System.out.println(tree.Delete(7));
        //System.out.println(tree.Delete(15));
        //System.out.println(tree.Delete(9));
        //System.out.println(tree.Delete(8));
//        tree.mainTree.print();
        /*for (int i=0; i<20; i++)
        {
            double insOrDel = Math.random();
            int val = (int) Math.floor(Math.random() * 100);
            if (insOrDel <= 0.5)
            {
               System.out.println("Insert "+val);
               tree.Insert(val);
            }
            else
            {
               System.out.println("Delete "+val+"=>"+tree.Delete(val));
            }
        }
        tree.mainTree.print();*/
        /*for (int i=0;i<15; i++)
        {
            System.out.print(i+":");
            try
            {
                int leaf = tree.FindOldest(i);
                System.out.println(leaf);
            }
            catch (Exception ex)
            {
                  ex.printStackTrace(System.out);
            }
        } */
  }
}
