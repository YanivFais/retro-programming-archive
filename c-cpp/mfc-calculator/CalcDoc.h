// CalcDoc.h : interface of the CCalcDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CALCDOC_H__66712E0F_876F_11D4_88E0_508751C10000__INCLUDED_)
#define AFX_CALCDOC_H__66712E0F_876F_11D4_88E0_508751C10000__INCLUDED_

#include "calcFormula.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CCalcDoc : public CDocument
{
protected: // create from serialization only
	CCalcDoc();
	DECLARE_DYNCREATE(CCalcDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCalcDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
	calcFormula calculator;
public:
	virtual ~CCalcDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CCalcDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CALCDOC_H__66712E0F_876F_11D4_88E0_508751C10000__INCLUDED_)
