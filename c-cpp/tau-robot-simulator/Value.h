/****************************************************************
 * Value.h: interface for the Value class.                      *
 * a class handling a value in the RobSim language              *
 ****************************************************************/

#if !defined(_VALUE_H)
#define _VALUE_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//value
#include "Expression.h"
#include "Statement.h"  
#include "robsdefs.h"  
#include <string>  



class Expression;

class Value : public Expression 
{

protected:

    bool isNumber; // indicator for a number 
	bool isLocal; // indicator for a local variable
	bool isString; // indicator for a string
	float value; // the number or variable map code
	string str; // the string (if a string)

public:

    Value();
	Value(float v,bool lcl,bool num);
	Value(string str);
	virtual ~Value();

    // data givers
	bool getIsString();
	string getString();
	float getValue();

	// run code
	float execute(float lVars[],float* gVars[]);
};

#endif // !defined(_VALUE_H)
