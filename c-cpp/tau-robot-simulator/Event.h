/*************************************************************************
 * Event.h: interface for the Event class.                               *
 * a class dealing with a routine call while being executed              *
 *************************************************************************/ 

#if !defined(_EVENT_H)
#define _EVENT_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Statement.h"
#include "Expression.h"
#include "Value.h"
#include "robsdefs.h"

class Event 
{

private:

    Statement * statements;  // the routines statements
	float * lVars;  // the events local variable
	Statement * cursor;  // next statement to be done
	float priority; // event's priority
    bool setBack; // indicator for return value

public:

    Event(Routine * routine,float priorityVar,bool Return = true);
	virtual ~Event();
	
	// data givers
	bool isDead();
	const char * debug();
	float Priority() { return priority; }
	int Return() { return setBack; }
    
	// command
	void setResult(float value);
	// run code

	int execute(float* gVars[],Statement ** RobotInternalStatement); 
};

#include <stack>
typedef stack<Event *> EventStack;

#endif // !defined(_EVENT_H)
