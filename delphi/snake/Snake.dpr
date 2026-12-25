program Snake;

uses
  Forms,
  UnitSnake in 'UnitSnake.pas' {SnakeForm},
  UnitBest in 'UnitBest.pas' {BestForm},
  UnitLose in 'UnitLose.pas' {LoseForm},
  UnitAbout in 'UnitAbout.pas' {AboutForm};

{$R *.RES}

begin
  Application.Initialize;
  Application.HelpFile := 'C:\My Documents\Snake\Snake.hlp';
  Application.Title := 'Snake Game';
  Application.CreateForm(TSnakeForm, SnakeForm);
  Application.CreateForm(TBestForm, BestForm);
  Application.CreateForm(TLoseForm, LoseForm);
  Application.CreateForm(TAboutForm, AboutForm);
  Application.Run;
end.
