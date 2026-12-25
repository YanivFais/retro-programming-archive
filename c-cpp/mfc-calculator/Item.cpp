// Item.cpp: implementation of the Item class.
//
//////////////////////////////////////////////////////////////////////


#include "stdafx.h"
#include "Calc.h"
#include "Item.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
#ifdef _DEBUG
void Item::Dump(CDumpContext& dc) const
{
//	calcFormula ::Dump(dc);
//	CDocument::Dump(dc);
	dc << "hey man *******";
	afxDump << "hey man????";
}
#endif

Item::Item()
{
  type = 0;
  next = L = R = NULL;
  opr = NULL;
}

Item::~Item()
{
//	if ((this->opr!=NULL)&&((unsigned int )opr!=0xdddddddd)) delete(opr);
//	deleteAll();
	//opr = NULL;
}
Item:: Item(char * s,int i) 
{ 
  if (i==TYPE_OPERATOR)  opr = new Operator(s);
  if (i==TYPE_NUMBER) {
    char * endptr;
    num = new Number(strtod(s,&endptr));
  }
  if (i==TYPE_VARIABLE) {
	  var = new Variable(s[0]);
  }
  type = i;
  L = R = NULL;
  next = NULL;
}
void Item :: setNext(Item * N) 
{ 
	next = N;
}
Item * Item :: getNext() 
{ 
	if (this!=NULL)
		return next;
	else return NULL;
}
int Item::isOperator()
{
  if (type!=TYPE_OPERATOR) return false;else return opr->getValue();
}

bool Item::isNumber()
{
  if (type!=TYPE_NUMBER) return false;else return true;
}


void Item::setLeaves(Item * a, Item * b)
{
	L = a;
	R = b; 
}

Item * Item::calculate()
{
  if (type==TYPE_OPERATOR) {
	bool ln = L->isNumber();
	int lv = L->isVar();
	bool rn = R->isNumber();
	int rv = R->isVar();
	double lnval = L->getNValue();
	double rnval = R->getNValue();
	if ((!((ln&&rv)||(lv&&rn))) 
		||( ((lnval==1)||(lnval==0)) 
		   ||((rnval==1)||(rnval==0))))
	{
	  Item *Lc= L->calculate();
	  Item *Rc= R->calculate();
	  Item * temp;// = new Item();
	  switch (opr->getValue()) {
	    case (PLUS)     : (temp) = (*Lc) + (Rc);break;
	    case (MINOS)    : (temp) = (*Lc) - (Rc);break;
	    case (MULTIPLY) : (temp) = (*Lc) * (Rc);break;
	    case (DIVIDE)   : (temp) = (*Lc) / (Rc);break;		
	  }
	  if (Lc->deleteAll())
		  delete(Lc);
	  if (Rc->deleteAll())
		  delete(Rc);
	  *this &= *temp;
	  return (temp);
	}
  }
  Item  * temp = new Item();
  (*temp) &=(*this);
  return (temp);
}

bool Item::operator ==(Item&b) {
	return (compareItems(this,&b));
}
bool Item::operator !=(Item&b) {
	return (!compareItems(this,&b));
}
Item* Item::operator +(Item&b) {
	return (*this) + (&b);
}
Item* Item::operator -(Item&b) {
	return (*this) - (&b);
}
Item* Item::operator *(Item&b) {
	return (*this) * (&b);
}
Item* Item::operator /(Item&b) {
	return (*this) / (&b);
}

Item* Item::operator +(Item*b)
{
  Item * temp;
  temp = operate(*b,PLUS);
/*if (temp==NULL) {
	  if ((this->isNumber())&&(this->getNValue()==0)) {
		  return b;
	  }
	  if ((b.isNumber())&&(b.getNValue()==0)) {
		  return (*this);
	  }
	temp = new Item("+",TYPE_OPERATOR);
	Item * l = new Item(),*r = new Item();
	(*l) &= (*this);  //new ones
 	(*r) &= (b);	//new ones
	temp->setLeaves(l,r);
	return (*temp);
  }*/
  return (temp);
}

Item* Item::operator -(Item*b)
{
  Item * temp = operate(*b,MINOS);
/*if (temp==NULL) {
    if ((b.isNumber())&&(b.getNValue()==0)) {
		  return (*this);
	}
	temp = new Item("-",TYPE_OPERATOR);
	Item * l = new Item(),*r = new Item();
	(*l) &= (*this);
	(*r) &= (b);
	temp->setLeaves(l,r);
	return (*temp);
  }*/
  return (temp);
}

void Item::operator *=(double b)
{
  if (type==TYPE_NUMBER)
	  (*this->num)*=b;
  else {
	  Item * N1 = new Item(b);
	  Item * t = (*this) * N1;
	  (*this) |= (*t);
  }
}
Item* Item::operator *(Item*b)
{
  Item * temp = NULL;
  if (isMultOK(this,b))
    temp = operate(*b,MULTIPLY);
  if (temp==NULL) {
	temp = new Item();
	if (this->isNumber()) {
		if (this->getNValue()==1) {
			(*temp) &= b;
			return temp;
		}
		if (this->getNValue()==0) {
			(*temp) &= this;
			return (temp);
		}
	}
	if (b->isNumber()) {
		if (b->getNValue()==1) {
			(*temp) &= this;
			return (temp);
		}
		if (b->getNValue()==0) {
			(*temp) &=  b;
			return (temp);
		}
	}
	temp->changeTo("*",TYPE_OPERATOR);
	Item * l = new Item(),*r = new Item();
	(*l) &= (*this);
	(*r) &= (b);
	temp->setLeaves(l,r);
	return (temp);
  }
  return (temp);
}

