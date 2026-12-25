// calcFormula.h: interface for the calcFormula class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CALCFORMULA_H__E320CD35_8753_11D4_88E0_508751C10000__INCLUDED_)
#define AFX_CALCFORMULA_H__E320CD35_8753_11D4_88E0_508751C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "number.h"
#include "operator.h"
#include "linkedList.h"
#include "linkedListArray.h"

class calcFormula : public CObject {
private:
	int result_type;
	char * createList(int,char *);
    char * fulldata;
    linkedListArray lists;
  public :
	  void setData(char*);
#ifdef _DEBUG
    void Dump(CDumpContext& dc) const;
#endif // _DEBUG
	calcFormula();
	virtual ~calcFormula();
    calcFormula(char * input);
    CString calculate();
};

#endif // !defined(AFX_CALCFORMULA_H__E320CD35_8753_11D4_88E0_508751C10000__INCLUDED_)
