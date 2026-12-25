// Operator.h: interface for the Operator class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OPERATOR_H__E320CD31_8753_11D4_88E0_508751C10000__INCLUDED_)
#define AFX_OPERATOR_H__E320CD31_8753_11D4_88E0_508751C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

  #define MULTIPLY 1
  #define DIVIDE   2
  #define PLUS     3
  #define MINOS    4
  #define B_LEFT    5
  #define B_RIGHT   6
  #define NUM_SIGNS 6+1

  #define PLUS_SIGN     "+"
  #define MINOS_SIGN    "-"
  #define MULTIPLY_SIGN "*"
  #define DIVIDE_SIGN   "/"
  #define B_LEFT_SIGN   "("
  #define B_RIGHT_SIGN  ")"

#include  "number.h"

static char * Signs[NUM_SIGNS] = { "@",MULTIPLY_SIGN,DIVIDE_SIGN,PLUS_SIGN,MINOS_SIGN,B_LEFT_SIGN,B_RIGHT_SIGN };


class Operator 
{
protected:
    unsigned char ovalue;
public:
	int getValue();
	char * isOperator(char *);
	Operator();
	virtual ~Operator();
    Operator(char *);
    Operator(unsigned char );
};

#endif // !defined(AFX_OPERATOR_H__E320CD31_8753_11D4_88E0_508751C10000__INCLUDED_)
