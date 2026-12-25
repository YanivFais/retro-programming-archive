/*****************************************************************************
 * CPU.cpp: implementation of the CPU class.                                 *
 * a  class handling robot's Central Processing Unit                         *
 *****************************************************************************/

#include "CPU.h"
#include "FunctionCall.h"
#include "RSException.h"
#include <stdio.h>

/************************** PUBLIC  ******************************************/
////////////////////////////////////////////////////////////////
// Construction/Destruction
////////////////////////////////////////////////////////////////
/* data constructor
 * argumetns: owner- the robot owner                                         *
 *            program - the startegy program to be stored                    *
 *            gVars - the global variables array with robot's internal       *
 *                    variables already pointed by it                        */
CPU::CPU(Robot * owner,RobotProgram * program,float**gVars):RobotUnit(owner)
{
  this->program = program;
  this->gVars = gVars;
  // alloc mem for other global variables (-2 for true & false variables)
  for (unsigned i=INTERNAL_VARS-2;i<program->globals();i++) 
  {
	  gVars[i] = new float;
      RSMallocAssert((void*)gVars[i]);
  }
  *gVars[FALSE_NUMBER] = false;
  *gVars[TRUE_NUMBER] = true;
  ReturnCall = false; 
}

// destructor
CPU::~CPU()
{
    for (unsigned i=INTERNAL_VARS-2;i<program->globals();i++)
	  delete gVars[i];
	if (gVars)
	  delete [] gVars; 
	while (!eStack.empty()) { // delete tasks
	  Event * topEvent = eStack.top();
	  eStack.pop();
  	  delete topEvent;
	}
	delete program;
}

//reset - init the cpu for start values
void CPU::reset()
{
	idle = false;
	int i=0;
	while (!eStack.empty()) 
	{ // clear tasks
	  Event * topEvent = eStack.top();
	  eStack.pop();
  	  delete topEvent;
	}
	for (i=0;i<NUM_EVENTS;i++) 
	{ // clear event's handlers data
		eventHandler[i]=NO_EVENT;
		eventPriority[i]=IDLE_PRIORITY;
	}
	powerUp();
}

/* makeMove - run one turn of cpu                                            *  
 * arguments: robotInternalCommand- if couldn't handle the next statement    *
 *                                    return it to robot with this variable  *
 *           globals - array of the few robot's global internal variables    *
 * return: executed line as string for debug                                 */

/* elaborated explanation - the cpu tells the top event in the cpu to make   *
 * one turn.                                                                 *
 * the event has three diffrent action types:                                *
 * 1. do regular statement (assignemt,conditional)                           *
 * 2. call function call which is internal call (i,e shoot(),turnto(50)...   *
 * 3, call user function (i,e my_func(),...                                  *
 * a.in the first case all is well and nothing special is done               *
 * b.in the second the event evaluates the variables of the statement and    *
 *    return it to the cpu which returns it to the robot and it is executed  * 
 *    there as an internal command.                                          *
 * c. in the third the cpu created a new event of the user routine and       *
 *    makes it the event stack's top with priority of the previous event.    */

const char * CPU::makeMove(Statement ** robotInternalCommand)
{
	if (!idle) 
	{
	  checkIdle(); // kill completed processes !
	  if (eStack.empty())
		  return "<empty>"; // empty robot , do nothing
      
	  Event * event =  eStack.top();
	  const char * debugStr = event->debug();
	  int result =  // actual action...
		  event->execute(gVars,robotInternalCommand);

	  if (result==USER_FUNCTION) 
	  {  //launch new user function
		int functionNumber = 
			((FunctionCall*)(*robotInternalCommand))->getFunction();
		Event * topEvent = new Event(program->routines(functionNumber),
			                         event->Priority());
		RSMallocAssert((void *)topEvent);
		eStack.push(topEvent);  
		*robotInternalCommand = NULL;
	  }
	  return debugStr;
	}
    return "<blocked>";
}

// block - according to command
void CPU::block()
{
  idle = true;
}

// registerIdle - according to command
void CPU::registerIdle(int routine)
{
	registerEvent(IDLE_EVENT,routine,IDLE_PRIORITY);
}

