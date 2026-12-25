unit Strings;

interface
  Function Int2Str(I : LongInt) : String;
  Function Str2Int( S : String) : LongInt;
implementation

Function Int2Str(I : LongInt) : String;
Var S : String;
Begin
  Str(I,S);
  Int2Str := S;
End;
Function Str2Int( S : String) : LongInt;
Var
  I : LongInt;
  Code : Integer;
Begin
  Val(S,I,Code);
  Str2Int := I;
End;
end.
