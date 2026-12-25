program RushHour;

uses
  Forms,
  RushHourUnit in 'RushHourUnit.pas' {MainForm};

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TMainForm, MainForm);
  Application.Run;
end.
