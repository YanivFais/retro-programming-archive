/*************************************************************
 * RobotUnit.cpp: implementation of the RobotUnit class.     *
 * a class handling with a robot unit as virtual             *
**************************************************************/


#include "RobotUnit.h"
#include "robsdefs.h"



/**************************** PUBLIC **************************/

///////////////////////////////////////////////////////////////
// Construction/Destruction
///////////////////////////////////////////////////////////////


// basic constructor
RobotUnit::RobotUnit(Robot * p)
{
  idle = true;
  owner = p;
}



// destructor
RobotUnit::~RobotUnit()
{

}


