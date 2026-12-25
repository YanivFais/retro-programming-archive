/**************************************************************
 * Positions.h: interface for the Positions class.            *
 * this class deals with positions on the board               *
 **************************************************************/

#if !defined(_POSITIONS_H)
#define _POSITIONS_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "simconfig.h"
#include "RSMath.h"

struct Point {
	float x,y;
};

#include "JHashtable.h"

typedef JHashtable  <int , Point *> PointsHMap;


class Positions
{
	PointsHMap * points; // The actual data

    // helper function 
	int collidePoint(float x,float y,int object,int size);
	bool isHorizontal(float Sx,float Sy,float Ex,float Ey);

public:

    Positions();
	virtual ~Positions();

    // run code
	void reset();
	void updatePosition(int pos);
	void updatePosition(int pos,float x,float y);
	int detectCollision(float&,float&,float,float,int,int);

};

#endif // !defined(_POSITIONS_H)
