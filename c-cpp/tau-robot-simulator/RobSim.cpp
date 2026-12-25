/***********************************************************************
 *                            RobSim - main                            *
 *                             created by :                            *
 *        Yaniv Fais                                                   *
 ***********************************************************************/
          
#include "Simulation.h"

#include <stdio.h>
#include "robgr.h"
#include "robsdefs.h"
#include "RSException.h"

    Simulation simulation; 

	bool setOptions(int ,char **,int&);
    int addRobots(int ,char **,int);
	void goGraphicsHelper();

/* main - robsim main function - dispatched from command line */
int main(int argc, char** argv)
{
    bool graphics=false; // graphics indicator
	int count=0; // line arguments index
	try {
	  graphics = setOptions(argc,argv,count);
	  if (!addRobots(argc,argv,count))
	  	  throw (new RSException(argv[0],ERR_CMDLN,0,argv[count]));
      if (graphics)
          InitRobGr(BOARD_SIZE, BOARD_SIZE, ROBOT_WIDTH, MISSILE_WIDTH,
		            BOARD_SIZE, goGraphicsHelper);
	  else simulation.go();
	}
	catch (RSException * error) {
		error->print();
		delete error;
		return false;
	}
	return true;
}


/* addRobots - add a robots files to the simulation                    *
 * arguments : argc - command line arguments count                     *
 *             argv - command line strings                             *
 *             count - index to start parse at argv                    *
 * return : false for error or number of files inserted                */
int addRobots(int argc,char **argv,int count)
{
	for (int i=count;i<argc;i++) {
	  if (!simulation.addRobot(argv[i])) 
	  	return false;
	}
	return (argc-count);
}

// goGraphicsHelper - helper function for graphics simulation 
void goGraphicsHelper ()
{
	simulation.go();
	exit(0);
}








/* setOptions - parse the command call modes                           *
 * arguments : argc - command line arguments count                     *
 *             argv - command line strings                             *
 *             count - set to the end of the modes                     *
 * return : graphics mode ,throws exception i error                    */
bool setOptions(int argc,char **argv,int&count)
{
	FILE * logFile = stdout; // log file
	bool done = false, // options complete indicator
		graphics=false; // graphics options
	int options = 0; // simulation options
	int times=1,i; // simulation times
	
	if (argc==1) // no arguments
	  	  throw (new RSException(argv[0],ERR_CMDLN,0,argv[count]));
	
	for (i=1;i<argc && !done;i++) {
		if ( !strcmp(argv[i],"-s") && !options)  // step
			options = STEP_MODE;
		else if ( !strcmp(argv[i],"-t") && !options)  { // tournament
			options = TOURNAMENT_MODE;
			if (argc <= ++i)
				throw (new RSException("",ERR_CMDLN,0,argv[i-1]));
			times = atoi(argv[i]);
			if (times<=0) 
				throw (new RSException("",ERR_TTIMES,times));
		}
		else if ( !strcmp(argv[i],"-d") && !options) { // debug
			options = DEBUG_MODE;
			if ( argc<=++i || !(logFile=fopen(argv[i],"w+")) ) 
				throw (new RSException(argv[i],ERR_LFILE));
		}
		else if ( !strcmp(argv[i],"-v") ) // graphics
			graphics = true;

#ifdef _DEBUG //another option - debug to screen.....
		else if ( !strcmp(argv[i],"-ds") && !options) {
			options = DEBUG_MODE;
			logFile = stdout;
		}
#endif // _DEBUG

		else done = true; // completed options
	}
	count = (done) ? i-1 : i; // advance as many tokens read
	if (!options)
		options = DEFAULT_MODE; // default fast mode
    simulation.setMode(options,logFile,graphics,times);
	return graphics;
}
