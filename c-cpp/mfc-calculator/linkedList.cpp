// linkedList.cpp: implementation of the linkedList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Calc.h"
#include "linkedList.h"

#include "Item.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

linkedList::linkedList()
{
  length = status = results_length = result_type = 0;
  top = results = end = NULL;
}

linkedList::~linkedList()
{
	int i = 0;
	Item * b4=top,* current=top;
	while (i<length) {
        if (b4!=NULL) 
			current = b4->getNext();
//		delete(b4);
		b4 = current;
		i++;
	}
}
void linkedList :: addItem(char *s,int i) {
  Item *newItem;
  newItem = new Item(s,i); 
  newItem->setNext(NULL);
  if (length!=0) end->setNext(newItem);
  end = newItem;
  if (length==0) {
    top = end;
 }
  length++;
  status = 1;
}

int linkedList::getLength()
{
  return length;
}

void linkedList::sort()
{
	if (status==1) {
		top = sortBrackets(top,1);
		top = sortMultDivide(top);
		status = 2;
	}
}

void linkedList::createTree()
{
	if (status<3)
		this->sort();
	top = createTree(top);
	status = 3;
}

void linkedList::calculate(int result_type)
{
  this->result_type = result_type;
  if (status<3) 
    this->sort();
  Item *t = top->calculate();
  if (top->deleteAll())
	  delete(top);
  (top)=(t);
  t = top->calculate();
  if (top->deleteAll())
	  delete(top);
  (top)=(t);
  results = top->getResult(result_type,results_length,VResult,otherVars);
  status = 4;
}



Item * linkedList::sortBrackets(Item * start){
	return sortBrackets(start,0);
}
Item * linkedList::sortBrackets(Item * start,int tp)
{
  Item *N = start,*prev=NULL,*next,*b4prev=NULL;
  int o,a=0,cb=1;
  while (N!=NULL) {
    next = N->getNext();
    o=N->isOperator();
	if (o==B_LEFT) { //"("
		a=0;
		cb=1;
		next = N;
		while ((next->getNext()!=NULL)&&(cb>0)) {
			o=next->getNext()->getOValue();
			if (o==B_LEFT) cb++;
			if (o==B_RIGHT) cb--;
			if (cb>0) {
				next = next->getNext();
				a++;
			}
		}
		Item * nnext = next->getNext()->getNext();
		Item * b = next->getNext();
		if (b->deleteAll())
			delete(b); //")"
		next->setNext(NULL);
		b = sortBrackets(N->getNext());
		b = sortMultDivide(b);
		b = createTree(b);
        if (prev!=NULL) prev->setNext(b);
		else start = b;
		b->setNext(nnext);
		if (N->deleteAll())
			delete(N);//'('
		next = nnext;
		N = b;
		length-=(a+1)*tp;
	}
    b4prev = prev;
	prev = N;
	N = N->getNext();
  }
  return start;
}
Item * linkedList::sortMultDivide(Item * start)
{
  Item *N = start,*prev=NULL,*next,*b4prev=NULL;
  int o;
  while (N!=NULL) {
    next = N->getNext();
    o=N->isOperator();
    if (N->isMultDivide()) { // Mult or Divide
        N->setLeaves(prev,next);
		if (b4prev!=NULL) b4prev->setNext(N);
		else start = N;
		N->setNext(next->getNext());
		length-=2;
	}
	if (!N->isMultDivide()) 
		b4prev = prev;
	prev = N;
	N = N->getNext();
  }
  return start;
}

Item * linkedList::createTree(Item * start)
{
  Item * m=start,*L=start,*R=start;
  while (R->getNext()!=NULL) {
	  m = R->getNext();
	  R = m->getNext();
	  m->setLeaves(L,R);
	  L = m;
  }
  return m;
}



CString linkedList::getResultString()
{
  if (status<4) 
	  calculate(result_type);
  if (status==4) {
	Item * R = results;
	CString tmp;
	CString resultS;
	CString rvl;
	(rvl)+=assignments;
	if ((result_type==1)&&(results_length==0)) 
		resultS.Format("%c=***NO RESULT!!!***",VResult.getVValue());
	else {
		if (result_type==1)
			resultS.Format("%c=",VResult.getVValue());
		while (R!=NULL) 
		{
			if ((result_type==1)&&(R->getNext()!=NULL))
				tmp.Format("%s%c",R->getResultString(),',');
			else
				tmp.Format("%s",R->getResultString());
			(resultS)= (resultS)+(tmp);
			R = R->getNext();
		}
	}
	(rvl) = assignments + (resultS);
	return rvl;
  }
  CString nil;
  return nil;
}

linkedList::linkedList(linkedList * n)
{
	this->setData(n);
}

char linkedList::getVResultValue()
{
	return VResult.getVValue();
}

void linkedList::createEqual(Item * a, Item * b)
{
  Item * p = &otherVars,*d=otherVars.getNext();
  while (d!=NULL) {
	  p = d;
	  d = d->getNext();
	  delete(p);
  }
  this->otherVars.setNext(NULL);
  this->otherVars.changeToVariable('\0');
  Item * new_top = new Item("-",TYPE_OPERATOR);
  Item * A = new Item(),*B = new Item();
  (*A)&=(*a);
  (*B)&=(*b);
  new_top->setLeaves(A,B);
  this->top = new_top;
  this->result_type = 1;   // don't know ???
  this->status = 3;
}

Item * linkedList::getResult(int a)
{
	Item * rvl = results;
	while ((rvl!=NULL)&&(a>0)) {
		rvl = rvl->getNext();
		a--;
	}
	return rvl;
}

void linkedList::setData(linkedList * n)
{
  this->end = n->end;
  this->result_type = n->result_type;
  this->results = n->results;
  this->results_length = n->results_length;
  this->status = n->status;
  this->top = n->top;
  this->VResult = n->VResult;
  this->length = n->length;
  this->assignments = n->assignments;
  this->otherVars = n->otherVars;
}

char linkedList::getOtherVarsValue(int i)
{
  Item * p = &otherVars;
  while ((i>0)&&(p!=NULL)) {
	  i--;
	  p = p->getNext();
  }
  if (p==NULL) return ('\0');
  else return p->getVValue();
}


void linkedList::changeVar(char var, Item &nV)
{
  this->top->changeVar(var,nV);
}

int linkedList::getResultsLength()
{
  return this->results_length;
}

void linkedList::AddAssignment(CString new_as)
{
  this->assignments+=new_as;
}

void linkedList::operator &=(linkedList & i)
{
	(*this ) = i;
	top = new Item();
	(*top) &= *(i.top);
}
#define DELETED 0xdddddddd
void linkedList::deleteAll()
{
	if ((top!=NULL)&&((unsigned int)top!=DELETED)) {
		if (top->deleteAll())
			delete(top);
	}
	top = NULL;
//	if ((end!=NULL)&&((unsigned int)end!=DELETED)) {
//		if (end->deleteAll())
			//delete(end);
//	}
	end = NULL;
	if ((results!=NULL)&&((unsigned int)results!=DELETED)) {
		for (int i=this->results_length-1;i>-1;i--) {
			Item * r =getResult(i);
			if (r->deleteAll())
				delete(r);
		}
	}
	results = NULL;
	this->otherVars.deleteAll();
	this->VResult.deleteAll();
//  if (assignments!="") this->assignments = "";
	this->length = 0;
	this->result_type = 0;
	this->results_length = 0;
	this->status = 0;
}
