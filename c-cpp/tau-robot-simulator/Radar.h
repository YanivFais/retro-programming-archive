/********************************************************************
 * Radar.h: interface for the Radar class.                          *
 *  a class handling with robot's radar                             *
 ********************************************************************/

#if !defined(_RADAR_H)
#define _RADAR_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Radar;

#include "RobotTurningUnit.h"
#include "Positions.h"
#include "simconfig.h"
#include "robsdefs.h"

class Radar : public RobotTurningUnit  
{
    // part of robot internal varialbes
	float   TargetDistance,  // distance to target found
		  TargetHeading, // angle to target
		  TargetX,TargetY, // location of target
		  IsTargetWall,IsTargetRobot;//indicators for type of target

	// additional helpers
	bool scanning;// indicator for scan operation
    int parformScan(); // main helper function

public:
	Radar(Robot * owner,float **gVars);
	virtual ~Radar();

	// commands
	void scan();

	// run 
	int makeMove();
	void reset();
};

#endif // !defined(_RADAR_H)
