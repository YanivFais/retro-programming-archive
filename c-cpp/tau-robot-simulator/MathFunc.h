/***********************************************************
 * MathFunc.h: interface for the MathFunc class.           *
 * a class dealing with math function                      *
 * i.e : sqrt(2), sin(30)                                  * 
 ***********************************************************/

#if !defined(_MathFunc_H)
#define _MathFunc_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Value.h"
#include "Expression.h"
#include  "Statement.h"
#include "robsdefs.h"


class MathFunc : public Expression 
{
	Value *value1,*value2;  // arguments of the function call
	int functionType;  // the identification of the function

public:

    MathFunc(int ,Value * ,Value* );
	virtual ~MathFunc();

	// run code
    float execute(float lVars[], float* gVars[]);
};

#endif // !defined(_MathFunc_H)