Item* Item::operator /(Item*b)
{
	Item * temp = operate(*b,DIVIDE);
/*if (temp==NULL) {
	if ((this->isNumber())&&(this->getNValue()==0)) {
	  return (*this);
	}
	if ((b.isNumber())&&(b.getNValue()==1)) {
	  return (*this);
	}
	temp = new Item("/",TYPE_OPERATOR);
	Item * l = new Item(),*r = new Item();
    (*l) &= (*this);
	(*r) &= (b);
	temp->setLeaves(l,r);
	return (*temp);
  }*/
	return (temp);
}

int Item ::getType()
{
  return type;
}

double Item::getNValue()
{
  if (type==TYPE_NUMBER) 
	  return num->getValue();
  else return -1;
}
#include <math.h>

CString Item::getResultString()
{
	if (type==TYPE_OPERATOR) {
		CString Ls = L->getResultString();
		CString Rs = R->getResultString();
		CString oprS;
		switch (opr->getValue()) {
		case (MULTIPLY) : (oprS) = " * ";break;
		case (DIVIDE)   : (oprS) = " / ";break;
		case (PLUS)     : (oprS) = " + ";break;
		case (MINOS)    : (oprS) = " - ";break;
		}
		if (isMultDivide()) {
			if (L->isOperator()) {
				CString  cls;// = new CString();
				cls.Format("%s%s%s","(",Ls,")");
				Ls = cls;//.GetBuffer(0);
			}
			if (R->isOperator()) {
				CString  crs;// = new CString();
				crs.Format("%s%s%s","(",Rs,")");
				Rs = crs;//->GetBuffer(0);
			}
		}
		Ls +=oprS;
		Ls +=Rs;
//		strcat(Ls,oprS);
//		strcat(Ls,Rs);
		return Ls;
	}
	if (type==TYPE_NUMBER) {
   		CString numberS;// = new CString();
		int b=0,a=0;
		double d = num->getValue();
		while (d>1) {
			d/=10;
			b++;
		}
		d = num->getValue();
		while (ceil(d)!=floor(d)) {
			d*=10;
			a++;
		}
		CString floatSb,floatS; 
		floatSb.Format("%d.%df",b,a);
		floatS = "%" + floatSb;
		numberS.Format((LPCTSTR)floatS,num->getValue());
		return numberS;//->GetBuffer(0);
	}
	if (type==TYPE_VARIABLE) {
		CString rvl;// = new char[1];
//		rvl[0] = var->getValue();
//		rvl[1] = '\0';
		rvl+=var->getValue();
		return rvl;
	}
//	return NULL;
	CString nil;
	return nil;
}
Item * Item::getResult(int result_type,int&num_results,Item&VResult,Item&otherVars)
{
  if (result_type==0) {
	  num_results = 1;
	  this->next = NULL;
	  return this;
  }
  if (result_type==1) {
	     Item cpy_this ;
		 cpy_this&=(*this);
		 bool isB = true;
	     Item * aX = findSquare(&cpy_this);
		 Item * v = findVarNotSquare(&cpy_this);
  	  	 Item  v_var;
		 if (v!=NULL) {
	  		(v_var) &= (*v);
		 }
		 if ((v==NULL)&&(aX!=NULL)) {
	  		v_var.changeTo("0",TYPE_NUMBER);
			v = findVar(aX); // wrong can be aX^2  
   		    v = new Item((char)v->getVValue());
  //	Item * o = new Item("*",TYPE_OPERATOR);
  			//>setLeaves(v,v_var);
  			(v_var) &= (*v);
			isB = false;
		 }
		 VResult.changeToVariable(v->getVValue());
		 if (!isB) 
			 if (v->deleteAll())
				 delete(v);
		 findAllVars(VResult,otherVars);
		 if (aX==NULL) {
			Item *d=getB4Item(&cpy_this,v),*rvl = v;
			if (d==NULL) {
				num_results = 1;
				return new Item((double)0);
			}
			while ((d!=NULL)&&(d->isMultDivide())) {
				rvl  = d;
				d=getB4Item(&cpy_this,d);
			}
			int o_opr = findItemOperator(&cpy_this,rvl,PLUS);
			if (o_opr==PLUS) {
				Item b((double)-1);
				Item * n = (*rvl) * (&b);
				(rvl->deleteAll());
				(*rvl) = (*n);  // is n gone ?
				if (n->deleteThis())
					delete(n);
				v = findVar(&cpy_this);
			}
			Item * vvv = new Item();
			(*vvv) &= (*rvl);
			Item * vv = vvv;
			if (getB4Item(&cpy_this,v)->getOValue()==DIVIDE)
				v->changeTo((double)1); 
			else
				v->changeTo((double)0); 
			int side = 1;
//			if (rvl->deleteAll())
//				delete(rvl);
			rvl = new Item();
			(*rvl) = (cpy_this);
			while ((*vv)!=(v_var)) {
				if (vv->isOperator()) {
					if (findVar(vv->L)) {
						d = vv->R;
						side = 1;
					}
					else {
						d = vv->L;
						side = -1;
					}
				}
				Item * R;
	  		    if (vv->getOValue()==MULTIPLY) (R) = (*rvl) / (d);
			    else if (vv->getOValue()==DIVIDE) {
				   if (side==1) (R) = (*rvl) * (d);
				   else         (R) = (*d)   / (rvl);
				}
				if (side==1) vv = vv->L;
				else vv = vv->R;
				(*rvl) |=*R;
			}
			delete(R);
			Item * (r_rvl) = rvl->calculate();
  			if (rvl->deleteThis())
				delete(rvl);
			cpy_this.deleteThis();
			v_var.deleteAll();
//			if (v->deleteAll())
				delete(v);
			if (vv->deleteAll())
				delete(vv);
			if (vvv->deleteAll())
				delete(vvv);
		    num_results = 1;
			return r_rvl;
		}
		else if (findVar(aX)->getOValue()==v->getOValue() )
		{ //Square
			v_var.deleteAll();
			Item * a1,*b1=v,*c=new Item(),*a=new Item(),*b=new Item();
			Item * bX; 
			while (aX->isMultDivide()) {
				a1 = aX;
				aX = getB4Item(&cpy_this,aX);
			}
			if (aX->isPlusMinos())
				if ((aX->getOValue()==MINOS)&&(aX->R==a1)) 
					(*a1) *= ((double)-1);
			if (isB) {
				bX = getB4Item(&cpy_this,v);
				while (bX->isMultDivide()) {
					b1 = bX;
					bX = getB4Item(&cpy_this,bX);
				}
				if (bX->isPlusMinos())
					if ((bX->getOValue()==MINOS)&&(bX->R==b1)) 
						(*b1) *= ((double)-1);
				(*b) &= (*b1);
			}
			(*a) &= (*a1);
			Item * v2 = findVar(aX);
			v2->changeTo((double)0);   // change if divide 0
			v2 = findVar(aX);
			v2->changeTo((double)0);
			if (isB) {
				v2 = findVar(bX);
				v2->changeTo((double)0); // this is c /|\ -
				v2 = findVar(b);
				v2->changeTo((double)1);
				Item * bb =	b->calculate();
				if (b->deleteAll())
					delete(b);
				b = bb;
			}
			(*c) &= cpy_this;
			v2 = findVar(a);
			v2->changeTo((double)1);
			v2 = findVar(a);
			v2->changeTo((double)1);
			Item * aa =	a->calculate();
			if (a->deleteAll())
				delete(a);
			a = aa;
			Item * cc = c->calculate();
			if (c->deleteAll())
				delete(c);
			c = cc;
			double A = a->getNValue(),C = c->getNValue();
			double B = (isB) ? b->getNValue() : 0;
			double delta = (B*B) - 4*A*C;
			cpy_this.deleteAll();
			if (a->deleteAll())
				delete(a);
			if (b->deleteAll())
				delete(b);
			if (c->deleteAll())
				delete(c);
			if (delta>0) {
				double r1 = (-B + sqrt(delta))/(2*A);
				double r2 = (-B - sqrt(delta))/(2*A);
				Item * N1 = new Item(r1);
				Item * N2 = new Item(r2);
				N1->setNext(N2);
			    num_results = 2;
				return N1;
			}
			if (delta==0) {
				double r = (-B )/(2*A);
				Item * N = new Item(r);
			    num_results = 1;
				return N;
			}
			if (delta<0) {
			    num_results = 0;
				return NULL;
			}
		}
	}
    return NULL;
}


