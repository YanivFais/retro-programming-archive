// ItemListItem.cpp: implementation of the ItemListItem class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Calc.h"
#include "ItemListItem.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ItemListItem::ItemListItem()
{
  next = NULL;
}

ItemListItem::~ItemListItem()
{

}

void ItemListItem::setNext(ItemListItem * n)
{
  next = n;
}

ItemListItem * ItemListItem::getNext()
{
	return next;
}

ItemListItem::ItemListItem(linkedList * n) : linkedList(n)
{
  next = NULL;
}


void ItemListItem::operator =(linkedList i)
{
	setData(&i);
}
