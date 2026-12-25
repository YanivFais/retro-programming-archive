program palprj;

uses
  Forms,
  pal in 'pal.dpr' {Form1};

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TForm1, Form1);
  Application.Run;
end.
