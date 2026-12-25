/*******************************************************************
 * Statement.cpp: implementation of the Statement class.           *
 * a class handling a general statement in user code (virtual)     *
 *******************************************************************/
#include "Statement.h"
#include "robsdefs.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// construct with data - string
Statement::Statement(string * s)
{
  type = 0;
  str = s;
  next = NULL;
}

//destructor
#include <stdio.h>
Statement::~Statement()
{
	if (str) {
	  delete str;
      str = NULL;
	}
    next = NULL;
}

/* exectute this statement in an environment (virtual here)        *
 * arguments: lVars  - the local variables of the environment      *
 *			  gVars  - global variables of the environment         *
 *            result - set to result type of statement             * 
 * return : a pointer to a statement if handled is false           */
/*Statement * Statement::execute(float lVars[],float* gVars[],
							   int priority,bool&handled)
{
}  PURE VIRTUAL */


