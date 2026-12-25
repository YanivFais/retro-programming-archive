// linkedListArray.cpp: implementation of the linkedListArray class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Calc.h"
#include "linkedListArray.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

linkedListArray::linkedListArray()
{
  top = NULL;
  length = 0;
}

linkedListArray::~linkedListArray()
{

}

void linkedListArray::Add(ItemListItem * i)
{
	if (length>0) {
		(*this)[length-1]->setNext(i);
	}
	else top = i;
	length++;
}
void linkedListArray::Add(linkedList * i)
{
	ItemListItem * new_one = new ItemListItem(i);
	Add(new_one);
}

ItemListItem * linkedListArray::getAt(int n)
{
	ItemListItem * ili = top;
	while ((ili!=NULL)&&(n>0)) {
		ili = ili->getNext();
		n--;
	}
	return ili;
}
ItemListItem * linkedListArray::operator [](int n)
{
	return getAt(n);
}

int linkedListArray::getLength()
{
  return length;
}

#define DELETED 0xdddddddd
void linkedListArray::deleteAll()
{
	for (int i = length-1;i>-1;i--) {
		ItemListItem * n = getAt(i);
		if ((n!=NULL)&&((unsigned int)n!=DELETED)) {
			n->deleteAll();
			delete(n);
		}
	}
	top = NULL;
	length = 0;
}
void linkedListArray::Dump(CDumpContext& dc) const
{
	dc << top->getResultString();
}
