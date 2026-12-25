program TTT;

uses
  Forms,
  TTTUnit in 'TTTUnit.pas' {MainTTTForm},
  EndGame in 'EndGame.pas' {frmEndGame};

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TMainTTTForm, MainTTTForm);
  Application.CreateForm(TfrmEndGame, frmEndGame);
  Application.Run;
end.
