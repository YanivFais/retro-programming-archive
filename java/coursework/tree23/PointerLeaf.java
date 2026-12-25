

public class PointerLeaf extends ValueLeaf {

  public Node pointedNode;

  public PointerLeaf(int value, Node n)
  {
        super(value);
        pointedNode = n;
  }


}