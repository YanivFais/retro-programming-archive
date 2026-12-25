// Operator.cpp: implementation of the Operator class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Calc.h"
#include "Operator.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Operator::Operator()
{
  ovalue = 0;
}

Operator::~Operator()
{

}

Operator :: Operator(unsigned char cv) {
  ovalue = cv;
}
Operator :: Operator(char *cvalue) {
  int found = 0,i=0;
  while ((!found)&&(i<NUM_SIGNS)) {
	char * C = Signs[i];
	if (strcmp(cvalue,C)==0) found = 1;
	i++;
  }
  ovalue = --i;
}


char * Operator::isOperator(char * c)
{
	int found = 0,i=0;
	char * f;
	while ((!found)&&(i<NUM_SIGNS)) {
		if ((f=strstr(c,Signs[i]))!=NULL) 
			if (f==c) found = 1; 
		i++;
	}
	if (found) return Signs[--i];
	else return NULL;
}

int Operator::getValue()
{
  return ovalue;
}

