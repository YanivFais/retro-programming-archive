/*****************************************************************************
 * Simulation.cpp: implementation of the Simulation class.                   *
 * this class deals with the whole simulation of the robot's                 *
 *****************************************************************************/

#include "Simulation.h"
#include "Positions.h"
#include "RSException.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>


/**************************** PUBLIC ****************************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// basic constructor
Simulation::Simulation()
{
   // Seed the random-number generator with current time so that
   // the numbers will be different every time we run.
	srand( (unsigned)time( NULL ) );

#ifdef _DEBUG // but in debug mode make each run the same....
    srand(DEBUG_SRAND_INIT); 
#endif

    debug = step = false;
	fastMode =  true;
	winner = ILLEGAL_POSITIVE;
    logFile = stdout;
	robotsNumber = living = 0;
	reset();
}

//destructor
Simulation::~Simulation()
{
	freeMemory();
}

/* setMode - set simulation variables                                        *
 * arguments : mode - mode type                                              *
 *             debugFile - log file for output                               *
 *             graphics - should grpahics be shown                           *
 *             times - simulation times                                      */
void Simulation::setMode(int mode,FILE * debugFile,bool graphics,int times)
{
    logFile = debugFile;
	simulationTimes = times;
	this->graphics = graphics;
	switch (mode) {
	default:
	case	0               : fastMode = true;     break;
    case	STEP_MODE       : step = debug = true; break;
	case	TOURNAMENT_MODE : fastMode = false;    break;
	case    DEBUG_MODE      : debug = true;        break;
	case	DEFAULT_MODE    : fastMode = true;     break;
	}
}




// launch simulation
void Simulation::go()
{
	GRRobotPosition robots[MAX_ROBOTS]; // for graphics
	GRMissilePosition missiles[MAX_ROBOTS];

	int wins[MAX_ROBOTS] = {0}; // robot's wins*/
	fprintf(logFile, // headline
		"************************************ - RobSim - **");
	fprintf(logFile,"*****************************\n");
	
	try {
	  do { // go over tournament times ( or 1 if no tournament)
	    reset();  // reset "game"
  	    do {
	       if (graphics) {
             getRobotsData(robots);
             int numMissiles = getMissilesData(missiles);
             RenderBoard(robots, living , missiles, numMissiles);
		   }
	       makeMove(); // make one turn

#ifdef _DEBUG // abort game if exceded max turns in debug mode
		   if (turn>MAX_TURNS_DEBUG)
			   living=0;
#endif

		} while (living>1); // "game" over
	    if (winner!=ILLEGAL_POSITIVE)
	      wins[winner]++;
	    simulationTimes--;
	  } while (simulationTimes>0); //"simulation over"
	} catch (RSException * error) {
		freeMemory();
		throw (error);
   	}
	if (!fastMode) // tournament -  print results
      for (int robot=0;robot<robotsNumber;robot++) 
	    printf("Robot %d,%s, Won %d times, score: %d\n",
		  robot+1,names[robot],wins[robot],points[robot]);
}

/* addRobot - add a robot to the simulation                                  *
 * arguments : fileName - robot's file                                       *
 *             dFile - output log file                                       *
 * return : false for error                                                  */
bool Simulation::addRobot(char *fileName)
{
  if (robotsNumber+1>MAX_ROBOTS) 
	  throw (new RSException(fileName,ERR_2MANY));
  Robot * tRobot = new Robot(fileName,robotsNumber,logFile,this);
  // get caught before \/ if error
  RSMallocAssert((void*)tRobot);
  // make more room in all robot related databases 
  robots.push_back(tRobot);
  missiles.push_back(NULL);
  names.push_back(fileName);
  livingRobot.push_back(true);
  points.push_back(0);
  locations.updatePosition(robotsNumber,robots[robotsNumber]->getRobotX(),
	                      robots[robotsNumber]->getRobotX());
  robotsNumber++;
  return true;
}



/* addMissile - adds a new missile to simulation                            *
 * arguments : x,y - position of missile                                    *
 *             heading - missile's angle                                    *
 *             number - robot's number which this missile belongs to        */
void Simulation::addMissile(float x, float y, float heading, int number)
{
    missiles [number] = new Missile(x,y,normalAngle(heading),
		                            number+MAX_ROBOTS,this);
    RSMallocAssert((void*)missiles[number]);
}

/* detectCollision - detect collision as of locations (childs uses this)     *
 * find if from (Sx,Sy) to (Ex,Ey) there is a collision                      *
 * arguments : Sx,Sy - start point coordinates                               * 
 *             (after will be changed to collide point)                      *
 *             Ex,Ey - end point coordinated                                 *
 *             object - type of object in test                               *
 *             size - size of object in test                                 *
 *  return : object hitted - robot+1 or -(missile+1)                         */
