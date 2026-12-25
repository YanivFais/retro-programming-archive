object frmGraph: TfrmGraph
  Left = 132
  Top = 88
  Width = 650
  Height = 431
  Caption = 'Graph Maker'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  Menu = MainMenu1
  OldCreateOrder = False
  OnCreate = FormCreate
  OnShow = onShow
  PixelsPerInch = 96
  TextHeight = 13
  object lblXs: TLabel
    Left = 30
    Top = 45
    Width = 22
    Height = 13
    Caption = 'lblXs'
  end
  object lblYs: TLabel
    Left = 200
    Top = 45
    Width = 22
    Height = 13
    Caption = 'lblYs'
  end
  object Screen: TImage
    Left = 0
    Top = 96
    Width = 609
    Height = 257
  end
  object SBGrid: TSpeedButton
    Left = 420
    Top = 40
    Width = 30
    Height = 30
    Caption = 'Grid'
    OnClick = SBGridClick
  end
  object edtFormula: TEdit
    Left = 0
    Top = 0
    Width = 513
    Height = 21
    TabOrder = 0
    Text = 'Sin(x)'
  end
  object btnDraw: TButton
    Left = 336
    Top = 45
    Width = 75
    Height = 25
    Caption = 'Draw'
    TabOrder = 1
    OnClick = btnDrawClick
  end
  object ScrollBar1: TScrollBar
    Left = 8
    Top = 360
    Width = 601
    Height = 16
    PageSize = 0
    TabOrder = 2
  end
  object ScrollBar2: TScrollBar
    Left = 616
    Top = 96
    Width = 16
    Height = 281
    Kind = sbVertical
    PageSize = 0
    TabOrder = 3
  end
  object ScrollBarYh: TScrollBar
    Left = 314
    Top = 30
    Width = 16
    Height = 60
    Kind = sbVertical
    PageSize = 0
    Position = 50
    TabOrder = 4
    OnChange = ScrollBarYhChange
  end
  object ScrollBarXl: TScrollBar
    Left = 0
    Top = 30
    Width = 16
    Height = 60
    Kind = sbVertical
    PageSize = 0
    Position = 50
    TabOrder = 5
    OnChange = ScrollBarXlChange
  end
  object ScrollBarXh: TScrollBar
    Left = 140
    Top = 30
    Width = 16
    Height = 60
    Kind = sbVertical
    PageSize = 0
    Position = 50
    TabOrder = 6
    OnChange = ScrollBarXhChange
  end
  object ScrollBarYl: TScrollBar
    Left = 170
    Top = 30
    Width = 16
    Height = 60
    Kind = sbVertical
    PageSize = 0
    Position = 50
    TabOrder = 7
    OnChange = ScrollBarYlChange
  end
  object MainMenu1: TMainMenu
    Left = 536
    object mnuFile: TMenuItem
      Caption = '&File'
      object mnuFileExit: TMenuItem
        Caption = 'E&xit'
        OnClick = mnuFileExitClick
      end
    end
  end
end
