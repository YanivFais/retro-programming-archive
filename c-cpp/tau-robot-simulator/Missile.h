/***********************************************************
 * Missile.h: interface for the Missile class.             *
 * a class dealing with the actual  missile                *
 ***********************************************************/

#if !defined(_MISSILE_H)
#define _MISSILE_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Missile;

#include "Simulation.h"
#include "robsdefs.h"


class Missile  
{

private:
	float x,y,heading; // missile point,direction 
	int number; // index 
	Simulation * owner;

public:

    Missile(float x,float y,float heading,int number,Simulation * owner);
	virtual ~Missile();

	// data givers
	float getY() {return y;};
	float getX() {return x;};

	// run code
	int makeMove();


};

#endif // !defined(_MISSILE_H)
