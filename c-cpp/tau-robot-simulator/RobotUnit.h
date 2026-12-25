/*************************************************************
 * RobotUnit.h: interface for the RobotUnit class.           *
 * a class handling with a robot unit as virtual             * 
 *************************************************************/


#if !defined(ROBOTUNIT_H)
#define ROBOTUNIT_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class RobotUnit;
class Robot;


//#include "Robot.h"





class RobotUnit  
{

protected:
	bool idle; // idle indicator
	Robot * owner; // pointer to parent

public:
	
    RobotUnit(Robot * p);
	virtual ~RobotUnit();

    // data giver
	bool getIdle() { return idle; }
};




#endif // !defined(ROBOTUNIT_H)