Item * Item::findVar(Item * i)
{
  if (i->isVar()) return i;
  else if (i->isOperator()) {
	  Item * t=findVar(i->L);
	  if (t!=NULL) return t;
	  t= findVar(i->R);
	  if (t!=NULL) return t;
  }
  return NULL;
}

unsigned char Item::getOValue()
{
	if (isOperator()) return opr->getValue();
	else return 0;
}

char Item::getVValue()
{
	if (isVar()) return var->getValue();
	else return '\0';
}

int Item::isVar()
{
  if (type==TYPE_VARIABLE) 
	  return (var->getValue());
  else return false;
}

Item::Item(double n)
{
	num = new Number(n);
	type = TYPE_NUMBER;
    next = L = R = NULL;
}

Item * Item::findNum(Item * i)
{
  if (i->isNumber()) return i;
  else if ((i->isOperator())&&(i->isPlusMinos())) {
	  Item * t=findNum(i->L);
	  if (t!=NULL) return t;
	  t= findNum(i->R);
	  if (t!=NULL) return t;
  }
  return NULL;
}
bool Item::isNumIn(Item * i)
{
  if (i->isNumber()) return true;
  else if ((i->isOperator())) {
	  bool tl = isNumIn(i->L);
	  bool tr = isNumIn(i->R);
	  if (tl|tr) return true;else return false;
  }
  return false;
}

