/***************************************************************************
 * RobotTurningUnit.cpp: implementation of the RobotTurningUnit class.     *
 * a class handling with a robot unit that can turn(radar,cannon,engine)   * 
 ***************************************************************************/

#include "RobotTurningUnit.h"
#include "robsdefs.h"
#include "RSMath.h"
#include <math.h>


/**************************** PUBLIC ***************************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

RobotTurningUnit::RobotTurningUnit(Robot * owner):RobotUnit(owner)
{
  turnAngles = 0;
}

RobotTurningUnit::~RobotTurningUnit()
{
}

// TurnLeft - according to robot's command
void RobotTurningUnit::TurnLeft(float deg)
{
  turnAngles = - normalAngle(deg);
  idle = false;
}

// TurnTo - according to robot's command
void RobotTurningUnit::TurnTo(float angles)
{
  angles = normalAngle(angles);
  turnAngles = angles - Heading ; // distance to go in angles
  if (turnAngles>0) { // optimizing turn direction...
	  if (180 < turnAngles)
	     turnAngles = -(360-turnAngles);
  }
  else if (180 < -turnAngles)
	  turnAngles = 360+turnAngles;
  idle = false;
}

//TurnRight - according to robot's command
void RobotTurningUnit::TurnRight(float deg)
{
  turnAngles = normalAngle(deg);
  idle = false;
}

//stop - stop the RobotTurningUnit
void RobotTurningUnit::stop()
{
  turnAngles = 0;
  idle = true;
}









/**************************** PRIVATE **************************************/

/* makeTurn - peforms a turn on variables one step only                    *
 * argumetns : turnSpeed - turning speed in a step  (cannot be 0!!)        *
 * return : true if completed                                              */
bool RobotTurningUnit::makeTurn(float turnSpeed)
{
	if (!turnSpeed)
		return false;
	if (fabs(turnAngles) <= turnSpeed) { // completed
		Heading = normalAngle(Heading+turnAngles); 
		turnAngles = 0;
		return true;
	}
	else  // uncomplete - make more step
		Heading += (float) (turnSpeed * (turnAngles/fabs(turnAngles)));
	
	Heading = normalAngle(Heading);
	if (turnAngles>0) // decrease amound of turning units we made..
		turnAngles -=turnSpeed;
	else
		turnAngles +=turnSpeed;
	
	return false;
}

