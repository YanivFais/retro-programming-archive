/********************************************************************
 * BinOp.cpp: implementation of the BinOp class.                    *
 *  deals with an expresion of a binary operator                    *
 * i.e : $x + $y,$result/40 ...                                     *
 ********************************************************************/

#include "BinOp.h"
#include <stdio.h>

/************************** PUBLIC  ********************************/
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* construct with data                                              *
 * arguments:ot - operator type as defined in binop.h               *
 *           v1 - left value in the binary operatoion               *
 *           v2 - right value in the binary operation               *
 * return: nothing                                                  */
BinOp::BinOp(int ot,Value * v1,Value * v2):Expression()
{
  operatorType = ot;
  value1 = v1;
  value2 = v2;
}

// destructor
BinOp::~BinOp()
{
  delete value1;
  delete value2;
}

/* execute the binary operator in an environment                    *
 * arguments : lVars - local variables of the environment           *
 *             gVars - global variables of the environment          *
 * return : float   number which is the result of the operation     */
float BinOp::execute(float lVars[], float* gVars[])
{
    float v1 = value1->execute(lVars,gVars);
    float v2 = value2->execute(lVars,gVars);

	switch (operatorType) {
	  case PLUS:
		  return  v1 + v2;
	  case MINUS:
		  return v1 - v2;
	  case MULT:
		  return v1 * v2;
	  case DIV:
		  return (v2) ? (v1 / v2) : 0; 
	  case SMALL:
		  return v1 < v2;
	  case LARGE:
		  return v1 > v2;
	  case SMALL_OR_EQUAL:
		  return v1 <= v2;
	  case LARGE_OR_EQUAL:
		  return v1>= v2;
	  case EQUAL: 
		  return v1 == v2;
	  case NOT_EQUAL:
		  return v1 != v2;
	}
	return 0;
}
