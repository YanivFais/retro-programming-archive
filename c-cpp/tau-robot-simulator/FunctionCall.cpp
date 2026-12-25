 /**********************************************************************
 * FunctionCall.cpp: implementation of the FunctionCall class.        * 
 * a class dealing with a statement of a function call                *   
 * i.e : my_func(),shot()                                             *
 **********************************************************************/

#include "FunctionCall.h"
#include "Event.h"
#include "Value.h"
#include "robsdefs.h"
#include "Statement.h"  
#include "Expression.h"  
#include "RSException.h"  

#include <stdio.h>
#include <string>

/************************** PUBLIC ***********************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* construct with data                                                *
 * arguments:func - the number of the routine                         *
 *           arg1 - function argument #1                              *
 *           arg2 - function argument #1                              *
 *           userFuncs - a user or non-user routine call              *
 *           str - string holding original text line                  *
 * return: nothing                                                    */
FunctionCall::FunctionCall(int func,Value* arg1,Value* arg2,
						   bool userFuncs,string * str):Statement(str)
{
  functionNumber = func;
  argument1 = arg1;
  argument2 = arg2;
  user = userFuncs;
  type = FUNCTION_CALL_STATEMENT;
}

// destructor
FunctionCall::~FunctionCall()
{
	if (argument1)
		delete argument1;
	if (argument2)
		delete argument2;
}

// return: the function number in the environment
int FunctionCall::getFunction()
{
  return functionNumber;
}

// return:the arguments of the function call
Value * FunctionCall::getArgument(int i)
{
	return (i==1) ? argument1 : argument2 ;
}







/* exectute this statement in an environment                           *  
 * arguments: lVars  - the local variables of the environment          *
 *			  gVars  - global variables of the environment             *
 *            result  - set to result of statement execution           *
 * return : a pointer to a statement if handled is false               */
Statement * FunctionCall::execute(float lVars[],float* gVars[],int&Result)
{
	Result = 0;
	if (user)  // user function - don't do anything
		Result = USER_FUNCTION;
	else 
	{ // internal function -- return function with evaluted 
		bool firstIsPointer = (functionNumber<0) 
			? true : false; // if register command then evaluate as pointer

		FunctionCall * unhandledFunctionCall = 	
			new FunctionCall(functionNumber,
			evaluatedArgument(1,lVars,gVars,firstIsPointer),
			evaluatedArgument(2,lVars,gVars,false),user,0);

        RSMallocAssert((void*)unhandledFunctionCall);
		return unhandledFunctionCall;
		// internal functions statemnts
	}
	return this;
}

/************************** PRIVATE ***********************************/

/* evaluatedArguments -calculate the arguments in an environment      *
 * arguments:arg - arguments number                                   *
 *          lVars - environment's local variables                     *
 *          gVars - environment's global variables                    *
 *          IsPointer - indicator not to calculate 1st arg..          *
 * return : the evaluated argument                                    */
Value * FunctionCall::evaluatedArgument(int arg,float lVars[],float* gVars[]
						 ,bool isPointer)
{
  	    Value * evaltValue = NULL;
		Value * argument = getArgument(arg);
		if (argument) 
		{
		  if (argument->getIsString())
			  evaltValue = new Value(argument->getString());
		  
		  else 
		  {
			  float f;
			  if (!isPointer)  
			  {
				  f = argument->execute(lVars,gVars);
			      evaltValue = new Value(f,true,true);
			  }
			  else evaltValue = new Value(argument->getValue(),true,false);
		  }
          RSMallocAssert((void*)evaltValue);
		}
		return evaltValue;
}
