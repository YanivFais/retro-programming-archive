/****************************************************
 * Cannon.h: interface for the Cannon class.        *
 *  a class handling with robot's cannon            *
 ****************************************************/

#if !defined(_CANNON_H)
#define _CANNON_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Cannon;

#include "RobotTurningUnit.h"
#include "Missile.h"
#include "Robot.h"
#include "simconfig.h"
#include "robsdefs.h"


class Cannon : public RobotTurningUnit  
{

private:
	bool missileInAir; // indicator for missile already in air...
	bool shooting; // if the cannon should shoot at next run

public:

    Cannon(Robot * owner,float **gVars);   
	virtual ~Cannon();

	// command
	int shoot();

	// sets mode..
	void missileDead() { missileInAir = false; } // kill missile

	// runnable code
    void makeMove();
	void reset();
};

#endif // !defined(_CANNON_H)
