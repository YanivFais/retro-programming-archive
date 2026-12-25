/***************************************************************************
 * robsdefs.h: interface for  project definitions                   .      *
 * defines here all general definitions of types                           *
 ***************************************************************************/

#ifndef _ROB_SIM_DEFINITIONS__H
#define _ROB_SIM_DEFINITIONS__H

#include "simconfig.h"
#include <stddef.h>

// parsing conventions
#define MAXLINE 1024 
#define EOLN '\n'
#define TAB '\t'
#define EOLNCR '\r' 

// types of lines in an input file
#define ROUTINE_START 1
#define USER_FUNCTION_CALL 2
#define ASSIGN_LOCAL_VAR 3
#define ASSIGN_GLOBAL_VAR 4
#define CONDITIONAL 5
#define CONDITIONAL_ELSEIF 6
#define CONDITIONAL_ELSE 7
#define CONDITIONAL_END 8
#define WHILE_LOOP 9
#define WHILE_LOOP_END 10
#define ROUTINE_END 11
#define USER_ROUTINE_CALL 12
////////////////////////

// types of robot's varialbes number in global map
#define TARGET_DISTANCE_NUMBER 0
#define TARGET_HEADING_NUMBER 1
#define TARGET_X_NUMBER 2
#define TARGET_Y_NUMBER 3
#define IS_TARGET_WALL_NUMBER 4
#define IS_TARGET_ROBOT_NUMBER 5
#define ROBOT_HEADING_NUMBER 6
#define CANNON_HEADING_NUMBER 7
#define ROBOT_X_NUMBER 8
#define ROBOT_Y_NUMBER 9
#define RADAR_HEADING_NUMBER 10
#define COLLIDE_WALL_NUMBER 11
#define COLLIDE_ROBOT_NUMBER 12
#define MY_ENERGY_NUMBER 13
#define FALSE_NUMBER 14
#define TRUE_NUMBER 15
#define INTERNAL_VARS 16
/////////////////////////////////

//definitions of operators as integers
#define PLUS 1
#define MINUS 2
#define MULT 3
#define DIV 4
#define SMALL 5
#define LARGE 6
#define SMALL_OR_EQUAL 7
#define LARGE_OR_EQUAL 8
#define EQUAL 9
#define NOT_EQUAL 10
//////////////////




// non-user routines as numbers
#define SCAN_ROUTINE 1
#define SHOOT_ROUTINE 2
#define FORWARD_ROUTINE 3
#define STOP_ROUTINE 4
#define TURN_LEFT_ROUTINE 5
#define TURN_RIGHT_ROUTINE 6
#define TURN_TO_ROUTINE 7
#define CANNON_LEFT_ROUTINE 8
#define CANNON_RIGHT_ROUTINE 9
#define RADAR_LEFT_ROUTINE 10
#define RADAR_RIGHT_ROUTINE 11
#define CANNON_TURN_TO_ROUTINE 12
#define RADAR_TURN_TO_ROUTINE 13
#define CLEAR_COLLIDE_ROUTINE 14
#define BLOCK_ROUTINE 15
#define PRINT_ROUTINE 16
#define REGISTER_IDLE_ROUTINE -1  // argument is a routine
#define REGISTER_MISSILE_ROUTINE -2 // two arguments,one in a routine
#define REGISTER_COLLISION_ROUTINE -3 // two arguments,one in a routine
#define REGISTER_TARGET_DETECT_ROUTINE -4 // two arguments,one in a routine
#define RETURN_ROUTINE 17
/////////////

// mathemathical function types as numbers
#define Tsin 1
#define Tcos 2
#define Ttan 3
#define Tasin 4
#define Tacos 5
#define Tatan 6
#define Tsqrt 7
#define Tround 8
#define Trandom -1 //two arguments !

#if (!defined M_PI)
  #define M_PI        3.14159265358979323846 
#endif

/////////////////////

// event definition
#define IDLE_EVENT 0
#define MISSILE_EVENT 1
#define COLLISION_EVENT 2
#define TARGET_EVENT 3
#define NUM_EVENTS 4
#define IDLE_PRIORITY -1
#define NO_EVENT -2
#define GREATEST_PRIORITY 1.0

//statement types
#define ASSIGNMENT_STATEMENT 1
#define CONDITIONAL_STATEMENT 2
#define FUNCTION_CALL_STATEMENT 3












//error types
#define ERR_MALLOC 1 // memory allocation
#define ERR_MALLOC1 2 // same but in "run" mode
#define ERR_ENDIF 3 // endif with no if
#define ERR_ENDWHILE 4 // endwhile with no while
#define ERR_ROUTINEEND 5 // bad routine end }
#define ERR_STAT 6 // nad routine start {
#define ERR_EQUAL 7 // expection =
#define ERR_ROUTINE 8 // redifintion of routine  
#define ERR_ELSIF 9 // else if with no if
#define ERR_ELIF 10 // else with no if
#define ERR_VAR 11 // bad variable
#define ERR_CBRACK 12 // no (
#define ERR_PSIK 13 // no ,
#define ERR_OBRACK 14 // no (
#define ERR_RO_VAR 15 // assignment to read only variable
#define ERR_STRTFUNC 16 // bad function start
#define ERR_FOPEN 17 // unable to open file
#define ERR_NOT 18 // expectiog = after !
#define ERR_NOPU 19 // no powerUp routine in robot
#define ERR_NAME 20 // illegal name
#define ERR_EXP 21 // bad expression 
#define ERR_SEXP 22 // expection simple expression only
#define ERR_SYNT 23 // bad syntax
#define ERR_CUR_BRACK 24 // mysmatch {
#define ERR_FUNCDEF 25 // bad func definition
#define ERR_EVAR 26 // bad varialbe (not simple)
#define ERR_EASGN 27 // bad assignment
#define ERR_2MANY 28 // 2 many robots (run time)
#define ERR_CMDLN 29 // bad command line
#define ERR_LFILE 30 // bad log file
#define ERR_TTIMES 31 // tournament times is illegal number
#define ERR_REGPRIOR 32 // registerXXX in illegal priority
////////

// extra numbers
#define WALL MAX_ROBOTS*2+1
#define MAX_ANGLE 1E6
#define MOVING -1
#define ILLEGAL_POSITIVE -1

//evnet run return types
#define USER_FUNCTION 1

//general hash code for string
#define STRING_PRIME_NUMBER 1299827 // the 100,000th prime. why not :-)

//simulation modes
#define STEP_MODE 1
#define TOURNAMENT_MODE 2
#define DEBUG_MODE 3
#define DEFAULT_MODE 4

// general _DEBUG options
#define MAX_TURNS_DEBUG 10000
#define DEBUG_SRAND_INIT 12345

//extra func..
#define sqr(x) ((x)*(x))

#endif
