/********************************************************************
 * BinOp.h: interface for the BinOp class.                          *
 *  deals with an expresion of a binary operator                    *
 * i.e : $x + $y,$result/40 ...                                     *
 ********************************************************************/
#if !defined(_BINOP_H)
#define _BINOP_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "robsdefs.h"
#include "Value.h"
#include "Expression.h"

class BinOp : public Expression  
{
	Value *value1,*value2;   // two Values to operate on
	int operatorType;    
	  // the operator as integer according to type defined above

public:

    BinOp(int ot,Value * v1,Value * v2); 
	virtual ~BinOp();  

	// run code
    float execute(float lVars[], float* gVars[]); 
};

#endif // !defined(_BINOP_H)
