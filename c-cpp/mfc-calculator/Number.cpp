// Number.cpp: implementation of the Number class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Calc.h"
#include "Number.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Number::Number()
{
  value = 0;
}

Number::~Number()
{

}
Number::Number(double d) 
{ 
	value = d; 
}
double Number::getValue() 
{ 
	return value; 
}


void Number::operator *=(double b)
{
  value*=b;
}