Item * Item::getB4Item(Item * i,Item * n)
{
  if (n!=NULL) {
	if (n==i) return NULL;
	if (i->isOperator()) {
		if ((n==i->L)||(n==i->R)) return i;
		else {
			Item * i1 = getB4Item(i->L,n);
			Item * i2 = getB4Item(i->R,n);
			if (i1!=NULL) return i1;else return i2;  //could have two (or more vars) yeah yaah,only gives leftmost var
		}
    }
  }
  return NULL;
}

Item * Item::operate(Item & b,int operation)
{
  Item * temp = NULL;
  if ((this->isNumber())&&(b.isNumber())) {
	      if (operation==MULTIPLY) temp = new Item(getNValue()*b.getNValue());
	      else if (operation==DIVIDE  ) temp = new Item(getNValue()/b.getNValue());
	      else if (operation==PLUS    ) temp = new Item(getNValue()+b.getNValue());
	      else if (operation==MINOS   ) temp = new Item(getNValue()-b.getNValue());
		  return temp;
  }
  if ((operation==MULTIPLY)||(operation==DIVIDE)) {
	Item *lO,*rO;
	if (operation==DIVIDE) {
//	  lO=new Item();
//	  rO=new Item();
	  (lO) = (this->calculate());
	  (rO) = (b.calculate());
//	  (*lO) &= (*this);
//	  (*rO) &= b;
	  bool didCut = cutDivideExpression(lO,rO,lO,rO);
	  Item * t = rO->calculate();
	  if (rO->deleteAll())
		  delete(rO);
	  rO = t;
	       t = lO->calculate();
	  if (lO->deleteAll())
		  delete(lO);
	  lO = t;
	  if ((lO->isNumber())&&(lO->getNValue()==0)) {
		  temp = new Item();
		  (*temp) &= (lO);
		  if (lO->deleteAll())
			  delete(lO);
		  if (rO->deleteAll())
			  delete(rO);
		return temp;
	  }
	  if ((rO->isNumber())&&(rO->getNValue()==1)) {
		  temp = new Item();
		  (*temp) &= (lO);
		  if (lO->deleteAll())
			  delete(lO);
		  if (rO->deleteAll())
			  delete(rO);
  		  return (temp);
	  } 
	  if ((didCut)||(!didCut)) { // ????
 		temp = new Item("/",TYPE_OPERATOR);
		(temp->L) = lO;
		(temp->R) = rO;
		return temp;
	  }
  	  (*this) = (*lO);
	  b = (*rO);
	}
//	else 
	if ((this->isOperator())||(b.isOperator())) {
//		temp = new Item();
		int o_opr=0;
		if (this->isPlusMinos()) {
			o_opr = getOValue();
			if (operation==MULTIPLY) 
			{
				(lO) = ((*this->L) * &b);
				(rO) = ((*this->R) * &b);
			}
			else {  //DIVIDE
				(lO) = ((*this->L) / &b);
				(rO) = ((*this->R) / &b);
			}
		}
		else if  ((b.isPlusMinos())) {
			o_opr = b.getOValue();
			if (operation==MULTIPLY) 
			{
				(lO) = ((*this) * (b.L));
				(rO) = ((*this) * (b.R));
			}
			else {
				(lO) = ((*this) / (b.L));
				(rO) = ((*this) / (b.R));
			}
		}
		else if ((this->isMultDivide())&&(operation!=DIVIDE)) {
			o_opr = 0;
			o_opr = getOValue();
			o_opr = MULTIPLY;
			Item *fnum = findNum(this->L);
			if (fnum!=NULL) {
				if (operation==MULTIPLY) (lO) = ((*fnum) * &b);
				else if (operation==DIVIDE) (lO) = ((*fnum) / &b);
				(rO) = getB4Item(this,fnum);
				if (rO->L==fnum) rO=(rO->R);else rO=(rO->L);
/*			rO = this->R;
            cpyItem(this,rO);
			delete(rO);
			cpyItem(&b,lO);  // havn't deleted b*/
			}
			else {
				Item *fnum = findNum(this->R);
				if (fnum!=NULL) {
					if (operation==MULTIPLY) (rO) = ((*fnum) * &b);
					if (operation==DIVIDE) (rO) = ((*fnum) / &b);
					lO = getB4Item(this,fnum);
					if (lO->L==fnum) lO=lO->R;else lO=(lO->L);
/*				lO = this->L;
				cpyItem(this,lO);
				delete(lO);
				cpyItem(&b,rO);  // havn't deleted b*/
				}
				else o_opr = 0;
			}
		}
		else if ((b.isMultDivide())&&(operation!=DIVIDE)) {
			o_opr = 0;
			o_opr = b.getOValue();
			o_opr = operation;
			Item *fnum = findNum(b.L);
			if (fnum!=NULL) {
				if (operation==MULTIPLY) (lO) = ((*this) * (fnum));
				if (operation==DIVIDE) (lO) = ((*this) / (fnum));
				(*rO) = b;
				rO = getB4Item(rO,fnum);
				if (rO->L==fnum) rO=(rO->R);else rO=(rO->L);
/*			rO = b.R;
            cpyItem(&b,rO);
			delete(rO);
			cpyItem(this,lO);  // havn't deleted b*/
			}
			else {
				Item *fnum = findNum(b.R);
				if (fnum!=NULL) {
					if (operation==MULTIPLY) (rO) = ((*this) * (fnum));
					if (operation==DIVIDE) (rO) = ((*this) / (fnum));
					(*lO) = b;
					lO = getB4Item(lO,fnum);
					if (lO->L==fnum) lO=(lO->R);else lO=(lO->L);
/*				lO = b.L;
				cpyItem(&b,lO);
				delete(lO);
				cpyItem(this,rO);  // havn't deleted b*/
				}
				else {
					o_opr = 0;
				}
			}
		}
		if ((o_opr==DIVIDE)&&(rO->getNValue()==0)){
			(*temp) = (*rO);
		}
		else switch (o_opr) {
			case (PLUS)	   : (temp) = ((*lO) + (rO));break;
			case (MINOS)   : (temp) = ((*lO) - (rO));break;
			case (MULTIPLY): (temp) = ((*lO) * (rO));break;
			case (DIVIDE)  : (temp) = ((*lO) / (rO));break;
		}
		if (lO->deleteAll())
			delete(lO);
		if (rO->deleteAll())
			delete(rO);
		if (o_opr!=0) return (temp); 
		if (temp->deleteAll())
			delete(temp);
	}
	// nothing to do
	if (this->isNumber()) {
		temp = new Item();
		if ((this->getNValue()==1)&&(operation==MULTIPLY)) {
			*temp &= b;
			return temp;
		}
		if (this->getNValue()==0) {
			*temp &= (*this);
			return temp;
		}
	}
	if (b.isNumber()) {
		if (b.getNValue()==1) {
			*temp &= *this;
			return (temp);
		}
		if ((b.getNValue()==0)&&(operation==MULTIPLY)) {
			*temp &= b;
			return (temp);
		}
	}
	temp = new Item();
	if (operation==MULTIPLY) temp->changeTo("*",TYPE_OPERATOR);
	else if (operation==DIVIDE) temp->changeTo("/",TYPE_OPERATOR);
	Item * l = new Item(),*r = new Item();
	(*l) &= (*this);
	(*r) &= (b);
	temp->setLeaves(l,r);
	return (temp);
  }
  if ((operation==PLUS)||(operation==MINOS)) 
  {
	  operateExpressions(this,&b,this,&b,operation);
	  temp = new Item();
  	  Item * tmp = operateNumbers(this,&b,this,&b,operation);
	  if (tmp==NULL) {
		if ((this->isNumber())&&(this->getNValue()==0)&&(operation==PLUS)) {
			*temp &= b;
			return temp;
		}
		if ((b.isNumber())&&(b.getNValue()==0)) {
			*temp &= *this;
			return (temp);
		}
		if (operation==PLUS) temp->changeTo("+",TYPE_OPERATOR);
		else if (operation==MINOS) temp->changeTo("-",TYPE_OPERATOR);
		Item * l = new Item(),*r = new Item();
		(*l) &= (*this);
		(*r) &= (b);
		temp->setLeaves(l,r);
	  }
	  else (*temp) &= (*tmp);
  	  return (temp);
  }
//  return NULL;
  return temp;
}

