VERSION 5.00
Begin VB.Form frmHelloWorld 
   AutoRedraw      =   -1  'True
   BackColor       =   &H8000000D&
   Caption         =   "My 1st app"
   ClientHeight    =   3195
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   4680
   DrawMode        =   7  'Invert
   FillColor       =   &H00008000&
   FillStyle       =   3  'Vertical Line
   FontTransparent =   0   'False
   ForeColor       =   &H8000000E&
   Icon            =   "frmWorld.frx":0000
   LinkTopic       =   "Form1"
   MousePointer    =   3  'I-Beam
   Picture         =   "frmWorld.frx":030A
   RightToLeft     =   -1  'True
   ScaleHeight     =   3195
   ScaleWidth      =   4680
   Begin VB.CommandButton cmdOK 
      Caption         =   "&OK"
      Height          =   495
      Left            =   240
      TabIndex        =   0
      Top             =   480
      Width           =   3255
   End
   Begin VB.Label lblHelloWorld1 
      Caption         =   "Hello World"
      Height          =   255
      Left            =   960
      TabIndex        =   1
      Top             =   120
      Width           =   1935
   End
End
Attribute VB_Name = "frmHelloWorld"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False

Private Sub lblHelloWorld_Click()

End Sub

Private Sub cmdOK_Click()
  Unload Me
  Set frmHelloWorld1 = Nothing
End Sub

Private Sub Form_Resize()
     Left = (Screen.Width - Width) / 2
     Width = (Screen.Height - Height) / 2
End Sub