int Simulation::detectCollision(float &Sx, float &Sy, float Ex, float Ey,
								int object,int size)
{
	return locations.detectCollision(Sx, Sy, Ex, Ey,object,size);
}

/**************************** PRIVATE ****************************************/

/* makeMove - make one whole move                                            *
 * return : void                                                             */
void Simulation::makeMove()
{
	if (debug) {
		fprintf(logFile,
		"*******************************  Turn %6d  ",turn);
		fprintf(logFile,"*********************************\n");
	}
	turn++;
	int r;
	for (r=0;r<robotsNumber;r++)
		if (livingRobot[r]) {
 		  const char * debugStr = robots[r]->makeMove();
          if (debug) {// print text line in debug or step...
	           fprintf(logFile,"%d,%-14s:%s",r+1,names[r],debugStr);
		    if (step)
			    while ((getchar()) !='\n');
		    else if (debug)
			    fprintf(logFile,"\n"); // close line...
		  }
		}
    missilesPlayTurn();
	updateLiving();
	updateLocations();
}













//updateLiving - update living robots
void Simulation::updateLiving()
{
  int bodyCount=0; // counts how many died this turn..
  for (int r=0;r<robotsNumber;r++)
	  if (livingRobot[r])
		  if ((robots[r])->isDead()) {
			  points[r]+=sqr(robotsNumber-living+1);
			  livingRobot[r] = false;
			  bodyCount++;
			  if (fastMode)
				  fprintf(logFile,"Robot %d is out of the game\n",r+1);
		  }
  living-=bodyCount; // ensures that if two robots dies the same 
  // turn they'll get the same points
  if ((living)<=1) // detect winner
	  for (int i=0;i<robotsNumber;i++)
		  if (!robots[i]->isDead()) {
			winner = i;
			points[i]+=sqr(robotsNumber-living+1);
			if (fastMode)
				  fprintf(logFile,"Robot %d won\n",winner+1);
		  }
}

//updateLocations - update the positions
void Simulation::updateLocations()
{
	int r;
	for (r=0;r<robotsNumber;r++) {
       if (livingRobot[r])
		   locations.updatePosition(r,
		     robots[r]->getRobotX(),robots[r]->getRobotY());
	   else
		   locations.updatePosition(r); // no robot
       if (missiles[r])
		   locations.updatePosition(r+MAX_ROBOTS,
		     missiles[r]->getX(),missiles[r]->getY());
	   else
		   locations.updatePosition(r+MAX_ROBOTS); //no missile
	}
}

//getRobotsData - get the robots data for graphics
void Simulation::getRobotsData(GRRobotPosition robotsData[])
{
  for (int r=0,i=0;r<robotsNumber;r++)
	  if (livingRobot[r]) 
		  robots[r]->getData(robotsData[i++]);
}

//getRobotsData - get the missiles data for graphics
int Simulation::getMissilesData(GRMissilePosition missilesData[])
{
  int m,i=m=0;
  for (;m<robotsNumber;m++)
	  if (missiles[m]) {
		  missilesData[i].x = missiles[m]->getX();
		  missilesData[i].y = missiles[m]->getY();
		  i++;
	  }
  return i;
}





//missilesPlayTurn - play turn with the missiles
void Simulation::missilesPlayTurn()
{
   for (int m=0;m<robotsNumber;m++)
	   if (missiles[m]) {
		   if (int mh=missiles[m]->makeMove()) { // missile hit
		      if (mh>0 && mh!= WALL) 
				  if (livingRobot[mh-1]) // hit robot,let robot know!
					  robots[mh-1]->missileHit();
			  else if (mh<0) // hit missile - kill other missile
				if (missiles[-(mh+1)]) {
				  delete missiles[-(mh+1)];
				  missiles[-(mh+1)] = 0;
				  if (livingRobot[-(mh+1)])
					  robots[-(mh+1)]->missileDead();
				} 
				if (mh!=0) { // some hit - kill missile
				  delete missiles[m];
				  missiles[m] = 0;
				  if (livingRobot[m]) // let owner know...
					  robots[m]->missileDead();
			  }
		   }
	   }
}

// reset - set values for new simualation
void Simulation::reset()
{
  winner = ILLEGAL_POSITIVE;
  locations.reset();
  for (int i=0;i<robotsNumber;i++) { 
      robots[i]->reset();
	  if (missiles[i]) {
		  delete (missiles[i]);
		  missiles[i]=NULL;
	  }
	  else
	    missiles[i] = NULL;
	  livingRobot[i] = true;
  }
  living = robotsNumber;
  turn = 1;
}


// freeMemory - release memory and close log
void Simulation::freeMemory()
{
   	for (int i=0;i<robotsNumber;i++)
	{
	   if (robots[i])
	  	  delete robots[i];
	   if (missiles[i])
		  delete missiles[i];
	}
	robotsNumber = 0;
	fclose(logFile);
}
