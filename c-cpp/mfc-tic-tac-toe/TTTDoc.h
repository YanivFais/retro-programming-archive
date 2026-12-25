// TTTDoc.h : interface of the CTTTDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_TTTDOC_H__505BD3ED_EE86_11D3_88E0_40CA45C10A01__INCLUDED_)
#define AFX_TTTDOC_H__505BD3ED_EE86_11D3_88E0_40CA45C10A01__INCLUDED_

#include "TTT.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


enum TWinType { TpX , TpO , TpN };
struct TBoard {
	TWinType D[3][3];
};
class CTTTDoc : public CDocument
{
protected: // create from serialization only
	CTTTDoc();
	DECLARE_DYNCREATE(CTTTDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTTTDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetWB(TWinType WhB);
	void SetNP(unsigned char NOP);
	TWinType GetYX(const unsigned char y,const unsigned char x);
	virtual ~CTTTDoc();
	void CpuPlay();
	TWinType CheckWin();
	int Play(CPoint point);
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
    unsigned char Must(unsigned char &X,unsigned char &Y,unsigned char Who,TBoard Board);
    short ChoosePlay(unsigned char TTurn);
 	TWinType WhosTurn(unsigned char TTurn);
	short WhosWin(unsigned char TTurn);
	TWinType Win,WhoBegins,WB;
	unsigned char Turn,NumPlayers,NP;
	bool Playing;
	TBoard Board,Boards[10];
    unsigned char Xu,Yu;

// Generated message map functions
protected:
	//{{AFX_MSG(CTTTDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TTTDOC_H__505BD3ED_EE86_11D3_88E0_40CA45C10A01__INCLUDED_)
