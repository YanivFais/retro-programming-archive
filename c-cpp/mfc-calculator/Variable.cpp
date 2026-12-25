// Variable.cpp: implementation of the Variable class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Calc.h"
#include "Variable.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Variable::Variable()
{

}

Variable::~Variable()
{

}

Variable::Variable(char v)
{
  value = v;
}

char Variable::getValue()
{
	return value;
}

int Variable::isVar(char v)
{
  if ((v=='X')||(v=='Y')||(v=='Z')) return 1;else return 0;
}

void Variable::operator = (Variable b)
{
    value = b.getValue();
}
