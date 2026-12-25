/****************************************************************
 * Value.cpp: implementation of the Value class.                *
 * a class handling a value in the RobSim language              *
 ****************************************************************/

#include "robsdefs.h"
#include "Value.h"
#include <string.h>
#include <stdio.h>

/*************************  PUBLIC ******************************/

  ///////////////////////////////////////////////////////////////
// Construction/Destruction
/////////////////////////////////////////////////////////////////

/* construct with data - a number or variable                   *
 * arguments : v - the number or variable map                   *
 *             lcl - indicator for local variable               *
 *             num - indicator for a number                     *
 * return : nothing                                             */
Value::Value(float v,bool lcl,bool num):Expression()
{
	isLocal = lcl;
	isNumber= num;
	isString = false;
    value = v;
}
/* construct with data - a string *
 * arguments : str - the string   *
 * return : nothing               */
Value::Value(string str1):Expression()
{
	isLocal = false;
	isNumber= false;
	isString = true;
    value = 0;
	str.append(str1);
}

// destructor
Value::~Value()
{
}

/* execute - execute in an environment                          *
 * arguments : lVars - environment local variables              *
 *             gVars - robor's global variables                 *
 * return : the float value , garbage if string                 */
float Value::execute(float lVars[],float* gVars[])
{
    float f; // float value of the variable
	if (isNumber)
		f = value;
	else {
		if (isLocal)
			f = lVars[((int)value)];
        else
			f = *gVars[((int)value)];
	}
#ifdef _DEBUG
	if (!isNumber)
		printf("DEBUG:{%g}",f);
#endif
	return f; 
}




// getValue - return the value variable in the class
float Value::getValue()
{
  return value;
}

// getIsString - return the isString variable in the class
bool Value::getIsString()
{
  return isString;
}

//getString - return string data member
string Value::getString()
{ 
  return str;
}
