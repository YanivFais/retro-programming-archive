/********************************************************************
 * Assignment.h: interface for the Assignment class.                *
 * this class deals with robots statement of type assignment        *
 *  i.e : $x = $y , $ x = $y + $z                                   *
 ********************************************************************/

#if !defined(_ASSIGNMENT_H)
#define _ASSIGNMENT_H



#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000



#include "Statement.h"
#include "Expression.h"
#include <string>






class Assignment : public Statement  
{
   unsigned varCode;                 // variable number to assign to
   bool local;             // local variable (true) or global (false)
   Expression * value;     // expression to calculate and to assign to ..

public:

    Assignment(int v,bool lcl,Expression * exp,string * str);
	virtual ~Assignment(); 

	// data givers
	float getValue();   
	int getVarCode();       

	// runnable 
    Statement * execute(float lVars[],float* gVars[],int&result);

};

#endif // !defined(_ASSIGNMENT_H)
