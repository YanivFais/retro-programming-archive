// CalcView.h : interface of the CCalcView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CALCVIEW_H__66712E11_876F_11D4_88E0_508751C10000__INCLUDED_)
#define AFX_CALCVIEW_H__66712E11_876F_11D4_88E0_508751C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CCalcView : public CFormView
{
protected: // create from serialization only
	CCalcView();
	DECLARE_DYNCREATE(CCalcView)

public:
	//{{AFX_DATA(CCalcView)
	enum { IDD = IDD_CALC_FORM };
	CString	m_text;
	CString	m_Result;
	//}}AFX_DATA

// Attributes
public:
	CCalcDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCalcView)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CCalcView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CCalcView)
	afx_msg void OnButtonCalc();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in CalcView.cpp
inline CCalcDoc* CCalcView::GetDocument()
   { return (CCalcDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CALCVIEW_H__66712E11_876F_11D4_88E0_508751C10000__INCLUDED_)
