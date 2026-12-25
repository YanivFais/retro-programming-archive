/*************************************************************************
 * Engine.cpp: implementation of the Engine class.                       *
 * a class dealing with robot's engine unit                              *
 *************************************************************************/

#include "Engine.h"
#include "robsdefs.h"
#include "RSMath.h"
#include "Robot.h"
#include <stdlib.h>
#include <math.h>

/************************** PUBLIC  **************************************/
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* data constructor
 * argumetns: owner- the robot owner                                     *
 *            gVars - the cpu's global variables                         */
Engine::Engine(Robot * owner,float**gVars):RobotTurningUnit(owner)
{
//  set internal variables to be pointed by cpu's globals
  gVars[ROBOT_HEADING_NUMBER] = &Heading;
  gVars[ROBOT_X_NUMBER] = &RobotX;
  gVars[ROBOT_Y_NUMBER] = &RobotY;
  gVars[COLLIDE_WALL_NUMBER] = &CollideWall;
  gVars[COLLIDE_ROBOT_NUMBER] = &CollideRobot;

  reset();
}

// destructor
Engine::~Engine()
{
}

/* makeMove - run one turn of engine                                     *
 * return : the number of the robot we hit or 0 if non                   */
int Engine::makeMove()
{
	if (!idle) 
	{
      if (!turnAngles)  // moving
		  return performMove();
	  else // turning ....
		  idle = makeTurn(ROBOT_TURN_SPEED);
	}
	return 0;
}

//forward - according to robot's command
void Engine::forward(float steps)
{
	currentSpeed = ROBOT_ACCELERATION;
	headingToX =(float) (RobotX+steps*cos(radianConv(Heading)));
	headingToY =(float) (RobotY+steps*sin(radianConv(Heading)));
	reverse = (steps<0);
	turnAngles = 0; // cancel turn
    idle = false;
}

//clearCollide - according to robot's command
void Engine::clearCollide()
{
  CollideRobot = CollideWall = false;
}
//stop - according to robot's command
void Engine::stop()
{
	headingToX = RobotX;
	headingToY = RobotY;
	currentSpeed = ROBOT_ACCELERATION;
	turnAngles = 0;
	idle = true;
}

/* reset - init engine to start values                                   */
void Engine::reset()
{
  idle = true;
  CollideRobot = CollideWall = false;
  Heading = (float)(360*(double)rand() / RAND_MAX);
  currentSpeed = ROBOT_ACCELERATION;
  do { // init location using simulation so no aliasing...
    RobotX = headingToX = ROBOT_WIDTH+
	  (float)((BOARD_SIZE-2*ROBOT_WIDTH)*(double)rand() / RAND_MAX);
    RobotY = headingToY = ROBOT_WIDTH+
	  (float)((BOARD_SIZE-2*ROBOT_WIDTH)*(double)rand() / RAND_MAX);
  } while (owner->getOwner()->detectCollision(RobotX,RobotY,
	                  RobotX,RobotY,owner->getRobotNumber(),ROBOT_WIDTH));
}

/************************** PRIVATE **************************************/

// perform actual move of the engine
int Engine::performMove()
{
    float nextX,nextY,direction = (reverse) ? -1 : 1; // for distance math...
    float distanceX = 
  	  (float) (direction*currentSpeed*cos(radianConv(Heading)));
	float distanceY = 
		(float) (direction*currentSpeed*sin(radianConv(Heading)));

	  if ( distance(headingToX,headingToY,RobotX,RobotY) < currentSpeed) 
	  { // going to reach end
		  nextX = headingToX;
		  nextY = headingToY;
	  }
	  else {
		  nextX = RobotX + distanceX;
		  nextY = RobotY + distanceY;
		  currentSpeed+=ROBOT_ACCELERATION;
	  }
	  
	  int hit = owner->getOwner()->detectCollision(RobotX,RobotY, 
		  nextX,nextY,owner->getRobotNumber(),ROBOT_WIDTH);  // check hit
	  if (hit>0 && hit!=WALL) {
		  CollideRobot = true;
		  CollideWall = false;
	  }
	  if (hit==WALL) {
		  CollideWall = true;
		  CollideRobot = false;
	  }
	  if (!hit) { // perform move - all is well...
		  RobotX = nextX;
		  RobotY = nextY;
	  }
	  else stop();
	  if ((RobotX == headingToX)&&(RobotY==headingToY))  // we made it 
	 	idle = true;
	  return hit;
}