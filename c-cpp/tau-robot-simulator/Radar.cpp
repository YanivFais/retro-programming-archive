/****************************************************************************
 * Radar.cpp: implementation of the Radar class.                            *
 *  a class handling with robot's radar                                     *
 ****************************************************************************/

#include "Radar.h"
#include "RSMath.h"
#include "Robot.h"
#include <stdlib.h>
#include <math.h>

/**************************** PUBLIC ****************************************/

/* data constructor
 * arguments : owner - the owner robot                                      *
 *             gVars - the cpu's global variables for initilization         */
Radar::Radar(Robot * owner,float **gVars):RobotTurningUnit(owner)
{

// set internal variables to be pointed by cpu's globals
  gVars[TARGET_DISTANCE_NUMBER] = &TargetDistance;
  gVars[TARGET_HEADING_NUMBER] = &TargetHeading;
  gVars[TARGET_X_NUMBER] = &TargetX;
  gVars[TARGET_Y_NUMBER] = &TargetY;
  gVars[IS_TARGET_WALL_NUMBER] = &IsTargetWall;
  gVars[IS_TARGET_ROBOT_NUMBER] = &IsTargetRobot;
  gVars[RADAR_HEADING_NUMBER] = &Heading;

  reset();
}

// destructor
Radar::~Radar()
{
}

/* makeMove - run one turn of radar                                         *
 *  return : the number of the robot we hit or 0 if non                     */
int Radar::makeMove()
{
	int hit = 0;
	if (scanning) 
	{
		scanning = false;
		hit = parformScan();
	}
	
	if (!idle) 
       idle = makeTurn(RADAR_TURN_SPEED);
	
	return hit;
}

/* scan - perform a radar scan command at later run */
void Radar::scan()
{
	scanning = true;
}

//reset - init robot to start values
void Radar::reset()
{
  idle = true;
  scanning = false;
  IsTargetRobot = IsTargetWall = (float) false;
  TargetX = TargetY = TargetHeading = TargetDistance = 0;
  Heading =  (float)(360*(double)rand() / RAND_MAX);
}

/**************************** PRIVATE ***************************************/

/* performScan - perform a radar scan command,updata variables              *
 *  return : the number of the robot we hit or 0 if non                     */
int Radar::parformScan()
{
	float RobotX = owner->getRobotX(); // base location
	float RobotY = owner->getRobotY();

	float Rx = RobotX,Ry = RobotY; // additionals 

	float whereX =  RobotX  + 
		(BOARD_SIZE*(float)cos(radianConv(Heading)));
   	float whereY = RobotY  + 
		(BOARD_SIZE*(float)sin(radianConv(Heading)));
    // target 


	// main scan - ask simulation to detect collision...
	int hit = owner->getOwner()->detectCollision(RobotX,RobotY,whereX,whereY,
		                                  owner->getRobotNumber(),0);
    if (hit>0) 
	{  //hit a robot (not a missile)
         TargetX = RobotX;
         TargetY = RobotY;
         TargetHeading = normalAngle(Heading);
	}
    
	TargetDistance = distance(RobotX,Rx,RobotY,Ry);
    IsTargetWall = (hit==WALL || hit<=0) ? true : false;
    IsTargetRobot = !IsTargetWall;
	
	if (hit==WALL) // don't announce wall hit
		hit = 0;

	return hit;
}
