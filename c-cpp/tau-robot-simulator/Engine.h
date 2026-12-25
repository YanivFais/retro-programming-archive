/********************************************************************
 * Engine.h: interface for the Engine class.                        *
 * a class dealing with robot's engine unit                         *
 ********************************************************************/

#if !defined(_ENGINE_H)
#define _ENGINE_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Engine;

#include "RobotTurningUnit.h"
#include "Positions.h"
#include "Expression.h"
#include "simconfig.h"
#include "robsdefs.h"


class Engine : public RobotTurningUnit  
{

   // robot internal variables
   float RobotX,RobotY, // position point
		 CollideWall, // hit a wall ?
		 CollideRobot;// hit a robot ?
   // additional helpers
   float currentSpeed, // robot's speed
	     headingToX,headingToY; // robot's final destination point
   bool reverse; // indicator for reverse going

   // main units function 
   int performMove();

public:

    Engine(Robot * owner,float**gVars);
	virtual ~Engine();

	// commands
	void clearCollide();
	void forward(float steps);
    void stop();

	// data givers 
	float getRobotX() { return RobotX; }
	float getRobotY() { return RobotY; }

	// runnable code
	int makeMove(); 
	void reset();

// just for debug 
#ifdef _DEBUG 
	float getCollideWall() { return CollideWall; } 
#endif 

};

#endif // !defined(_ENGINE_H)
