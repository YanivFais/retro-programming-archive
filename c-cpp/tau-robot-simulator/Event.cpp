/*************************************************************************
 * Event.cpp: implementation of the Event class.                         *
 * a class dealing with a routine call while being executed              *
 *************************************************************************/

#include "Event.h"
#include "robsdefs.h"
#include "RSException.h"

/************************** PUBLIC **************************************/
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* construct with data                                                   *
 * arguments: routine - the routine of the event                         *
 *            priorityVar - the event's priority                         *
 *            Return - indicator for event returning value               *
 * return : nothing                                                      */
Event::Event(Routine * routine,float priorityVar,bool Return)
{
	statements = routine->top();
	priority = priorityVar;
    cursor = statements;
	setBack = Return;
	lVars = (float *) malloc ((routine->locals()+1)*sizeof(float));
	RSMallocAssert((void*)lVars);
}

//destructor
Event::~Event()
{
	free(lVars);
}

/* execute - do one statement in the environment given                   *
 * arguments:gVars - global variables of the robot                       *
 *           internalStatemet - a pointer to be set to the statement if  *
 *                               didn't handle                           *
 * return : 0 if event is over,  USER otherwise                          */
int Event::execute(float* gVars[],Statement**internalStatement)
{
  if (!cursor)
	  return 0;
  int result=0;
  *internalStatement = cursor->execute(lVars,gVars,result); // action
  cursor = (Statement*)cursor->getNext();  // advance program counter
  return result;
}

//setResult - set the $result variable to "value"
void Event::setResult(float value)
{
  lVars[0]=value; // since $Result is mapped to 0 always !
}

//debug - return the current statement text
const char * Event::debug()
{
	return (cursor) ? cursor->debug()->c_str() : NULL;
}

//isDead - return true if this event is over
bool Event::isDead()
{
  return (!cursor);
}