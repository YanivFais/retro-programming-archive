// TTTView.h : interface of the CTTTView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_TTTVIEW_H__505BD3EF_EE86_11D3_88E0_40CA45C10A01__INCLUDED_)
#define AFX_TTTVIEW_H__505BD3EF_EE86_11D3_88E0_40CA45C10A01__INCLUDED_

#include "TTTDoc.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CTTTView : public CView
{
protected: // create from serialization only
	CTTTView();
	DECLARE_DYNCREATE(CTTTView)

// Attributes
public:
	CTTTDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTTTView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTTTView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CTTTView)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnEditPlayer1();
	afx_msg void OnEditPlayer2();
	afx_msg void OnEditWbO();
	afx_msg void OnEditWbX();
	afx_msg void OnUpdateEditPlayer1(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPlayer2(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditWbO(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditWbX(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	unsigned char NP;
	TWinType WhB;
};

#ifndef _DEBUG  // debug version in TTTView.cpp
inline CTTTDoc* CTTTView::GetDocument()
   { return (CTTTDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TTTVIEW_H__505BD3EF_EE86_11D3_88E0_40CA45C10A01__INCLUDED_)
