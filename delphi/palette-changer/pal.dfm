object Form1: TForm1
  Left = 234
  Top = 4
  Width = 554
  Height = 538
  Caption = 'Form1'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object Image1: TImage
    Left = 32
    Top = 16
    Width = 489
    Height = 225
  end
  object SpeedButton1: TSpeedButton
    Left = 240
    Top = 472
    Width = 81
    Height = 25
    Caption = 'Save .Pal'
    OnClick = SpeedButton1Click
  end
  object btnTransform: TSpeedButton
    Left = 152
    Top = 472
    Width = 81
    Height = 25
    Caption = 'Save All New'
    OnClick = btnTransformClick
  end
  object lblNumColors: TLabel
    Left = 336
    Top = 472
    Width = 126
    Height = 25
    Caption = '                                          '
  end
  object lblInfo: TLabel
    Left = 27
    Top = 256
    Width = 494
    Height = 17
  end
  object ListBox: TListBox
    Left = 16
    Top = 280
    Width = 505
    Height = 177
    ItemHeight = 13
    TabOrder = 0
    OnClick = ItemSelected
  end
  object btnAdd: TButton
    Left = 16
    Top = 472
    Width = 57
    Height = 25
    Caption = 'Add'
    TabOrder = 1
    OnClick = btnAddClick
  end
  object btnSub: TButton
    Left = 80
    Top = 472
    Width = 65
    Height = 25
    Caption = 'Subtract'
    TabOrder = 2
    OnClick = btnSubClick
  end
  object OpenPictureDialog: TOpenPictureDialog
    Left = 8
    Top = 8
  end
  object SaveDialog: TSaveDialog
    Left = 8
    Top = 40
  end
end
