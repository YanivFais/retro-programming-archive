/********************************************************************
 * Assignment.cpp: implementation of the Assignment class.          *
 *  this class deals with robots statement of type assignment       *
 *  i.e : $x = $y , $ x = $y + $z                                   *
 ********************************************************************/

#include "Assignment.h"
#include "Value.h"
#include "robsdefs.h"
#include <string>

/************************** PUBLIC  ********************************/
/////////////////////////////////////////////////////////////////////
// Construction/Destruction
/////////////////////////////////////////////////////////////////////

/* construct with assignment data                                   *
 * arguments:v - variable number to assign to                       *
 *			 lcl - local variable=true,global=false,                *
 *			 exp - pointer to expression to be recalculated when    *
 *                 needed and assigned to the variable              *
 *           str - the statement string                             *
 * return:nothing                                                   */
Assignment::Assignment(int v,bool lcl,Expression * exp,string * str)
           :Statement(str)
{
	varCode = (unsigned)v;
	local = lcl;
	value = exp;
    type = ASSIGNMENT_STATEMENT;
}

// destructor - 
Assignment::~Assignment()
{
  delete value;
}

/* exectute this statement in an environment                        *
 * arguments: lVars  - the local variables of the environment       *
 *			  gVars  - global variables of the environment          *
 *            result - set to execution result type                 *
 * return : NULL  since operation done                              */
Statement * Assignment::execute(float lVars[],float* gVars[],int&Result)
{
	Result = 0;
    float f = value->execute(lVars,gVars);
	if (local)
		lVars[varCode]=f; // assign
	else 
		*gVars[varCode]=f; // assign
	return NULL;
}

// return : the variable number to assign to in this assignment 
int Assignment::getVarCode()
{
  return varCode;
}

// return the value to assign to the variable
// DANGER! to be used only when clear value is an oridanary value type...
float Assignment::getValue()  /// take care  !!!
{
  return ((Value*)value)->getValue();
}
