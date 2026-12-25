// Variable.h: interface for the Variable class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VARIABLE_H__B80C05E1_897D_11D4_88E0_C0AB51C10000__INCLUDED_)
#define AFX_VARIABLE_H__B80C05E1_897D_11D4_88E0_C0AB51C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Variable  
{
public:
	static int isVar(char);
	char getValue();
	Variable(char);
	Variable();
	virtual ~Variable();
    void operator = (Variable b);
private:
	char value;
};

#endif // !defined(AFX_VARIABLE_H__B80C05E1_897D_11D4_88E0_C0AB51C10000__INCLUDED_)
