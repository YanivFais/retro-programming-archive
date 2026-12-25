/*
 * This file defines the configuration of the simulation
 * General parameters of the simulation, like board size
 * Output formats
 * Robot charactereistics
 * missile characteristics
 */

#ifndef __SIMCONFIG_H
#define __SIMCONFIG_H

/*
 * General simulation parameters
 */
#define BOARD_SIZE 400          /* 
                                 * The battlefield is
                                 *  BOARD_SIZE x BOARD_SIZE.
                                 */

#define MAX_ROBOTS 8            /*
                                 * Maximum number of robots in a single
                                 * simulation.
                                 */

/*
 * Robot Characteristics
 */
#define ROBOT_WIDTH 27          /*
                                 * A robot is ROBOT_WIDTH x ROBOT_WIDTH
                                 * square (in grid units).
                                 */

#define ROBOT_ENERGY 25         /* Initial energy of a robot */

#define ROBOT_ACCELERATION 3    /* Mesured in "Units^2/clock ticks"
				 * How to compute the speed:
				 *
				 * Speed = 0
				 *
				 * for every clock tick
				 *   Speed += ROBOT_ACCELERATION
				 */

#define ROBOT_TURN_SPEED 30     /* Degrees / clock ticks */
#define CANNON_TURN_SPEED 120   /* Degrees / clock ticks */
#define RADAR_TURN_SPEED 180    /* Degrees / clock ticks */

/*
 * Missile Characteristics
 */
#define MISSILE_WIDTH 5         /*
                                 * A missile is MISSLE_WIDTH x MISSLE_WIDTH
                                 * square (in grid units).
                                 */

#define MISSILE_SHOOT_ENERGY 1  /* Shooting a missile cost this amount
                                 * of energy.
                                 */

#define MISSILE_HIT_ENERGY 5    /* A robot that is hit by a missle
                                 * looses this amount of energy.
                                 */

#define MISSILE_SPEED 35        /* in units / clock tick */

#endif /* __SIMCONFIG_H */
