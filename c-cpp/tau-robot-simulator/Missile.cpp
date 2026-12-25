/*****************************************************************************
 * Missile.cpp: implementation of the Missile class.                         *
 * a class dealing with the actual  missile                                  *
 *****************************************************************************/

#include "Missile.h"
#include <math.h>
#include "robsdefs.h"
#include "RSMath.h"

/************************** PUBLIC *******************************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* constructor with data                                                     *
 * x -  x coordinate                                                         *
 * y -  y coordinate                                                         *
 * heading - missile heading angle                                           */
Missile::Missile(float x,float y,float heading,int number,Simulation * owner)
{
	this->x = x;
	this->y = y;
	this->heading = heading;
	this->number = number;
	this->owner = owner;
}

//destructor
Missile::~Missile()
{
}

/* makeMove - make missile perfurm one turn                                  *
 * return - hit according to Positions collision detection                   */
int Missile::makeMove()
{
    float distanceX = (float) ((MISSILE_SPEED)*cos(radianConv(heading)));
	float distanceY = (float) ((MISSILE_SPEED)*sin(radianConv(heading)));
	float nextX,nextY;

	nextX = x+distanceX; // calculate future expected point
    nextY = y+distanceY;

    //check for hit...
	int hit = owner->detectCollision(x,y,nextX,nextY,number,MISSILE_WIDTH);
	
	x = nextX; // advance as possible
	y = nextY;
	
	return hit;
}
