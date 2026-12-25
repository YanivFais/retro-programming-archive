import java.applet.*;
import java.awt.*;

//  PWhere == ^TWhere;
   class TWhere {
    int X,Y;
    TWhere Next;
  }
  class TComputerArrayBoard {
     TWhere Where = new TWhere();
     int Score;
     boolean Eat;
     TComputerArrayBoard() {};
  }
  class TComputerBoard {
    TComputerBoard() {};
    TComputerArrayBoard[][] Data = new TComputerArrayBoard[8][8];
  }
  class TTable {
    int Data[][] = new int[8][8];
  }
  class TMove {
     int Who; //(*Who is moving?*)
     boolean Status;
     int X,Y;//  (*where from ?*)
     byte Count; //(*how many moves ?*)
     TWhere Where,WhereHead; // (*where to && where is it going through ? *)

     TMove(TMove o) {
       setMove(o);
     }

     void setMove(TMove o) {
       this.Who = o.Who;
       this.Status = o.Status;
       this.X = o.X;
       this.Y = o.Y;
       this.Count = o.Count;
       this.Where = o.Where;
       this.WhereHead = o.WhereHead;
     }
     TMove() {}
   }

