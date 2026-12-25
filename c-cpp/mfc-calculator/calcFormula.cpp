// calcFormula.cpp: implementation of the calcFormula class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Calc.h"
#include "calcFormula.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
#ifdef _DEBUG
 
void calcFormula::Dump(CDumpContext& dc) const
{
	dc << fulldata << "= " << lists;
}

#endif
calcFormula::calcFormula()
{
  result_type = 0;
}

calcFormula::~calcFormula()
{

}

calcFormula::calcFormula(char * input) 
{
  result_type = 0;
  fulldata = input;
}
  
char * calcFormula::createList(int Nl,char * data)
{
  linkedList this_list;// = new linkedList();
  Operator testOpr;
  Variable testVar;
  unsigned int i = 0,prev = TYPE_OPERATOR;
  int sign = 1;
  bool j,num_start=true;
  char *opr;
  CString s;
  result_type = 0;
  while (i<=strlen(data)) 
  {
	j = false;
	if (data[i]=='=') {
		if (sign==1) {
			this_list.addItem("-",TYPE_OPERATOR);
			this_list.addItem("(",TYPE_OPERATOR);
			sign=-1;
			result_type = 1;
			num_start = true;
			j = true;
			i++;
			prev = TYPE_OPERATOR;
		}
		else return (&data[i-1]);
	}
	if ((isdigit(data[i]))||(((data[i]=='-')||(data[i]=='+'))&&(num_start)))
	{
		if ((num_start)&&((data[i]=='-')||(data[i]=='+'))) {
			s+=((char)data[i++]);
		}
		while ((i<strlen(data))&&(isdigit(data[i]))||(data[i]=='.')||(data[i]=='E')||((data[i]=='-')&&(data[i-1]=='E'))||((data[i]=='+')&&(data[i-1]=='E'))) {
		  s+=((char)data[i++]);
		}
		if ((prev==TYPE_VARIABLE)||(prev==-TYPE_OPERATOR))
			this_list.addItem("*",TYPE_OPERATOR);
		this_list.addItem(s.GetBuffer(10),TYPE_NUMBER);
		prev = TYPE_NUMBER;
		s.Delete(0,s.GetLength());
		j = true;
		num_start = false;
    }
    opr=testOpr.isOperator(&data[i]);
    if (opr!=NULL) {
  		if ((prev!=TYPE_OPERATOR)&&(opr==B_LEFT_SIGN))
			this_list.addItem("*",TYPE_OPERATOR);
		this_list.addItem(opr,TYPE_OPERATOR);
		prev = ((opr==B_RIGHT_SIGN)) ? -TYPE_OPERATOR : TYPE_OPERATOR;
		i+=strlen(opr);
   		j = true;
		num_start = true;
	}
	if (testVar.isVar(data[i])) 
	{
	    if ((i<strlen(data))&&(testVar.isVar(data[i])))
		  s+=((char)data[i++]);
		if ((prev==TYPE_VARIABLE)||(prev==TYPE_NUMBER)||(prev==-TYPE_OPERATOR))
			this_list.addItem("*",TYPE_OPERATOR);
	    this_list.addItem(s.GetBuffer(10),TYPE_VARIABLE);
		prev = TYPE_VARIABLE;
	    s.Delete(0,s.GetLength());
		j = true;
		num_start = false;
	}
	if (!j) i++;
  } 
  if (sign<0) this_list.addItem(")",TYPE_OPERATOR);
  lists.Add(&this_list);
  return NULL;
}

CString calcFormula :: calculate() {
	int n = 0;
	bool done = false;
	CString tmp;
	CString rvl;
	char * dt = fulldata;
	while (!done) {
		int i =0;
		while (((dt[i])!='\0')&&((dt[i])!='\n')) i++;
		if (dt[i]=='\0') done = true;
		dt[i]=NULL;
		if (dt[0]!='\0') {
			char * ok_not = createList(n,dt);
			if (!done) dt[i]='\n';
			if (ok_not==NULL) {
				lists[n]->sort();
				lists[n]->createTree();
				lists[n]->calculate(result_type);
				if (!done) dt+=(i+1);
			}
			else tmp.Format("%s",ok_not);
			n++;
		}
	}
	if (n>1) {
		int i = 0 ;
		while (i<n) {
			int b=0;
			while (b<n) {
				if (b!=i) {
					if (lists[i]->getVResultValue()==lists[b]->getVResultValue()) {
						int aM,bM;
						aM = lists[i]->getResultsLength();
						bM = lists[b]->getResultsLength();
						for (int aa=0;aa<aM;aa++)
							for (int bb=0;bb<bM;bb++) {
								linkedList * new_one = new linkedList();
								new_one->createEqual(lists[i]->getResult(aa),lists[b]->getResult(bb));
								new_one->calculate(1); // don't know
								lists.Add(new_one);
							}
						i = 0; // doing it all back
						b = 0;
						continue;
					}
					char Vc=lists[i]->getOtherVarsValue(0);
					int j=0;
					while (Vc!='\0') {
						if (Vc==lists[b]->getVResultValue()) {
							int aM,bM;
							aM = lists[i]->getResultsLength();
							bM = lists[b]->getResultsLength();
//							for (int aa=0;aa<aM;aa++)
								for (int bb=0;bb<bM;bb++) {
									linkedList * new_one = new linkedList();
									(*new_one) &= (*lists[i]);
								    new_one->changeVar(Vc,(*lists[b]->getResult(bb)));	
									new_one->calculate(1); // don't know
									CString new_as;
									new_as.Format("%c=%s,",Vc,(*lists[b]->getResult(bb)).getResultString());
									new_one->AddAssignment(new_as);
									lists.Add(new_one);
								}
						}
						j++;
						Vc = lists[i]->getOtherVarsValue(j);
					}
				}
				b++;
			}
			i++;
		}
	}
	for (int i=0;i<lists.getLength();i++) {
		tmp.Format("%s",lists[i]->getResultString());
		(rvl) = (rvl) + (tmp); 
		(rvl) = (rvl) + "\r\n";
	}
	//release memory
	lists.deleteAll();
	return rvl;
}


void calcFormula::setData(char * data)
{
  fulldata = data;
}
