/********************************************************************
 * Conditional.h: interface for the Conditional class.              *
 *  a class for statement of type conditional.                      *
 * i.e : if $x>0 ... endif, while $x!=0 ... endwhile                *
 ********************************************************************/

#if !defined(_CONDITIONAL_H)
#define _CONDITIONAL_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include "robsdefs.h"
#include "Statement.h"
#include "Expression.h"

class Conditional : public Statement  
{

  Expression  * cond;          // condition to be checked
  Statement * statement;  // statements to do if cond is true
  Statement * elseStatement; // statements to do if cond is false

public:
	Conditional(Expression* exp,Statement * sl,Statement * nxt,string * str);
	virtual ~Conditional();

	// special to construct "while" as "if"
	void setWhile(Statement * t,Statement * cond);

	// run code
	Statement * execute(float lVars[],float* gVars[],int&result);
};

#endif // !defined(_CONDITIONAL_H)
