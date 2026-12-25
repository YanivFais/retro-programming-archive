/********************************************************************
 * FunctionCall.h: interface for the FunctionCall class.            *
 * a class dealing with a statement of a function call              *
 * i.e : my_func(),shot(2)                                          *
 ********************************************************************/

#if !defined(_FUNCTIONCALL_H)
#define _FUNCTIONCALL_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include "Statement.h"
#include "Expression.h"
#include "Value.h"
#include "robsdefs.h"

class FunctionCall : public Statement  
{
	int functionNumber; // the routine number in the environment
	Value * argument1,* argument2; // the function arguments
	bool user; // user or non-user indicator

	Value * evaluatedArgument(int i,float lVars[],float* gVars[],
		bool isPointer);

public:
	FunctionCall(int func,Value* arg1,Value* arg2,bool userFuncs,
		string * str);
	virtual ~FunctionCall();

	// data givers
	Value * getArgument(int i);
	int getFunction(); 

    // run code
	Statement * execute(float lVars[],float* gVars[],int&result);
};

#endif // !defined(_FUNCTIONCALL_H)
