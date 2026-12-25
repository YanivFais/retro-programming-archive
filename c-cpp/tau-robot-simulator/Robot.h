/*****************************************************************************
 * Robot.h: interface for the Robot class.                                   *
 *  a class handling with a robot                                            *
******************************************************************************/
#if !defined(ROBOT_H)
#define ROBOT_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Robot;

#include "Cannon.h"
#include "CPU.h"
#include "Engine.h"
#include "Radar.h"
#include "Positions.h"
#include "Missile.h"
#include "Expression.h"
#include "Simulation.h"
#include "simconfig.h"
#include "robsdefs.h"
#include "robgr.h"
#include <stdio.h>

class Robot  
{
private:
	FILE * logFile; // the log file
	int robotNumber; // number of the robot
    float MyEnergy; // robot's build-in variables - energy

    CPU * cpu;           // units
    Engine * engine;
    Radar * radar;
    Cannon * cannon;
	Simulation * owner; // holding pointer to father
  
	void handleCommandCall(Statement * internalStatement);
// robot's commands
    void print(float value);
	void Return(float value);
	void print(string str);
	void shoot();
// event calls (by local units)
	void collisionDetected();
	void targetDetected();
public:
	Robot(char*fileName,int number,FILE*dFile,Simulation *owner);
	virtual ~Robot();
// notifiers
	void missileHit();
	void missileDead();
// data givers
	Simulation * getOwner() { return owner;}
	bool isDead();
	float getRobotX();
	float getRobotY();
	int getRobotNumber() { return robotNumber; }
	void getData(GRRobotPosition&data);
//  main runnable code
	const char * makeMove();
	void reset();
};
#endif // !defined(ROBOT_H)
