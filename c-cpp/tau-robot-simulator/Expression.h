/********************************************************************
 * Expression.h: interface for the Expression class.                *
 * a class dealing with an expression ( virtual & abstract)         *
 ********************************************************************/

#if !defined(_EXPRESSION_H)
#define _EXPRESSION_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "robsdefs.h"

class Expression  // PURE VIRTUAL
{
public:

	Expression();
	virtual ~Expression();

	// execute the expression in an environment - pure virtual
	virtual float execute(float lVars[],float* gVars[])=NULL; 
};

#endif // !defined(_EXPRESSION_H)
