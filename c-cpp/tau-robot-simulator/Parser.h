/*****************************************************************************
 * Parser.h: interface for the Parser class.                                 *
 * a class dealing with parsing a file into a robot routines                 *
 *****************************************************************************/

#if !defined(_PARSER_H)
#define _PARSER_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "robsdefs.h"
#include "RSException.h"
#include "TokensStream.h"
#include "Expression.h"
#include "Statement.h"
#include "Value.h"
#include "BinOp.h"
#include "MathFunc.h"
#include "Assignment.h"
#include "Conditional.h"
#include "FunctionCall.h"
#include "JHashtable.h"
#include <ctype.h>
#include <string>
#include <stack>
#include <stdio.h>
#include <stdlib.h>

typedef stack<int> IntStack;
typedef JHashtable <string,int> StrMap;

class Parser  {

private:

// data
    StatementVector * statVector; // hold all created statements
	int localsCount;  //counter for locals
	int globalsCount; //counter for globals
    RoutinesHMap routinesMap; // the routines
	TokensStream tokens;  //holding the file strings
	StrMap lVars;   // local variables
	StrMap gVars;  // global variables
	StrMap routines;  // routines
	IntStack typeStack; // type of statement (if,while,...)
	StatementStack postStack, // the statement after the end of endif/while
	               condStack, // the else/elseif 
	               whileStack; // while start
	char * fileName; // the file name

// helper functions
	
	void addRobotInternalVars();
	int diagnoseLine(string firstWord);

	// type parsers
	Value * parseRoutineVariable();
	Value * parseValue(bool positiveOnly=false);
	Value * parsePrintArgument();
	Expression * parseMathFunc(int func);
	Expression * parseExpression();
	Assignment * parseAssignment(bool local);
	FunctionCall * parseFunctionCall();


	// diffrenet statement parsers
    
	Statement * parseIf();
    Statement * parseIfElif();
    Statement * parseIfElse();
    Statement * parseIfEnd();
    Statement * parseWhileStart();
    Statement * parseWhileEnd();
	Statement * parseStatement();

	void parseRoutine(int &code,int&powerUp);
	
	// parser recognizers
	int isStrNumber(string str);
	int isStrMathFunc(string str);
	int isStrInternalRoutine(string str);
	int NumberOfArgumentsOfInternalRoutine(int routine);
	int isLegalName(string str);
	int isStrBinaryOperator(string str);

	// error handling
	RSException * parseError(const int errnum,int line=0);

public:

    Parser();
	virtual ~Parser();

	// main run 
	RobotProgram * parse(char * fileName);
};

#endif // !defined(_PARSER_H)
