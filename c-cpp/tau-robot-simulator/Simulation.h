/***************************************************************************
 * Simulation.h: interface for the Simulation class.                       *
 * this class deals with the whole simulation of the robot's               *
 ***************************************************************************/
#if !defined(_SIMULATION_H__)
#define _SIMULATION_H__
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class Simulation;

#include "robgr.h"
#include "Robot.h"
#include "Missile.h"
#include "Positions.h"
#include "simconfig.h"
#include "robsdefs.h"
#include <stdio.h>
#include <vector>

using namespace std ;

class Simulation  
{
private:
	Positions locations; // positions
	vector<Robot *> robots;;  // the robots in the simulation
	vector<bool> livingRobot; //living robot's
	vector<Missile *> missiles;  // the missile in the simulation

	vector<char *> names;; // robot's file names
	vector<int> points; // robot's points
	FILE * logFile; // output file for debug
	int winner; // game winner
	int robotsNumber, // number of robot's
		living; //living robots
	int turn; // turn number
    
	int simulationTimes;

	bool debug; // debug mode ?
	bool step; // step mode ?
	bool fastMode; // are we in fastMode
	bool graphics; // show graphics ?

	void missilesPlayTurn();
	void updateLocations();
	void updateLiving();
	void freeMemory();

	void reset();
	void getRobotsData(GRRobotPosition robotsData[]);
	int getMissilesData(GRMissilePosition missilesData[]);
	void makeMove();

public:
	Simulation();
    virtual ~Simulation();
	void go();
	bool addRobot(char * filename);
	void addMissile(float x,float y,float heding,int number);
	void setMode(int mode,FILE * debugFile,bool graphics,int times=1);
    int detectCollision(float &Sx, float &Sy, float Ex, float Ey,int object,int size);
};
#endif // !defined(_SIMULATION_H__)
