program Snake2;

uses
  Forms,
  SnakeUnit in 'SnakeUnit.pas' {MainForm};

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TMainForm, MainForm);
  Application.Run;
end.
