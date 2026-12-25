// Item.h: interface for the Item class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ITEM_H__E320CD34_8753_11D4_88E0_508751C10000__INCLUDED_)
#define AFX_ITEM_H__E320CD34_8753_11D4_88E0_508751C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Operator.h"
#include "Variable.h"

#define TYPE_OPERATOR 1
#define TYPE_NUMBER   2
#define TYPE_VARIABLE 3

class Item {
private:
	void findAllVars(bool*);
	void findAllVars(Item&,Item&);
    bool isNumIn(Item * i);
	bool isMultOK(Item *,Item *);
	Item * findVarNotSquare(Item *);
	Item * findSquare(Item *);
	Item * getExpression(Item *);
	bool cutDivideExpression(Item * aTop,Item *bTop,Item *a,Item *b);
	Item * operateNumbers(Item*,Item*,Item*,Item*,int);
	int findItemOperator(Item *,Item*,int);
	void operateExpressions(Item*,Item*,Item *,Item *,int);
	bool compareItems(Item *,Item *);
	Item * findExpression(Item *);
	Item *operate(Item &,int);
	Item * findNum(Item *);
    union {
		Operator * opr;
		Number * num;
		Variable * var;
	} ;
    Item * next;
	Item * L,*R;
	int type;
	Item * getB4Item(Item *,Item *);
	Item * findVar(Item*);
    void makeEqual(Item* b,int tp);
public:
	bool deleteThis();
	void Dump(CDumpContext& dc) const;
	int deleteAll();
	void changeToVariable(char);
	void changeTo(double);
	void changeVar(char,Item&);
	void changeTo(char *,int);
	bool isMultDivide();
	bool isPlusMinos();
	Item(char);
	Item();
	Item(double);
    Item(char*,int i=0) ;
	virtual ~Item();
	char getVValue();
	unsigned char getOValue();
	double getNValue();
	CString getResultString();
	Item * getResult(int result_type,int&num_results,Item&VResult,Item&otherVars);
	int getType();
	bool operator !=(Item&);
	bool operator ==(Item&);
	void operator = (Item);
	void operator |= (Item);
	void operator &= (Item);
	void operator &= (Item*);
	void operator *=(double);
	Item* operator *(Item*);
	Item* operator -(Item*);
	Item* operator +(Item*);
	Item* operator /(Item*);
	Item* operator *(Item&);
	Item* operator -(Item&);
	Item* operator +(Item&);
	Item* operator /(Item&);
	Item * calculate();
	void setLeaves(Item *,Item *);
    int isOperator();
    bool isNumber();
	int isVar();
    void setNext(Item * ) ;
    Item * getNext() ;
};

#endif // !defined(AFX_ITEM_H__E320CD34_8753_11D4_88E0_508751C10000__INCLUDED_)
