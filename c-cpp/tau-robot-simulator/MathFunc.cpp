/*************************************************************************
 * MathFunc.cpp: implementation of the MathFunc class.                   *
 * a class dealing with math function                                    *
 * i.e : sqrt(2), sin(30)                                                *
 *************************************************************************/

#include "MathFunc.h"
#include <math.h>
#include <stdlib.h>
#include "Value.h"
#include "Expression.h"
#include "robsdefs.h"

#include <stdio.h>

/************************** PUBLIC ***************************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* construct with data                                                   *
 * arguments: f - function type (as defined in MathFunc.h)               *
 *            fvalue1 - the 1st argument of the function                 *
 *            fvalue2 - the 2nd argument of the function                 *
 * return : nothing                                                      */
MathFunc::MathFunc(int f,Value * fvalue1,Value* fvalue2):Expression()
{
  functionType = f;
  value1 = fvalue1;
  value2 = fvalue2;
}

// destructor
MathFunc::~MathFunc()
{
  delete value1;
  delete value2;
}




























/* execute the function in an environment                                *
 * arguments : lVars - local variables of the environment                *
 *             gVars - global variables of the environment               *
 * return : float number which is the result of the operation            */
float MathFunc::execute(float lVars[], float* gVars[])
{
    float evaltValue1 = value1->execute(lVars,gVars),temp;
	switch (functionType) { 
	  case Tsin: 
		  return (float)sin(evaltValue1*M_PI/180);
	  case Tcos: 
		  return (float)cos(evaltValue1*M_PI/180);
	  case Ttan: 
		  return (float)tan(evaltValue1*M_PI/180);
	  case Tasin: 
		  if (abs((int)evaltValue1)<=1) {
			temp = (float) (asin(evaltValue1)*180/M_PI);
			if (temp<0)
				temp=180-temp;
			return temp;
		  }
		  else return 0;
	  case Tacos:  
		  if (abs((int)evaltValue1)<=1) 
 		    return (float) ( acos(evaltValue1)*180/M_PI);
		  else return 0;
	  case Tatan: 
		  temp = (float)(atan(evaltValue1)*180/M_PI);
		  if (temp<0) 
			  temp+=180;
		  return temp;
	  case Tsqrt: 
		  if (evaltValue1>0) 
			  return (float)sqrt(evaltValue1);
		  else return 0;
	  case Tround: 
		  return (float) ( evaltValue1-(float)floor(evaltValue1)>0.5)
			  ? ceil(evaltValue1) 
			  : floor(evaltValue1);
	  case Trandom:
		  float evaltValue2 = value2->execute(lVars,gVars),
		  temp = ((evaltValue2-evaltValue1)*(float)rand() / RAND_MAX);
		  return evaltValue1+temp;
	}
	return 0;
}
