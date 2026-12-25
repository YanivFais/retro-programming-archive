// Number.h: interface for the Number class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_NUMBER_H__E320CD32_8753_11D4_88E0_508751C10000__INCLUDED_)
#define AFX_NUMBER_H__E320CD32_8753_11D4_88E0_508751C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Number 
{
protected:
  double value;
public:
	Number();
	virtual ~Number();
    Number(double d); 
    double getValue();
    void operator *=(double b);
};

#endif // !defined(AFX_NUMBER_H__E320CD32_8753_11D4_88E0_508751C10000__INCLUDED_)
