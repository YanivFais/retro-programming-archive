// linkedListArray.h: interface for the linkedListArray class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LINKEDLISTARRAY_H__556DFE03_956E_11D4_88E0_708050C10001__INCLUDED_)
#define AFX_LINKEDLISTARRAY_H__556DFE03_956E_11D4_88E0_708050C10001__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ItemListItem.h"

class linkedListArray   : public CObject
{
private:
	ItemListItem * getAt(int);
	ItemListItem * top;
	int length;
public:
	void Dump(CDumpContext& dc) const;
	void deleteAll();
	int getLength();
	ItemListItem * operator [](int n);
	void Add(linkedList *);
	void Add(ItemListItem *);
	linkedListArray();
	virtual ~linkedListArray();
};

#endif // !defined(AFX_LINKEDLISTARRAY_H__556DFE03_956E_11D4_88E0_708050C10001__INCLUDED_)
