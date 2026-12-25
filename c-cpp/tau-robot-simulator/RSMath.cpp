/*****************************************************************************
 * RSMath.cpp: implementation of the RSMath functions                        *
 * a non-class handling with general math functions                          * 
 *****************************************************************************/

#include "RSMath.h"
#include "robsdefs.h"
#include <math.h>


	
	//radianConv - convert "deg" from simulation angle to mathematical radian
float radianConv(float deg)
{
  float d = normalAngle(90-deg);
  return (float) (d*M_PI/180);
}




// normalAngle makes angle in [0,360) if not
float normalAngle(float angle)
{
  if (angle>MAX_ANGLE || angle<-MAX_ANGLE) // out of range ,reset....
	  angle = 0;
  while (!(angle>=0 && angle<360)) 
  {
	  if (angle<0)
		  angle+=360;
	  else
		  angle-=360;
  }
  return angle;
}




/* distance between two points                                            *
 * arguments : x1,y1 - 1st point coordintes                               *
 *             x2,y2 - 2nd point coordintes                               * 
 * return : the distance between the points                               */
float distance(float x1,float y1,float x2,float y2)
{
	return (float)sqrt((x2-x1)*(x2-x1)+(y2-y1)*(y2-y1));
}





//intHashCode - returns hash code of int
// stupid but needed
unsigned intHashCode(const int &i)
{
	return (unsigned)i;
}
