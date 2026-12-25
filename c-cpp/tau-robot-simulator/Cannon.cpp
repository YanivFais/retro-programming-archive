/********************************************************************
 * Cannon.cpp: implementation of the Cannon class.                  *
 *  a class handling with robot's cannon                            *
 ********************************************************************/
#include "Cannon.h"
#include "simconfig.h"
#include "RSMath.h"
#include "RSException.h"
#include <stdlib.h>

/************************** PUBLIC  *********************************/
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* data constructor
 * argumetns: owner- the robot owner                                *
 *            gVars  - the cpu's global variables                   */
Cannon::Cannon(Robot * owner,float **gVars):RobotTurningUnit(owner)
{
// set internal variables to be pointed by cpu's globals
  gVars[CANNON_HEADING_NUMBER] = &Heading;
	reset();
}

// reset - set the cannon to initial values
void Cannon::reset()
{
  idle = true;
  shooting = false;
  missileInAir = false;
  Heading = (float)(360*(double)rand() / RAND_MAX);
}
// destructor
Cannon::~Cannon()
{
}

/* makeMove - make one turn of cannon                               *
 * return : void                                                    */
void Cannon::makeMove()
{
	if (shooting) 
	{ // perform shoot
  	    float RobotX=owner->getRobotX();
	    float RobotY=owner->getRobotY();
	    int number = owner->getRobotNumber();
		shooting = false;
		missileInAir = true;
		owner->getOwner()->addMissile(RobotX,RobotY,Heading,number);
	}
	
	if (!idle) // turn 
		idle = makeTurn(CANNON_TURN_SPEED);
}


// shoot- let cannon know he will shoot on next run - 
// return true if possible
int Cannon::shoot()
{
	if (!missileInAir) {
		shooting = true;
		return true;
	}
	return false;
}