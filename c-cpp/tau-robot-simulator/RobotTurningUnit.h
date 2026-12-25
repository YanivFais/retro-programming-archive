/***************************************************************************
 * RobotTurningUnit.h: interface for the RobotTurningUnit class.           *
 * a class handling with a robot unit that can turn(radar,cannon,engine)   * 
 ***************************************************************************/

#if !defined(_RobotTurningUnit_H)
#define _RobotTurningUnit_H


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class RobotTurningUnit;


#include "RobotUnit.h"
#include "robsdefs.h"


class RobotTurningUnit : public RobotUnit  
{


protected:
	float turnAngles;  // how many angles to turn  ...
	// robot's variables :
	float Heading;  // angle

	// main code  - turns the unit 
	bool makeTurn(float turnSpeed);


public:

    RobotTurningUnit(Robot * owner);
	virtual ~RobotTurningUnit();

    // units commands
	virtual void TurnTo(float angles);
    virtual void TurnLeft(float deg);
    virtual void TurnRight(float deg);

	// notifier
	virtual void stop();

	// data giver
	float getHeading() { return Heading; }  // return the angle
};

#endif // !defined(_RobotTurningUnit_H)
