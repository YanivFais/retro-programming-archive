Unit RepWPUnit;

interface

Uses
  SysUtils;


Const
  FileName = 'C:\Graphics\WP\WPaper.Bat';

  Procedure MainRepWP;

implementation

  Function UpCaseStr(S : String) : String;
  Var i : Integer;
  Begin
    For i := 1 To Length(S) Do S[i] := UpCase(S[i]);
    UpCaseStr := S;
  End;
  Function ReadFile(FName : String) : String;
  Var
    T : Text;
  Begin
    Assign(T,FileName);
    Reset(T);
    ReadLn(T); (*The Del line*)
    Read(T,FName); (*copy FName*)
    Delete(FName,1,20);
    Delete(FName,Pos(' ',FName),Length(FName)-Pos(' ',FName)+1);
    Close(T);
    ReadFile := FName;
  End;
  Procedure WriteFile(Txt : String);
  Var
    T : Text;
  Begin
    Assign(T,FileName);
    ReWrite(T);
    WriteLn(T,'Del C:\Graphics\WP\WP.Bmp');
    WriteLn(T,'Copy C:\Graphics\Wp\'+Txt+ ' C:\Graphics\WP\WP.Bmp');
    Close(T);
  End;
  Function FindNextFile(FName : String) : String;
  Var
    Dir : TSearchRec;
    Found : Boolean;
    FFResult : Integer;
  Begin
    Found := False;
    FFResult := FindFirst('C:\Graphics\WP\*.Bmp',$3F,Dir);
    While (FFResult=0)And(Found=False) Do
    Begin
      If UpCaseStr(Dir.Name)=UpCaseStr(FName) Then Found:=True;
      FFResult := FindNext(Dir);
    End;
    If (FFResult<>0) Then
    Begin
      FFResult := FindFirst('C:\Graphics\WP\*.Bmp',$3F,Dir);
    End;
    FindClose(Dir);
    FindNextFile := Dir.Name;
  End;
  Procedure MainRepWP;
  Var
    S : String;
  Begin
    S := ReadFile(FileName);
    S := FindNextFile(S);
    WriteFile(S);
  End;
Begin
  MainRepWP;
End.