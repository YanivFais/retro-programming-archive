/***************************************************************************
 * RSMath.h: interface for the RSMath functions                            *
 * a non-class handling with general math functions                        * 
 ***************************************************************************/
#if !defined(_RSMATH_H)
#define _RSMATH_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

	//radianConv - convert "deg" from simulation angle to mathematical radian
    float radianConv(float deg);

// normalAngle makes angle in [0,360) if not
	float normalAngle(float normAngle);
    
/* distance between two points                                            *
 * arguments : x1,y1 - 1st point coordintes                               *
 *             x2,y2 - 2nd point coordintes                               * 
 * return : the distance between the points                               */
	float distance(float x1,float y1,float x2,float y2);
    
//intHashCode - returns hash code of int
// stupid but needed
	unsigned intHashCode(const int &i);

#endif // !defined(_RSMATH_H)