Item * Item::findExpression(Item * i)
{
	Item * v =findVar(i);
	if (v==i) return i;
	if (v==NULL) return v;
	int done = false;
	Item * b4v=v,*next;
	do {
	  next = b4v;
	  b4v = getB4Item(i,next);
	  if (b4v==NULL) 
		  done = true;
	  else 
		  if ((b4v->isPlusMinos())&&(b4v->isOperator()))
		    done = true;
	  
	} while (!done);
	if (next->isOperator()) {
		if (next->L->isNumber()) next = next->R;
		else if (next->R->isNumber()) next = next->L;
	}
	return next;
}

bool Item::compareItems(Item * a,Item * b)  //needs to change -- can have diffrent order inside item x*(y*y)==y*(x*y)
{
  if ((a!=NULL)&&(b!=NULL)) {
	if (a->getType()==b->getType()) {
		if (a->isVar()) {
			if (a->getVValue()==b->getVValue()) return true;
		}
		if (a->isNumber()) {
			if (a->getNValue()==b->getNValue()) return true;
		}
		if (a->isOperator()) {
			if (a->getOValue()==b->getOValue()) {
				if ((compareItems(a->L,b->L)&&(compareItems(a->R,b->R)))) return true;
			}
		}
	}
  }
  return false;
}

Item::Item(char v)
{
  var = new Variable(v);
  type = TYPE_VARIABLE;
  next = L = R = NULL;
}

