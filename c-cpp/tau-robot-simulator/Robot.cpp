/*****************************************************************************
 * Robot.cpp: implementation of the Robot class.                             *
 *  a class handling with a robot                                            *
 *****************************************************************************/

#include "Robot.h"
#include "Assignment.h"
#include "FunctionCall.h"
#include "Missile.h"
#include "robsdefs.h"
#include "RSMath.h"
#include "Value.h"
#include "Parser.h"

/***************************** PUBLIC ****************************************/
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
/* construct with data -                                                     *
 * arguments : fileName - robot's file to load                               *
 *             number - robot's number                                       *
 *             dFile - debug output file                                     *
 *             owner - owner of the robot                                    *
 * reutrn : nothing                                                          */
Robot::Robot(char * fileName,int number,FILE * dFile,Simulation * owner)
{
  this->owner = owner;
  Parser parser;
  RobotProgram * program = parser.parse(fileName); 
	// if execption thnn someone else will catch before \/
  float ** gVars = (float**) new(float*[program->globals()]);
  RSMallocAssert((void*)gVars);
  gVars[MY_ENERGY_NUMBER] = &MyEnergy; // initilize to be pointed by cpu 
  cannon = new Cannon(this,gVars);
  radar = new Radar(this,gVars);
  engine = new Engine(this,gVars);
  cpu = new CPU(this,program,gVars); // cpu must be created after other units
  if (!cpu || !cannon || !radar || !engine) {
	  delete cpu;
	  delete cannon;
	  delete radar;
	  delete engine;
	  throw (new RSException("RUN TIME ERROR:",ERR_MALLOC1));
  }
  robotNumber = number;
  logFile = dFile;
}

/* reset - set class value's for start/restart                               */
void Robot::reset()
{
	MyEnergy = ROBOT_ENERGY;
	cannon->reset();
	engine->reset();
	radar->reset();
	cpu->reset();
}

//destructor
Robot::~Robot()
{
	delete cpu;
	delete cannon;
	delete engine;
	delete radar;
}

/* makeMove - make one turn for a robot..                                    *
 * return: debug string                                                      */
const char * Robot::makeMove()
{
	if (engine->getIdle() && cannon->getIdle() && radar->getIdle())
		cpu->unBlock();

	Statement * internalStatement = NULL;
    const char * debugStr  = cpu->makeMove(&internalStatement);
    if (internalStatement) 
  	  handleCommandCall(internalStatement);
    cannon->makeMove();
    if (engine->makeMove())
  	  collisionDetected();
    if (radar->makeMove())
	  targetDetected();
	return debugStr;
}

//missileHit - launch event
void Robot::missileHit()
{
  MyEnergy -= MISSILE_HIT_ENERGY;
  cpu->missileHit();
#ifdef _DEBUG
  printf("DEBUG:Missile Hit Robot %d,Energy: %g\n",robotNumber+1,MyEnergy);
#endif
}
 
//isDead - return true if robot is dead
bool Robot::isDead()
{
  return (MyEnergy<=0);
}

// getData - update data for graphics 
void Robot::getData(GRRobotPosition &data)
{
  data.x = engine->getRobotX();
  data.y = engine->getRobotY();
  data.robot_angle = normalAngle(engine->getHeading());
  data.cannon_angle = normalAngle(cannon->getHeading());
  data.radar_angle = normalAngle(radar->getHeading());
  data.index = robotNumber;
}

//getRobotX - return robot's x coordinate
float Robot::getRobotX()
{
  return engine->getRobotX();
}

//getRobotY - return robot's y coordinate
float Robot::getRobotY()
{
  return engine->getRobotY();
}

//missileDead - make robot aware he can shoot
void Robot::missileDead()
{
  cannon->missileDead();
}





/***************************** PRIVATE ***************************************/

/* handleCommandCall - handles robot's command calls (i.e:scan())            *
 * arguments :internalStatement - a statement to handle                      *
 * return : void                                                             */
void Robot::handleCommandCall(Statement*internalStatement)
{
	FunctionCall * funcCall =  (FunctionCall*)internalStatement;
	int command = funcCall->getFunction();
	Value * arg1 = funcCall->getArgument(1);
	Value * arg2 = funcCall->getArgument(2);
    switch (command) {
	    case SCAN_ROUTINE:
		   radar->scan();	  break;
	    case SHOOT_ROUTINE:
			shoot();    	  break;
	    case FORWARD_ROUTINE:		
			engine->forward(arg1->getValue());   break;
	    case STOP_ROUTINE:
		   engine->stop();  radar->stop();  cannon->stop();  break;
	    case TURN_LEFT_ROUTINE:
		   engine->TurnLeft(arg1->getValue());   break;
	    case TURN_RIGHT_ROUTINE:
		   engine->TurnRight(arg1->getValue());  break;
	    case TURN_TO_ROUTINE:
		   engine->TurnTo(arg1->getValue());   break;
	    case CANNON_LEFT_ROUTINE:
  			   cannon->TurnLeft(arg1->getValue());  break;
	    case CANNON_RIGHT_ROUTINE:
		   cannon->TurnRight(arg1->getValue());  break;
	    case RADAR_LEFT_ROUTINE:
		   radar->TurnLeft(arg1->getValue());   break;
	    case RADAR_RIGHT_ROUTINE:
		   radar->TurnRight(arg1->getValue());   break;
	    case CANNON_TURN_TO_ROUTINE:
 			   cannon->TurnTo(arg1->getValue());   break;
	    case RADAR_TURN_TO_ROUTINE:
		   radar->TurnTo(arg1->getValue());   break;
	    case CLEAR_COLLIDE_ROUTINE:
		   engine->clearCollide();	   break;
	    case BLOCK_ROUTINE:
		   cpu->block();	   break;
	    case PRINT_ROUTINE:
		   if (arg1->getIsString())
		  	  print(arg1->getString());
		   else
			  print(arg1->getValue());
		   break;
	    case REGISTER_IDLE_ROUTINE:
		   cpu->registerIdle((int)arg1->getValue());  break;
	    case REGISTER_MISSILE_ROUTINE:
		   cpu->registerMissile((int)arg1->getValue(),
			  (int)arg2->getValue());	   break;
	    case REGISTER_COLLISION_ROUTINE:
		   cpu->registerCollision((int)arg1->getValue(),
			  (int)arg2->getValue());	   break;
	    case REGISTER_TARGET_DETECT_ROUTINE:
		   cpu->registerTargetDetect((int)arg1->getValue(),
		  	(int)arg2->getValue());   break;
	    case RETURN_ROUTINE:
		   Return(arg1->getValue());  break;
	}
    delete internalStatement;
}



/*ROBOT's commands */

void Robot::shoot()
{
	if (cannon->shoot())
		MyEnergy -=  MISSILE_SHOOT_ENERGY;
}


void Robot::print(string str)
{
  fprintf(logFile,"%s\n",str.c_str());
}

void Robot::print(float value)
{
  fprintf(logFile,"%g\n",value);
}


void Robot::Return(float value)
{
  cpu->setResult(value);
}

//targetDetected - launch event
void Robot::targetDetected()
{
  cpu->targetDetected();
#ifdef _DEBUG
  printf("DEBUG:Robot %d detected target! \n",robotNumber+1);
#endif
}

//collisionDetected - launch event
void Robot::collisionDetected()
{
  cpu->collisionDetected();
#ifdef _DEBUG
  if (engine->getCollideWall())
	  printf("DEBUG:Robot %d collided wall\n",robotNumber+1);
  else
	  printf("DEBUG:Robot %d collided robot\n",robotNumber+1);
#endif
}

