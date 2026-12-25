// ItemListItem.h: interface for the ItemListItem class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ITEMLISTITEM_H__556DFE01_956E_11D4_88E0_708050C10001__INCLUDED_)
#define AFX_ITEMLISTITEM_H__556DFE01_956E_11D4_88E0_708050C10001__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "linkedList.h"

class ItemListItem : public linkedList
{
private:
	ItemListItem * next;
public:
    void operator =(linkedList);
	ItemListItem(linkedList*);
	ItemListItem * getNext();
	void setNext(ItemListItem*);
	ItemListItem();
	virtual ~ItemListItem();
	
};

#endif // !defined(AFX_ITEMLISTITEM_H__556DFE01_956E_11D4_88E0_708050C10001__INCLUDED_)