void Item::operateExpressions(Item * aTop,Item *bTop,Item * a, Item *b, int operation)
{
  Item * il = findExpression(a);
  Item * ir = findExpression(b);
  if ((ir!=il)&((*il)==(*ir))) {
	  Item * temp=NULL;
	  Item * b4l = getB4Item(aTop,il);
	  Item * b4r = getB4Item(bTop,ir);
	  Item * inl,*inr;
	  bool dl=false,dr=false;
  	  int b4lo=MULTIPLY,b4ro=MULTIPLY,lopr,ropr;
	  if ((il!=NULL)&&(ir!=NULL)) 
	  {
		  if (b4l==NULL) {
			  inl = new Item((double)1);
			  dl = true;
		  }
		  else {
			  b4lo = b4l->getOValue();
			  if ((b4lo==PLUS)||(b4lo==MINOS)) 	{
				  inl = new Item((double)1);
				  dl = true;
				  b4lo = MULTIPLY;
			  }
			  else inl = (b4l->L==il) ? b4l->R : b4l->L;
		  }
		  if (b4r==NULL) {
			  inr = new Item((double)1);
			  dr = true;
		  }
		  else {
			  b4ro = b4r->getOValue();
			  if ((b4ro==PLUS)||(b4ro==MINOS)) {
				  inr = new Item((double)1);
				  dr = true;
				  b4ro = MULTIPLY;
			  }
			  else inr = (b4r->L==ir) ? b4r->R : b4r->L;
		  }
        lopr = findItemOperator(aTop,il,PLUS);
		if (lopr==MINOS) (*inl) *= ((double)-1);
        ropr = findItemOperator(bTop,ir,PLUS);
		if (ropr==MINOS) (*inr) *= ((double)-1);
		Item * newItem;// = new Item();
		if ((b4lo==DIVIDE)||(b4ro==DIVIDE)) {
			if (b4r->R==ir) {  //reverse order for divide operation
				Item * tir = ir;
				ir = inr;
				inr = tir;
			}
			if (b4l->R==il) {
				Item * til = il;
				il = inl;
				inl = til;
			}
			if ((b4lo==DIVIDE)&&(b4ro==DIVIDE)) {
				if (operation==PLUS) (newItem) = *((*((*inr)*(il))+((*inl)*(ir))))/((*inr)*(inl)) ;			//here is the operation!!!
				else if (operation==MINOS) (newItem) =  *(*((*inr)*(il))-((*inl)*(ir)))/((*inr)*(inl));			//here is the operation!!!
			}
			else if ((b4lo==DIVIDE)) {
				if (operation==PLUS) (newItem) = (*(((*il)+ (*((*inl)*(inr)))*(ir) ))/(inl));
				else if (operation==MINOS) (newItem) =  *((*il)-(*((*inl)*(inr)))*(ir))/(inl);			//here is the operation!!!
			}
			else if ((b4ro==DIVIDE)) {

				if (operation==PLUS) (newItem) = (*((*((*((*inl)*inr))*il))+ir))/inr;
				else if (operation==MINOS) newItem = (*((*((*((*inl)*(inr)))*il))-ir))/inr;
			}
		}
		else {
			if (operation==PLUS) (newItem) = (*inl) + (*inr);			//here is the operation!!!
			else if (operation==MINOS) (newItem) = (*inl) - (*inr);			//here is the operation!!!
		}
		Item V;
		V&=ir;
		il->changeTo((double)0);
		ir->changeTo((double)0);
		b4r = getB4Item(aTop,il);
		b4l = getB4Item(bTop,ir);
		if (b4r!=NULL)
			if (b4r->getOValue()==DIVIDE)
				b4r->changeTo("*",TYPE_OPERATOR);
		if (b4l!=NULL)
			if (b4l->getOValue()==DIVIDE)
				b4l->changeTo("*",TYPE_OPERATOR);
		Item * oldAtop = new Item();
		(*oldAtop) = (*aTop);  // doesn't new all branch just top
		Item * newAtop = new Item("+",TYPE_OPERATOR);
		if ((b4lo==DIVIDE)||(b4ro==DIVIDE)) {
			newAtop->L = newItem;
			newAtop->R = oldAtop;
		}
		else {
			Item * newVtop = new Item("*",TYPE_OPERATOR);
			newAtop->L = newVtop;
			newAtop->R = oldAtop;
			Item * v = new Item();
			(*v)  &= (V);
			newVtop->L = newItem;
			newVtop->R = v;
		}
		aTop->deleteThis();
		(*aTop) = (*newAtop);
		newAtop->deleteThis();
    	delete(newAtop);
		V.deleteAll();
		if (dl) 
			if (inl->deleteAll())
				delete(inl);
		if (dr) 
			if (inr->deleteAll())
				delete(inr);
	  }
  }
  if (a->isPlusMinos()) {
	operateExpressions(a,b,a->L,b,operation);
	operateExpressions(a,b,a->R,b,operation);
  }
  if (b->isPlusMinos()) {
	operateExpressions(a,b,a,b->L,operation);
	operateExpressions(a,b,a,b->R,operation);
  }
}

bool Item::isMultDivide()
{
	if ((getOValue()==MULTIPLY)||(getOValue()==DIVIDE)) return true;else return false;
}

bool Item::isPlusMinos()
{
	if ((getOValue()==PLUS)||(getOValue()==MINOS)) return true;else return false;
}

int Item::findItemOperator(Item * i, Item *n,int current_opr)  //this will find n in i & return the operation relative else false
{
  if (n==i) return current_opr; //true here
  if (i->isOperator()) {
    int j;
	j=(findItemOperator(i->L,n,current_opr));
    if (j) return j;  //no change for b4 operator
	else if (j=(findItemOperator(i->R,n,current_opr))) {
		if (i->getOValue()==MINOS) {
			if (j==PLUS) return MINOS;
			else if (j==MINOS) return PLUS;
		}
		else if (i->getOValue()==PLUS) {
			return j;
		}
		return j; // (*) || (/)
	}
  }
  return false;
}

