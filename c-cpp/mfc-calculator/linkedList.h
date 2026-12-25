// linkedList.h: interface for the linkedList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LINKEDLIST_H__E320CD33_8753_11D4_88E0_508751C10000__INCLUDED_)
#define AFX_LINKEDLIST_H__E320CD33_8753_11D4_88E0_508751C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Item.h"
#include "Variable.h"	// Added by ClassView

class linkedList  
{
protected:
    Item * top;
	Item * end;
    int length;
	Item * results;
	int results_length;
	int result_type;
	int status;
	Item VResult,otherVars;
	void setData(linkedList*);
public:
	void deleteAll();
	void AddAssignment(CString);
	int getResultsLength();
	void changeVar(char,Item&);
	char getOtherVarsValue(int);
	Item * getResult(int);
	void createEqual(Item*,Item*);
	char getVResultValue();
	linkedList(linkedList*);
	CString getResultString();
	void calculate(int);
	void createTree();
	void sort();
	int getLength();
	linkedList();
	virtual ~linkedList();
    void addItem(char *,int);
	void operator &=(linkedList &);

private:
	CString assignments;
	Item * createTree(Item*);
	Item * sortBrackets(Item *);
	Item * sortBrackets(Item *,int);
	Item * sortMultDivide(Item *);
};

#endif // !defined(AFX_LINKEDLIST_H__E320CD33_8753_11D4_88E0_508751C10000__INCLUDED_)