// registerMissile - according to command
void CPU::registerMissile(int routine, float priority)
{
  registerEvent(MISSILE_EVENT,routine,priority);
}


// registerCollision - according to command
void CPU::registerCollision(int routine, float priority)
{
  registerEvent(COLLISION_EVENT,routine,priority);
}

// registerTargetDetect - according to command
void CPU::registerTargetDetect(int routine, float priority)
{
  registerEvent(TARGET_EVENT,routine,priority);
}

// missileHit - launch event 
void CPU::missileHit()
{
	launchEvent(MISSILE_EVENT );
}

// collisionDetected - launch event 
void CPU::collisionDetected()
{
   launchEvent(COLLISION_EVENT );
}

// targetDetected - launch event 
void CPU::targetDetected()
{
   launchEvent(TARGET_EVENT);
}

// unBlock - set cpu to be not in block mode
void CPU::unBlock()
{
  idle = false;
}

//setResult - set the top event's $result to be "value"
void CPU::setResult(float value)
{
    ReturnCall = true;
    Event * topEvent;
	
	if (!eStack.empty()) {
	  topEvent = eStack.top();
	  eStack.pop();
	  if (!eStack.empty()) 
	   // access 2nd place,because not allowed to pop until next turn ...
		if (topEvent->Return())
           eStack.top()->setResult(value); // set result only if no event occured

	  eStack.push(topEvent); // return this event to place
	}
}

/************************** PRIVATE ******************************************/
/* registerEvent - register an event for a routine                          *
 * arguments: eType - event type                                            *
 *            routine - routine index                                       *
 *            priority - event priority                                     */
void CPU::registerEvent(int eType,int routine,float priority)
{
  if (priority<GREATEST_PRIORITY && eType!=IDLE_EVENT)
	  throw (new RSException("RUN TIME ERROR:",ERR_REGPRIOR,0,""));
  eventHandler[eType] = routine;
  eventPriority[eType] = priority;
}

// launchEvent - makes new event of "eventType" if priorities allow,else null
void CPU::launchEvent(int eventType)
{
   if ((   eventPriority[eventType] < topEventPriority 
	    ||topEventPriority==IDLE_PRIORITY)
		&& eventHandler[eventType]!=NO_EVENT)
   {
	   topEventPriority = eventPriority[eventType];
	   Event *newTopEvent=new Event(program->routines(eventHandler[eventType]),
		   eventPriority[eventType],false);
       RSMallocAssert((void*)newTopEvent);
	   eStack.push(newTopEvent);
   }
}

// check if no event in stack then launch idle,kill completed events
void CPU::checkIdle()
{
  bool done = false;
  if (ReturnCall) // return command was last issued...(kill top process)
  {
	  Event* topEvent = eStack.top();
	  delete topEvent;
	  eStack.pop();
	  ReturnCall = false;
  }
  
  while (!done && !eStack.empty()) // kill completed events..
  { // kill completed tasks
	Event * topEvent = eStack.top();
    if (topEvent->isDead()) 
	{
	    eStack.pop();
		if (!eStack.empty()) 
			if (topEvent->Return())
				eStack.top()->setResult(0);  // set next $Result to be 0
	    delete topEvent;
	}
    else done = true;
  }
  
  if (eStack.empty() && eventHandler[IDLE_EVENT]!=NO_EVENT) 
  {  // launch idle
	  Event * topEvent = new Event(program->routines(eventHandler[IDLE_EVENT]),
	     	                             IDLE_PRIORITY,IDLE_EVENT);
      RSMallocAssert((void*)topEvent);
	  eStack.push(topEvent);
  }
  
  topEventPriority = (eStack.empty()) 
	  ? IDLE_PRIORITY 
	  :(eStack.top())->Priority();
}

//powerUp - start cpu's event with routine
void CPU::powerUp()
{
  Event * topEvent = new Event(program->routines(program->getPowerUp()),
	      GREATEST_PRIORITY,IDLE_EVENT); // powerUp has the largest priority
  RSMallocAssert((void*)topEvent); // so that it will be completed for sure!
  eStack.push(topEvent);
  topEventPriority = GREATEST_PRIORITY; // largest priority as mentioned before
}