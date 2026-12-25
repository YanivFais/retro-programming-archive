/****************************************************************************
 * CPU.h: interface for the CPU class.                                      *
 * a class handling robot's Central Processing Unit                         *
 ****************************************************************************/

#if !defined(_CPU_H)
#define _CPU_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CPU;

#include "Event.h"
#include "simconfig.h"
#include "robsdefs.h"
#include "RobotUnit.h"
#include "Robot.h"
#include "Statement.h"

class CPU : public RobotUnit
{
	float topEventPriority; // the currect evnet priority
	bool ReturnCall; // whether to kill current task becuase of return command
	int eventHandler[NUM_EVENTS]; 
	  //event handlers data (idle,missile,collide,target)
	float eventPriority[NUM_EVENTS]; // event handlers data 

    float** gVars; // global variables of robot
	RobotProgram * program;  // program
	EventStack eStack; // execution stack

	// helper methods
	void powerUp();

	void checkIdle();
	void launchEvent(int eventType);
	void registerEvent(int eType,int routine,float priority);


public:

    CPU(Robot * owner,RobotProgram * program,float**gVars);
	virtual ~CPU();
	
	// event calls
	void targetDetected();
	void collisionDetected(void);
	void missileHit();
	
	// commands
	void registerTargetDetect(int routine,float priority);
	void registerCollision(int routine,float priority);
	void registerMissile(int routine,float priority);
	void registerIdle(int routine);
	void block();
	
	// runnable code
    const char  * makeMove(Statement ** RobotIntenalStatement);
	void reset();
	void setResult(float value);
	void unBlock();
};

#endif // !defined(_CPU_H)
