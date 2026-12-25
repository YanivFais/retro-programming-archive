/****************************************************************
 *  Statement.h: interface for the Statement class.				*
 *  a class handling a general statement in user code (virtual) *
 ****************************************************************
 * includes also Routine & RobotProgram basic classes           *
 * trivial classes for holding parser data of statements        *
 ****************************************************************/

#if !defined(STATEMENT_H)
#define STATEMENT_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include <stack>
#include <vector>
#include <string>
#include "JHashtable.h"
#include "Expression.h"
#include "RSException.h"
#include "robsdefs.h"

using namespace std ;

class Statement;

typedef stack <Statement *> StatementStack;
typedef vector <Statement *> StatementVector;

class Statement // PURE VIRTUAL
{

protected:

    Statement * next; // next in execution order
	int type;  // type of statement as defined in robsdefs
	string * str; // str - the text of the statement

public:

    Statement(string *s);
	virtual ~Statement();

	// run code - pure virtual here
	virtual Statement * execute(float lVars[],float* gVars[],              
						int&result) = NULL; // pure

	// get statement as text
	string * debug() { return str; }

	// statement type
	int getType() { return type; }

    // linked list options
	Statement * getNext() { return next; }
	void setNext(Statement * n) { next=n; }

};








// a compiled robot routine - holding just basic data -
// no special methods
class Routine {
private:

    unsigned localsCount; // number of local variables in routine
	Statement * first; // first of the statements in the routine

public:

    Routine(unsigned count,Statement * f) 
	{
		localsCount = count;
		first = f;
	}
	
	virtual ~Routine() {};
	
	unsigned locals() { return localsCount; }
	Statement * top() { return first; }
};

typedef JHashtable  <int , Routine *> RoutinesHMap;

// a compiled robot program - holding just basic data -
// no special methods
class RobotProgram {

	Routine ** routinesTable; // the routines 
	StatementVector * statements; // queue for all statements
	unsigned globalsCount; // number of global variables
	unsigned powerUp; // powerUp routine index
	unsigned size;

public: // construct with routines map and transfer

	RobotProgram(RoutinesHMap & rMap,StatementVector * statV,
		         unsigned count,unsigned pUp) {
	   size = rMap.size();
	   statements = statV;
       routinesTable =  new Routine*[size];
       RSMallocAssert((void*)routinesTable);
       for (unsigned i = 0;i<size;i++)
	        routinesTable[i] = rMap.get(i);
       globalsCount = count;
	   powerUp = pUp;
	}
	
	virtual ~RobotProgram() 
	{
		unsigned i;
		for (i=0;i<size;i++)
			delete routinesTable[i];
		for (i=0;i<statements->size();i++)
			delete (*statements)[i];
		delete statements;
	};
	
	unsigned globals() { return globalsCount; }
	unsigned getPowerUp() { return powerUp; }
	Routine * routines(int i) { return routinesTable[i]; }
};

#endif // !defined(STATEMENT_H)