void Item::changeTo(char * s, int i)
{
  if (type==TYPE_OPERATOR) delete(opr);		
  else if (type==TYPE_NUMBER) delete(num);		
  else if (type==TYPE_VARIABLE) delete(var);		
  if (i==TYPE_OPERATOR)  opr = new Operator(s);
  if (i==TYPE_NUMBER) {
	deleteAll();
    char * endptr;
    num = new Number(strtod(s,&endptr));
    L = R = NULL;
  }
  if (i==TYPE_VARIABLE) {
	  deleteAll();
	  var = new Variable(s[0]);
      L = R = NULL;
  }
  type = i;
}

void Item::operator =(Item b)
{
  this->deleteThis();
  makeEqual(&b,0);
}
void Item::operator |=(Item b)
{
	this->deleteAll();
	makeEqual(&b,1);
}
void Item::operator &=(Item b)
{
	this->deleteAll();
	makeEqual(&b,2);
}
void Item::operator &=(Item *b)
{
	this->deleteAll();
	makeEqual(b,2);
}
void Item :: makeEqual(Item * b,int tp) 
{
	type = b->getType();
	if (tp==1) {
		if (b->isOperator()) {
			L = b->L;
			R = b->R;
		}
		num = b->num;
	}
	else if (b->isOperator()) 
	{
		opr = new Operator(b->getOValue());
		if (tp==0) 
		{
		  L = b->L; // no recurse
		  R = b->R;
		}
		else if (tp==2) {
			L = new Item();
			(*L) &= *(b->L);
			R = new Item();
			(*R) &= *(b->R);
		}
		next = NULL;
	}
	else if (b->isNumber()) {
		num = new Number(b->getNValue());
		L = R = next = NULL;
	}
	else if (b->isVar()) {
		var = new Variable(b->getVValue());
		L = R = next = NULL;
	}
}

Item * Item::operateNumbers(Item * aTop, Item * bTop, Item *a, Item *b, int operation) 
{
	Item * temp = NULL;
	  Item * il  = findNum(a);
	  Item * b4l = getB4Item(aTop,il);
	  Item * ir  = findNum(b);
	  Item * b4r = getB4Item(bTop,ir),*inr,*inl;
	  if ((il!=NULL)&&(ir!=NULL)) 
	  {
  	    int lopr,ropr;
        lopr = findItemOperator(aTop,il,PLUS);
	    if (lopr==MINOS) (*il) *= ((double)-1);
        ropr = findItemOperator(bTop,ir,PLUS);
	    if (ropr==MINOS) (*ir) *= ((double)-1);
		double n_num;
		if (operation==MULTIPLY) n_num = il->getNValue()*ir->getNValue();
		else if (operation==DIVIDE) n_num = il->getNValue()/ir->getNValue();
		else if (operation==PLUS) n_num = il->getNValue()+ir->getNValue();
/*?+?*/ else if (operation==MINOS) n_num = il->getNValue()-ir->getNValue();
		if (lopr==MINOS) n_num*=-1;
		il->changeTo(n_num);
		if (b4r==NULL) {
		  temp = aTop;
		  ir->changeTo((double)0);
		}
	   	else if (b4l==NULL) 
		{
		  ir->changeTo((double)0);
		  temp = NULL;
		}
		else {
		    inl = (b4l->L==il) ? b4l->R : b4l->L;
		    inr = (b4r->L==ir) ? b4r->R : b4r->L;
			if ((b4r->getOValue()==MINOS)&&(b4r->R==inr)) (*inr)*=((double)-1);
			b4r->deleteThis();
			(*b4r) = (*inr);
			temp = NULL;
		}
	  }
	  if ((temp!=NULL)&&(temp->isOperator())) {
		  aTop = a = temp->L;
		  bTop = b = temp->R;  
		  operation = temp->getOValue();
	  }
	  if (a->isPlusMinos()) {
		  temp = operateNumbers(aTop,bTop,a->L,b,operation);
		  if ((temp!=NULL)&&(temp->isOperator())) {
		    aTop = a = temp->L;
 		    bTop = b = temp->R;
  		    operation = temp->getOValue();
		  }
		  temp = operateNumbers(aTop,bTop,a->R,b,operation);
		  if ((temp!=NULL)&&(temp->isOperator())) {
		    aTop = a = temp->L;
 		    bTop = b = temp->R;
		    operation = temp->getOValue();
		  }
	  }
	  if (b->isPlusMinos()) {
		  temp = operateNumbers(aTop,bTop,a,b->L,operation);
		  if ((temp!=NULL)&&(temp->isOperator())) {
		    aTop = a = temp->L;
 		    bTop = b = temp->R;
		  }
		  temp = operateNumbers(aTop,bTop,a,b->R,operation);
	  }
	  return (temp);
}

