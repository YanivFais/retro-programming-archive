VERSION 5.00
Begin VB.Form frmPicture 
   Caption         =   "Picture"
   ClientHeight    =   3525
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   4515
   LinkTopic       =   "Form1"
   MDIChild        =   -1  'True
   ScaleHeight     =   3525
   ScaleWidth      =   4515
   Begin VB.PictureBox PictureBox 
      Align           =   1  'Align Top
      AutoSize        =   -1  'True
      DrawWidth       =   5
      Height          =   3090
      Left            =   0
      ScaleHeight     =   212.632
      ScaleMode       =   0  'User
      ScaleWidth      =   197.342
      TabIndex        =   0
      Top             =   0
      Width           =   4515
   End
End
Attribute VB_Name = "frmPicture"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Public Sub initPicture(FileName As String)
 
  ''PictureBox.ScaleMode = 3
  PictureBox.Picture = LoadPicture(FileName)
'  PictureBox.Height = PictureBox.Picture.Height
  'PictureBox.Width = PictureBox.Picture.Width
  Height = PictureBox.Picture.Height / Screen.TwipsPerPixelX
  Width = PictureBox.Picture.Width / Screen.TwipsPerPixelY
  PictureBox.ScaleWidth = 1000
  PictureBox.ScaleHeight = 1000
  Caption = FileName
  PictureBox.Refresh
End Sub
Private Sub PictureBox_Resize()
   Caption = Height & " " & Width & " " & PictureBox.ScaleHeight
'   ScaleHeight = ScaleHeight + 100
End Sub
