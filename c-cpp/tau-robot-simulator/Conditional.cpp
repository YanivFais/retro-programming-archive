/*******************************************************************
 * Conditional.cpp: implementation of the Conditional class.       *
 *  a class for statement of type conditional.                     *
 * i.e : if $x>0 ... endif, while $x!=0 ... endwhile               *
 *******************************************************************/
#include "Conditional.h"
#include "robsdefs.h"  
#include "stdio.h"

/************************** PUBLIC  ********************************/

////////////////////////////////////////////////////////////////////
// Construction/Destruction
////////////////////////////////////////////////////////////////////


/* construct with data                                             *
 * arguments : exp - the condition to check (i.e:$x>0)             *
 *            sl - the statements to do if exp is true             *
 *            nxt - the statements to do if exp is false           *
 *           str - the statement string                            *
 * return : nothing                                                */
Conditional::Conditional(Expression* exp,Statement * sl,
						 Statement * nxt,string * str)
						 :Statement(str)
{
	cond = exp;
	statement = sl;
	elseStatement = nxt;
    type = CONDITIONAL_STATEMENT;
}

// destructor
Conditional::~Conditional()
{
	delete cond;
	cond = NULL;
}

/* exectute this statement in the environment                       *
 * arguments: lVars  - the local variables of the environment       *
 *			  gVars  - global variables of the environment          *
 *            result - set to execution result type                 *
 * return : NULL since operation is done                            */
Statement * Conditional::execute(float lVars[], float* gVars[],int&result)
{
  result = 0;
  if (cond->execute(lVars,gVars)) 
	  next = statement; // set next executed statement to ...
  else
	  next = elseStatement;
  return NULL;
}

/* setWhile - special for building while as cond - changes values   *
 * arguments : t - the internal statements                          *
 *             cond - the while if statement                        *
 * return : void                                                    */
void Conditional::setWhile(Statement *t, Statement *cond)
{
  elseStatement = cond;
  statement = t;
}

