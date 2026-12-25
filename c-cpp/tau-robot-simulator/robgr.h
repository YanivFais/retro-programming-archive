#ifndef __ROBGR_H
#define __ROBGR_H

/*
 * Description:
 *   This module renders the current state of the board
 *   on screen using openGl and the Glut libraries.
 *
 * To use this module, you should:
 *   call InitRobGr to initialize the system
 *   Call RenderBoard, whenever you wish to update the screen.
 *
 * Linux: link with the glut and opengl libraries -lglut -lGLU -lGL
 */

#ifdef __cplusplus
extern "C" {
#endif


/*
 * Robot position parameters
 * All angles are in degrees
 * position is in the range of [0, board_units] where board_units
 *  was specified in InitRobGr().
 */
typedef struct 
{
    double x,y;
    double cannon_angle;
    double radar_angle;
    double robot_angle;
    int index;           /* 
                          * The robot number, to give it correct color
                          * The index is in the range of [0,7]
                          */
} GRRobotPosition;

typedef struct
{
    double x,y;
} GRMissilePosition;

typedef void (*t_program_start)();

/*
 * initialization of the RobGr library
 * Input:
 *      screen_width, screen_height - size of phisical screen in pixels
 *      robot_width   - size of a robot in board units
 *      missile_width - size of a missile in board units
 *      board_units   - Number of units on the board
 *      start         - a function that will be called immediately after
 *                      the graphics is initialized
 */
void InitRobGr(
    int screen_width,
    int screen_height,
    double robot_width, 
    double missile_width, 
    double board_units,
    t_program_start start);

/*
 * This routine is called by the user at every clock tick, to 
 * draw the robots and missiles on the screen.
 *
 * Input:
 *   GRRobotPosition   - An array of robots parameters
 *   num_robots        - the size of the above array
 *   GRMissilePosition - An array of missile parameters
 *   num_missiles      - size of the above array
 */
void RenderBoard(
    GRRobotPosition robots_position[],
    int num_robots,
    GRMissilePosition missiles_position[],
    int num_missiles);

#ifdef __cplusplus
}
#endif

#endif /* __ROBGR_H */