bool Item::cutDivideExpression(Item *aTop, Item *bTop, Item *a, Item *b)
{
  bool rvl = false;
  Item * il, * ir;
  il = getExpression(a);
  ir = getExpression(b);
  if ((*il)==(*ir)) {
	il->changeTo((double)1);
	ir->changeTo((double)1);
	rvl = true;
  }
  else if ((il->isNumber())&&(ir->isNumber())) {
	  double n_num = il->getNValue() / ir->getNValue();
	  il->changeTo(n_num);
	  ir->changeTo((double)1);
	  rvl = true;
  }
  if (a->isMultDivide()) {
	  if (cutDivideExpression(aTop,bTop,a->L,b)) rvl=true;
	  if (cutDivideExpression(aTop,bTop,a->R,b)) rvl=true;
  }
  if (b->isMultDivide()) {
	  if (cutDivideExpression(aTop,bTop,a,b->L)) rvl=true;
	  if (cutDivideExpression(aTop,bTop,a,b->R)) rvl=true;
  }
  return rvl;
}

Item * Item::getExpression(Item * i)
{
  if ((!i->isOperator())||(i->isPlusMinos())) return i;
  else {
     if (i->getOValue()==MULTIPLY) return (getExpression(i->L));
	 else return NULL;
  }
}

void Item::changeToVariable(char variable)
{
  deleteAll();
  var = new Variable(variable);
  L = R = NULL;
  type = TYPE_VARIABLE;
}
void Item::changeTo(double n_num)
{
  deleteAll();
  num = new Number(n_num);
  L = R = NULL;
  type = TYPE_NUMBER;
}

Item * Item::findSquare(Item * i)
{
	if (i->isOperator()) {
		if (i->getOValue()==MULTIPLY) {
			Item * Vl = findVar(i->L),*Vr = findVar(i->R);
			if ((Vl!=NULL)&&(Vr!=NULL))
				if (Vl->getOValue()==Vr->getOValue()) return i;
		}
		else  {
			Item * r = findSquare(i->L);
			if (r!=NULL) return r;
			r = findSquare(i->R);
			if (r!=NULL) return r;
		}
	}
	return NULL;
}

Item * Item::findVarNotSquare(Item * i)
{
	if (i->isVar()) return i;
	if (i->isOperator()) {
		if (i->isMultDivide())
			if (findSquare(i)==NULL) {
				if (findVar(i)!=NULL) return findVar(i);
			}
			else return NULL;
		Item * r = findVarNotSquare(i->L);
		if (r!=NULL) return r;
		r = findVarNotSquare(i->R);
		if (r!=NULL) return r;
	}
	return NULL;
}

bool Item::isMultOK(Item * a, Item * b)
{
    bool numA = isNumIn(a);
    bool numB = isNumIn(b);
//  bool varA = (findVar(a)==NULL) ? false : true;
//  bool varB = (findVar(b)==NULL) ? false : true;
	if (a->isPlusMinos()) return true;
	if (b->isPlusMinos()) return true;
    if ((numA)&&(!numB)) return false;
    else if ((!numA)&&(numB)) return false;
	else return true;
}

void Item::findAllVars(Item & VResult,Item&otherVars)
{
  bool Variables[255];
  bool f1st = true;
  Item * new_var,*old_var;
  old_var=&otherVars;
  for (int i=0;i<255;i++) Variables[i] = false;
  this->findAllVars(Variables);
  for (    i=0;i<255;i++) {
	  if ((Variables[i])&&(i!=VResult.getVValue())) {
		  new_var = new Item((char)i);
		  if (f1st) {
			  (*old_var) = (*new_var);
			  f1st = false;
		  }
		  else {
			  old_var->setNext(new_var);
			  old_var = new_var;
		  }
	  }
  }
}

void Item::findAllVars(bool * Variables)
{
  if (this->isVar())
	  Variables[this->getVValue()] = true;
  else if (this->isOperator()) {
	  this->L->findAllVars(Variables);
	  this->R->findAllVars(Variables);
  }
}

void Item::changeVar(char var, Item & nV)
{
  if ((this->isVar())&&(this->getVValue()==var))
	  (*this)&=nV;
  else if (this->isOperator()) {
	  this->L->changeVar(var,nV);
	  this->R->changeVar(var,nV);
  }
}

#define DELETED 0xdddddddd
int Item::deleteAll()
{
	unsigned int l = (unsigned int ) L;
	unsigned int r = (unsigned int ) R;
	unsigned int NEXT = (unsigned int ) next;
	unsigned int OPR = (unsigned int ) opr;
	if ((this->L!=NULL)&&(l!=DELETED)) {
		if (L->deleteAll())
			delete(L);
		L = NULL;
	}
	if ((this->R!=NULL)&&(r!=DELETED)){
		if (R->deleteAll())
			delete(R);
		R = NULL;
	}
	if ((this->opr!=NULL)&&(OPR!=DELETED)) delete(opr);
	opr = NULL;
/*	if ((this->next!=NULL)&&(NEXT!=DELETED)) {
		if (next->deleteAll())
			delete(next);
		next = NULL;
	}*/
	if (l==DELETED) return false; else return true;
}

bool Item::deleteThis()
{
	unsigned int OPR = (unsigned int ) opr;
	if ((this->opr!=NULL)&&(OPR!=DELETED)) {
		delete(opr);
		opr = NULL;
		return true;
	}
	opr = NULL;
	return false;
}
