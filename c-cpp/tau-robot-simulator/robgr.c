/*
 * Graphic module for the RobSim Project
 *
 * See the .h file for more information on how to use this library
 *
 * Changes:
 *
 * When       What
 * ---------  ----------------------------------------------------
 * 14-apr-02  Render using display lists
 * 14-apr-02  Added an index field to the GRRobotPosition structure
 *            so that robots have different colors.
 * 20-apr-02  Fixed bug with Linux compatability
 *
 *
 * Todo:
 *  - Side view mode and overview mode
 *  - Smaller objects
 */
#include <GL/glut.h>
#include <GL/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "robgr.h"

static float body_vertices[][3] = {
    {0.788723, -1.208953, -0.135507},
    {-0.534472, 0.081036, -0.337877},
    {-0.422047, 1.998475, -0.141586},
    {0.526745, -1.929151, 0.335469},
    {0.608072, -2.156522, -0.405454},
    {0.553091, 1.916023, -0.189002},
    {0.958716, -1.972963, -0.303543},
    {-0.431122, 1.995982, 0.142143},
    {0.965826, -1.954483, 0.301709},
    {0.745151, -2.109288, -0.231559},
    {0.710186, 1.761795, 0.239235},
    {0.998672, 1.168236, 0.189137},
    {0.538476, 0.089481, -0.335515},
    {0.395479, 1.998747, -0.133938},
    {-0.707576, 1.763960, 0.238302},
    {-0.524359, 0.109024, 0.335150},
    {-0.542154, -0.603076, -0.332386},
    {-0.607656, -2.155746, 0.444144},
    {-0.708673, 1.763041, -0.238579},
    {-0.862471, -2.011737, -0.250290},
    {0.999686, 0.558823, -0.131881},
    {-0.998852, 0.558245, -0.132300},
    {-0.998945, 1.167617, 0.188917},
    {0.995186, -0.249976, -0.342032},
    {-0.549058, -1.937455, 0.330231},
    {0.998180, 0.560786, 0.132665},
    {-0.936658, 1.508400, 0.283519},
    {0.529213, 0.129402, 0.330423},
    {-0.524479, 1.426358, 0.333182},
    {-0.970451, -1.941922, 0.298165},
    {0.996824, -0.250000, 0.338373},
    {0.998979, -1.061713, 0.132214},
    {0.788204, 0.702786, 0.136179},
    {-0.783679, -1.251194, -0.139931},
    {0.515073, 1.404761, 0.337436},
    {-0.937594, 1.507472, -0.283377},
    {0.998864, 1.186460, -0.192795},
    {-0.999415, -1.066816, 0.131877},
    {1.001234, -1.639070, -0.170496},
    {-0.518080, 1.427009, -0.332575},
    {0.427159, 1.996280, 0.143777},
    {0.936068, 1.508950, -0.283611},
    {0.788204, 0.702784, -0.136179},
    {-0.525598, -1.930343, -0.336035},
    {-0.998529, 1.187545, -0.193130},
    {-0.740375, -2.109517, -0.236590},
    {-0.788204, 0.702785, -0.136179},
    {-0.614517, -2.155421, -0.403155},
    {-0.783679, -1.251193, 0.139931},
    {0.937973, 1.507079, 0.283320},
    {0.612209, -2.155273, 0.444685},
    {-1.001027, -1.616186, 0.166228},
    {0.542154, -0.603075, 0.332386},
    {0.998902, -1.058522, -0.132218},
    {-0.998039, -1.057947, -0.132658},
    {-0.995820, -0.250000, -0.341853},
    {-0.999583, 0.555807, 0.132007},
    {-0.996113, -0.281144, 0.339293},
    {0.737003, -2.107791, 0.278967},
    {-0.960850, -1.970132, -0.303520},
    {-1.001588, -1.637181, -0.169969},
    {0.514344, 1.414572, -0.333521},
    {-0.743109, -2.109648, 0.277118},
    {0.541845, -1.936502, -0.334452},
    {0.863164, -2.011931, -0.251425},
    {-0.538827, -0.597772, 0.334153},
    {1.001359, -1.614800, 0.165807},
    {-0.788204, 0.702786, 0.136179},
    {0.521335, -0.617449, -0.334300},
    {0.783679, -1.251193, 0.139931},
};
static int n_body_vertices = sizeof(body_vertices) / sizeof(float[3]);

static int body_faces[] = {
3, 35, 44, 26, 
3, 64, 45, 19, 
3, 65, 57, 37, 
3, 25, 30, 31, 
3, 68, 0, 63, 
3, 5, 18, 2, 
3, 44, 46, 21, 
3, 46, 35, 39, 
3, 1, 21, 46, 
3, 41, 5, 10, 
3, 66, 53, 31, 
3, 38, 53, 66, 
3, 40, 2, 7, 
3, 58, 9, 64, 
3, 54, 21, 55, 
3, 16, 54, 55, 
3, 16, 43, 33, 
3, 58, 50, 9, 
3, 1, 68, 63, 
3, 15, 67, 56, 
3, 1, 61, 12, 
3, 0, 38, 6, 
3, 68, 23, 53, 
3, 34, 3, 52, 
3, 15, 57, 65, 
3, 7, 14, 40, 
3, 37, 57, 56, 
3, 12, 61, 42, 
3, 34, 52, 27, 
3, 42, 61, 41, 
3, 69, 3, 8, 
3, 52, 31, 30, 
3, 53, 20, 31, 
3, 65, 48, 24, 
3, 1, 12, 68, 
3, 12, 23, 68, 
3, 1, 63, 43, 
3, 35, 26, 14, 
3, 36, 11, 20, 
3, 52, 3, 69, 
3, 62, 45, 47, 
3, 39, 35, 18, 
3, 61, 5, 41, 
3, 12, 20, 23, 
3, 44, 21, 56, 
3, 64, 9, 45, 
3, 63, 59, 43, 
3, 1, 39, 61, 
3, 34, 27, 32, 
3, 38, 0, 53, 
3, 11, 25, 20, 
3, 11, 32, 25, 
3, 35, 14, 18, 
3, 7, 2, 18, 
3, 62, 29, 19, 
3, 7, 18, 14, 
3, 41, 10, 49, 
3, 40, 14, 10, 
3, 16, 55, 1, 
3, 51, 48, 37, 
3, 26, 44, 22, 
3, 64, 19, 59, 
3, 67, 28, 26, 
3, 27, 30, 25, 
3, 4, 17, 47, 
3, 59, 29, 60, 
3, 28, 34, 10, 
3, 69, 31, 52, 
3, 27, 25, 32, 
3, 67, 26, 22, 
3, 1, 43, 16, 
3, 0, 6, 63, 
3, 58, 8, 24, 
3, 48, 51, 24, 
3, 54, 56, 21, 
3, 6, 8, 64, 
3, 33, 43, 59, 
3, 62, 19, 45, 
3, 32, 49, 34, 
3, 4, 47, 45, 
3, 15, 56, 57, 
3, 69, 8, 66, 
3, 60, 37, 54, 
3, 6, 38, 8, 
3, 36, 20, 42, 
3, 41, 49, 36, 
3, 33, 59, 60, 
3, 4, 45, 9, 
3, 1, 55, 21, 
3, 5, 2, 13, 
3, 46, 44, 35, 
3, 42, 41, 36, 
3, 33, 54, 16, 
3, 58, 62, 17, 
3, 12, 42, 20, 
3, 28, 10, 14, 
3, 53, 0, 68, 
3, 5, 13, 40, 
3, 9, 50, 4, 
3, 58, 24, 62, 
3, 62, 24, 29, 
3, 62, 47, 17, 
3, 34, 24, 3, 
3, 34, 15, 65, 
3, 20, 53, 23, 
3, 40, 13, 2, 
3, 60, 54, 33, 
3, 60, 51, 37, 
3, 58, 17, 50, 
3, 29, 51, 60, 
3, 22, 56, 67, 
3, 32, 11, 49, 
3, 48, 65, 37, 
3, 4, 50, 17, 
3, 28, 67, 15, 
3, 39, 5, 61, 
3, 34, 65, 24, 
3, 34, 28, 15, 
3, 8, 58, 64, 
3, 39, 18, 5, 
3, 40, 10, 5, 
3, 59, 19, 29, 
3, 54, 37, 56, 
3, 44, 56, 22, 
3, 64, 59, 6, 
3, 51, 29, 24, 
3, 8, 38, 66, 
3, 3, 24, 8, 
3, 63, 6, 59, 
3, 1, 46, 39, 
3, 25, 31, 20, 
3, 49, 11, 36, 
3, 66, 31, 69, 
3, 28, 14, 26, 
3, 34, 49, 10, 
3, 52, 30, 27, 
};
static int body_faces_size = sizeof (body_faces) / sizeof (int);



static float cannon_vertices[][3] = {
    {0.105931, 2.227699, 0.538389},
    {0.137246, 2.227699, 0.471235},
    {0.118068, 2.227699, 0.399663},
    {0.057372, 2.227699, 0.357163},
    {-0.016443, 2.227699, 0.363621},
    {-0.068837, 2.227699, 0.416015},
    {-0.075295, 2.227699, 0.489830},
    {-0.032795, 2.227699, 0.550526},
    {0.038777, 2.227699, 0.569704},
    {0.105931, -0.074369, 0.538389},
    {0.137246, -0.074369, 0.471235},
    {0.118068, -0.074369, 0.399663},
    {0.057372, -0.074369, 0.357163},
    {-0.016443, -0.074369, 0.363621},
    {-0.068837, -0.074369, 0.416015},
    {-0.075295, -0.074369, 0.489830},
    {-0.032795, -0.074369, 0.550526},
    {0.038777, -0.074369, 0.569704},
    {0.029336, 2.227699, 0.461794},
    {0.029336, -0.074369, 0.461794},
    {0.426260, -0.421639, 0.662605},
    {0.426261, 0.430882, 0.662605},
    {-0.426260, 0.430882, 0.662605},
    {-0.426260, -0.421639, 0.662605},
    {0.255722, -0.251100, 0.426436},
    {0.255722, 0.260344, 0.426436},
    {-0.255722, 0.260344, 0.426436},
    {-0.255722, -0.251100, 0.426436},
    {0.000000, -0.275306, 0.294714},
    {-0.255722, 0.004622, 0.291629},
    {-0.000000, 0.284550, 0.294714},
    {0.255722, 0.004622, 0.291629},
    {-0.000000, 0.004622, 0.288933},
};
static int n_cannon_vertices = sizeof(cannon_vertices) / sizeof(float[3]);

static int cannon_faces[] = {
3, 18, 0, 1, 
3, 19, 10, 9, 
3, 18, 1, 2, 
3, 19, 11, 10, 
3, 18, 2, 3, 
3, 19, 12, 11, 
3, 18, 3, 4, 
3, 19, 13, 12, 
3, 18, 4, 5, 
3, 19, 14, 13, 
3, 18, 5, 6, 
3, 19, 15, 14, 
3, 18, 6, 7, 
3, 19, 16, 15, 
3, 18, 7, 8, 
3, 19, 17, 16, 
3, 8, 0, 18, 
3, 19, 9, 17, 
4, 0, 9, 10, 1, 
4, 1, 10, 11, 2, 
4, 2, 11, 12, 3, 
4, 3, 12, 13, 4, 
4, 4, 13, 14, 5, 
4, 5, 14, 15, 6, 
4, 6, 15, 16, 7, 
4, 7, 16, 17, 8, 
4, 9, 0, 8, 17, 
4, 20, 21, 22, 23, 
4, 24, 28, 32, 31, 
3, 20, 24, 31, 
3, 21, 25, 30, 
3, 22, 26, 29, 
3, 23, 27, 28, 
3, 24, 20, 28, 
3, 28, 20, 23, 
3, 29, 27, 23, 
3, 29, 23, 22, 
3, 30, 26, 22, 
3, 30, 22, 21, 
3, 31, 25, 21, 
3, 21, 20, 31, 
4, 27, 29, 32, 28, 
4, 26, 30, 32, 29, 
4, 25, 31, 32, 30, 
};
static int cannon_faces_size = sizeof (cannon_faces) / sizeof (int);

static float radar_vertices[][3] = {
    {0.719182, -1.481232, 0.854243},
    {0.449874, -1.333045, 0.803166},
    {0.653864, -1.481232, 0.976687},
    {0.458990, -1.333045, 0.773114},
    {0.368562, -1.526935, 0.788346},
    {0.453833, -1.333050, 0.734182},
    {0.275601, -1.481231, 1.091527},
    {0.732650, -1.481232, 0.716169},
    {0.423957, -1.333050, 0.697777},
    {0.397977, -1.615875, 0.788346},
    {0.415505, -1.601843, 0.788346},
    {0.378890, -1.333050, 0.684106},
    {0.423812, -1.585625, 0.788346},
    {0.353723, -1.533082, 0.214722},
    {0.340948, -1.333045, 0.694240},
    {0.153181, -1.481225, 1.026054},
    {0.316672, -1.333045, 0.714164},
    {0.331692, -1.578849, 0.788346},
    {0.299331, -1.333050, 0.749399},
    {0.104254, -1.481233, 0.525614},
    {0.413768, -1.481231, 1.105147},
    {0.301868, -1.333045, 0.788589},
    {0.344079, -1.481233, 0.397559},
    {0.321531, -1.333050, 0.822584},
    {0.335869, -1.553766, 0.214722},
    {0.407880, -1.536239, 0.788346},
    {0.378890, -1.576621, 0.732854},
    {0.391661, -1.527932, 0.788346},
    {0.394715, -1.333050, 0.844784},
    {0.025063, -1.481232, 0.785863},
    {0.341277, -1.543719, 0.788346},
    {0.429951, -1.333045, 0.827442},
    {0.378890, -1.570109, 0.765224},
    {0.355525, -1.333043, 0.842247},
    {0.412988, -1.540412, 0.214722},
    {0.346448, -1.606951, 0.788346},
    {0.692272, -1.481233, 0.583499},
    {0.425265, -1.564823, 0.214722},
    {0.384885, -1.525656, 0.214722},
    {0.370859, -1.619229, 0.788346},
    {0.423336, -1.587192, 0.214722},
    {0.604246, -1.481233, 0.476403},
    {0.414466, -1.603109, 0.214722},
    {0.481988, -1.481233, 0.411128},
    {0.400179, -1.614421, 0.214722},
    {0.377719, -1.619904, 0.214722},
    {0.546612, -1.481231, 1.064811},
    {0.419685, -1.550120, 0.788346},
    {0.211455, -1.481233, 0.437748},
    {0.356156, -1.613648, 0.214722},
    {0.065222, -1.481232, 0.918679},
    {0.342275, -1.601843, 0.214722},
    {0.038789, -1.481232, 0.647840},
    {0.425279, -1.567462, 0.788346},
    {0.332515, -1.580884, 0.214722},
};
static int n_radar_vertices = sizeof(radar_vertices) / sizeof(float[3]);

static int radar_faces[] = {
3, 1, 31, 32, 
3, 38, 25, 34, 
3, 32, 3, 1, 
3, 34, 47, 37, 
3, 32, 5, 3, 
3, 45, 24, 13, 
3, 13, 4, 38, 
3, 32, 8, 5, 
3, 26, 41, 36, 
3, 24, 30, 13, 
3, 32, 11, 8, 
3, 15, 43, 22, 
3, 45, 9, 39, 
3, 32, 14, 11, 
3, 15, 29, 50, 
3, 32, 16, 14, 
3, 15, 7, 36, 
3, 32, 18, 16, 
3, 7, 0, 26, 
3, 37, 47, 53, 
3, 32, 21, 18, 
3, 26, 46, 20, 
3, 32, 23, 21, 
3, 26, 19, 48, 
3, 15, 19, 52, 
3, 32, 33, 23, 
3, 26, 43, 41, 
3, 32, 28, 33, 
3, 45, 54, 24, 
3, 54, 17, 24, 
3, 32, 31, 28, 
3, 49, 35, 51, 
3, 33, 31, 1, 
3, 38, 27, 25, 
3, 33, 1, 3, 
3, 15, 22, 48, 
3, 33, 3, 5, 
3, 34, 25, 47, 
3, 45, 13, 38, 
3, 33, 5, 8, 
3, 37, 53, 12, 
3, 45, 39, 49, 
3, 33, 8, 11, 
3, 15, 48, 19, 
3, 47, 30, 17, 
3, 33, 11, 14, 
3, 2, 0, 15, 
3, 33, 14, 16, 
3, 24, 17, 30, 
3, 33, 16, 18, 
3, 15, 41, 43, 
3, 47, 4, 30, 
3, 33, 18, 21, 
3, 38, 4, 27, 
3, 33, 21, 23, 
3, 40, 12, 10, 
3, 15, 52, 29, 
3, 26, 29, 52, 
3, 15, 20, 46, 
3, 13, 30, 4, 
3, 26, 15, 50, 
3, 15, 36, 41, 
3, 33, 28, 31, 
3, 26, 0, 2, 
3, 45, 38, 34, 
3, 51, 17, 54, 
3, 45, 34, 37, 
3, 15, 46, 2, 
3, 26, 48, 22, 
3, 26, 52, 19, 
3, 26, 36, 7, 
3, 26, 50, 29, 
3, 45, 37, 40, 
3, 47, 12, 53, 
3, 26, 22, 43, 
3, 40, 10, 42, 
3, 45, 40, 42, 
3, 47, 10, 12, 
3, 37, 12, 40, 
3, 44, 9, 45, 
3, 45, 42, 44, 
3, 47, 9, 10, 
3, 42, 9, 44, 
3, 42, 10, 9, 
3, 45, 51, 54, 
3, 26, 6, 15, 
3, 15, 6, 20, 
3, 47, 39, 9, 
3, 26, 20, 6, 
3, 47, 27, 4, 
3, 49, 39, 35, 
3, 47, 17, 35, 
3, 26, 2, 46, 
3, 47, 35, 39, 
3, 45, 49, 51, 
3, 47, 25, 27, 
3, 15, 0, 7, 
3, 51, 35, 17, 
};
static int radar_faces_size = sizeof (radar_faces) / sizeof (int);



static float missile_vertices[][3] = {
    {-0.612372, 1.060660, -0.374268},
    {-0.612372, 1.060660, 0.374268},
    {0.000000, 0.000000, 0.748537},
    {-0.612373, -1.060660, 0.374268},
    {-0.612373, -1.060660, -0.374268},
    {-0.000000, 0.000000, -0.748537},
    {1.224744, -0.000001, -0.374268},
    {1.224744, -0.000001, 0.374268},
};
static int n_missile_vertices = sizeof(missile_vertices) / sizeof(float[3]);

static int missile_faces[] = {
3, 5, 0, 6, 
4, 6, 0, 1, 7, 
3, 7, 1, 2, 
3, 1, 3, 2, 
4, 0, 4, 3, 1, 
3, 4, 0, 5, 
3, 5, 6, 4, 
4, 4, 6, 7, 3, 
3, 3, 7, 2, 
};
static int missile_faces_size = sizeof (missile_faces) / sizeof (int);

/*
 * Display lists numbers
 */
enum {BODY_DL=1, CANNON_DL, RADAR_DL, MISSILE_DL};

/*
 * dimmensions and parameters of the different parts
 */
static float body_center_x = 0;
static float body_center_y = 0;
static float body_center_z = 0;
static float body_minx;
static float body_miny;
static float body_minz;
static float body_maxx;
static float body_maxy;
static float body_maxz;

static float cannon_center_x = 0;
static float cannon_center_y = 0.000245;
static float cannon_center_z = 1.407018;

static float radar_center_x = 0.378890;
static float radar_center_y = -1.564101;
static float radar_center_z = 0.765224;

static float missile_center_x = 0;
static float missile_center_y = 0;
static float missile_center_z = 0;
static float missile_minx;
static float missile_miny;
static float missile_minz;
static float missile_maxx;
static float missile_maxy;
static float missile_maxz;

static float robot_scale = 0.03;
static float missile_scale = 0.1;

static int screen_width;
static int screen_height;
static t_program_start startup_routine;

static const double objects_depth = -40.0;


/* GAME parameters */
static float _board_units;
static float _robot_width;
static float _missile_width;

/*------------- [ End of robot data ] ----------------*/

/*
 * Check for openGL error, if there was one, print it on the screen
 */
void checkgl()
{
    int e;

    e = glGetError();
    if (e != GL_NO_ERROR)
    {
        printf("Gl error: %x\n", e);
    }
}

/*
 * Compute the difference (direction) between two vectors
 */
void vecdiff(float v1[3], float v2[3], float diff[3])
{
    int i;
    for (i = 0; i < 3; ++i)
        diff[i] = v1[i]-v2[i];
}

/*
 * Normalize a vector
 */
void normalize(float v[3])
{
    float l = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

    assert(l>0);

    v[0] /= l;
    v[1] /= l;
    v[2] /= l;
}

/*
 * Compute the Cross product of two vectors
 * Return a normalized normal vector
 *
 * Input:
 *    v1, v2 - the vectors
 *    normal - return value
 */
void cross(float v1[3], float v2[3], float normal[3])
{
    normal[0] = v1[1]*v2[2] - v1[2]*v2[1];
    normal[1] = v1[2]*v2[0] - v1[0]*v2[2];
    normal[2] = v1[0]*v2[1] - v1[1]*v2[0];

    normalize(normal);
}

/*
 * Computes the center of the object, so it can be rotated
 * around it's center correctly.
 *
 * Input:
 *   vertices   - array of the vertices of the object
 *   n_vertices - size of the above array
 *   x,y,z      - returned center of the object
 */
void compute_object_center(
    float vertices[][3], 
    int n_verties,
    float* x,
    float* y,
    float* z)
{
    int i;
    *x = *y = *z = 0;
    for (i = 0; i < n_verties; ++i)
    {
        *x += vertices[i][0];
        *y += vertices[i][1];
        *z += vertices[i][2];
    }
    *x /= n_verties;
    *y /= n_verties;
    *z /= n_verties;
}

/*
 * Compute the bounding box of an object
 *
 * Input;
 *   vertices   - array of the vertices of the object
 *   n_vertices - size of the above array
 *   minx, miny, minz - lower left corner of the bounding box
 *   maxx, maxy, maxz - upper right corner of the bounding box
 *   
 */
void compute_object_boundig_box(
    float vertices[][3], 
    int n_verties,
    float* minx,
    float* miny,
    float* minz,
    float* maxx,
    float* maxy,
    float* maxz)
{
    int i;
    *minx = *miny = *minz = 1e8;
    *maxx = *maxy = *maxz = -1e8;
    for (i = 0; i < n_verties; ++i)
    {
        if (*minx > vertices[i][0]) *minx = vertices[i][0];
        if (*miny > vertices[i][1]) *miny = vertices[i][1];
        if (*minz > vertices[i][2]) *minz = vertices[i][2];
        if (*maxx < vertices[i][0]) *maxx = vertices[i][0];
        if (*maxy < vertices[i][1]) *maxy = vertices[i][1];
        if (*maxz < vertices[i][2]) *maxz = vertices[i][2];
    }
}

/*
 * Initialization of OpenGL
 * and parameters of the objects
 */
static void init (void)
{
    float body_width;
    float missile_width;

    static float l0pos[] = { 4, 7.0 ,5.0, 1};
    GLfloat spec[] = {0.3, 0.3, 0.3, 1};
    GLfloat ambient[] = {0,0,0,1};
    GLfloat lightdiff[] = {0.5, 0.5, 0.5, 1};
    GLfloat lightspec[] = {0.8, 0.8, 0.8, 1};
    GLfloat amb[] = {0,0,0,0};

    glClearColor (1.0, 1.0, 1.0, 0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);

    glFrontFace(GL_CW);
    glEnable(GL_CULL_FACE);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glLightfv(GL_LIGHT0, GL_POSITION, l0pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightdiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightspec);
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb);

    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, 1);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT , ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 10.0);

    glShadeModel(GL_SMOOTH);
    glColorMaterial(GL_FRONT_AND_BACK, GL_DIFFUSE);

    compute_object_boundig_box(
        body_vertices,
        n_body_vertices,
        &body_minx,
        &body_miny,
        &body_minz,
        &body_maxx,
        &body_maxy,
        &body_maxz);
    body_width = body_maxx-body_minx; /**/
    robot_scale = _robot_width / (_board_units * body_width);

    compute_object_boundig_box(
        missile_vertices,
        n_missile_vertices,
        &missile_minx,
        &missile_miny,
        &missile_minz,
        &missile_maxx,
        &missile_maxy,
        &missile_maxz);
    missile_width = missile_maxx-missile_minx;
    missile_scale = _missile_width / (_board_units * missile_width);
}

void render_shape(float vertices[][3], int facelist[], int facelist_size)
{
    int i = 0;

    glBegin(GL_TRIANGLES);
    while (i < facelist_size)
    {
        float d1[3], d2[3], normal[3];

        assert(facelist[i] > 2);

        /*
         * Compute the normal to the face
         * assume the first three vertices are not colinear.
         */
        vecdiff(vertices[facelist[i+2]],vertices[facelist[i+1]], d1);
        vecdiff(vertices[facelist[i+3]],vertices[facelist[i+1]], d2);
        cross(d2, d1, normal);

        glNormal3fv(normal);
        switch(facelist[i])
        {
        case 3:
            glVertex3fv(vertices[facelist[i+1]]);
            glVertex3fv(vertices[facelist[i+2]]);
            glVertex3fv(vertices[facelist[i+3]]);
            break;
        case 4:
            glVertex3fv(vertices[facelist[i+1]]);
            glVertex3fv(vertices[facelist[i+2]]);
            glVertex3fv(vertices[facelist[i+3]]);

            glVertex3fv(vertices[facelist[i+1]]);
            glVertex3fv(vertices[facelist[i+3]]);
            glVertex3fv(vertices[facelist[i+4]]);
            break;
        default:
            printf("BUG: Unexpected polygon with %d vertices\n",  facelist[i]);
        }

        i += facelist[i]+1;
    }
    glEnd();
}

/*
 * Build display lists for the robot parts and missile
 * to speed-up rendering
 */
static void build_display_lists(void)
{
    glNewList(BODY_DL, GL_COMPILE);
    render_shape(body_vertices, body_faces, body_faces_size);
    glEndList();

    glNewList(CANNON_DL, GL_COMPILE);
    render_shape(cannon_vertices, cannon_faces, cannon_faces_size);
    glEndList();

    glNewList(RADAR_DL, GL_COMPILE);
    render_shape(radar_vertices, radar_faces, radar_faces_size);
    glEndList();

    glNewList(MISSILE_DL, GL_COMPILE);
    render_shape(missile_vertices, missile_faces, missile_faces_size);
    glEndList();
}

/*
 * Draw a robot at x,y
 * angle body_angle,
 *       cannon_angle
 *       radar_angle
 * All angles in radians
 */
static void render_robot(
    double x, 
    double y,
    double body_angle,
    double cannon_angle,
    double radar_angle,
    int idx)
{
    static const double robots_colors[][3] = {
        {0.3, 0.3, 0.3},
        {0.4, 0.1, 0.1},
        {0.1, 0.4, 0.1},
        {0.1, 0.1, 0.4},
        {0.4, 0.4, 0.1},
        {0.4, 0.1, 0.4},
        {0.1, 0.4, 0.4},
        {0.4, 0.0, 0.0}};

    if ((idx < 0) || (idx > 7))
    {
        fprintf(stderr, "Render Robots graphic routine: BUG, robot index (%d) out of range\n", idx);
        exit(-1);
    }

    glPushMatrix();
    glTranslated(x, y, 0);

    /* BODY */
    glColor3dv(robots_colors[idx]);
    glPushMatrix();
    glTranslated(body_center_x, body_center_y, body_center_z);
    glScalef(robot_scale, robot_scale, robot_scale);
    glRotated(-body_angle, 0, 0, 1);
    glTranslated(-body_center_x, -body_center_y, -body_center_z);
    glCallList(BODY_DL);
    glPopMatrix();

    /* CANNON */
    glPushMatrix();

    glTranslated(body_center_x, body_center_y, body_center_z);
    glRotated(-body_angle, 0, 0, 1);
    glTranslated(-body_center_x, -body_center_y, -body_center_z);

    glTranslated(robot_scale*cannon_center_x, robot_scale*cannon_center_y, robot_scale*cannon_center_z);
    glScalef(robot_scale, robot_scale, robot_scale);
    glRotated(-(cannon_angle-body_angle), 0, 0, 1);
    glTranslated(-cannon_center_x, -cannon_center_y, -cannon_center_z);

    glColor3f(0.1, 0.1, 0.62);
    glCallList(CANNON_DL);
    glPopMatrix();

    /* RADAR */
    glPushMatrix();
    glColor3f(0.8, 0.0, 0.0);
    glTranslated(body_center_x, body_center_y, body_center_z);
    glRotated(-body_angle, 0, 0, 1);
    glTranslated(-body_center_x, -body_center_y, -body_center_z);

    glTranslated(robot_scale*radar_center_x, robot_scale*radar_center_y, robot_scale*radar_center_z);
    glScalef(robot_scale, robot_scale, robot_scale);
    glScalef(2,2,2);
    glRotated(-(radar_angle-body_angle), 0, 0, 1);
    glTranslated(-radar_center_x, -radar_center_y, -radar_center_z);
    glCallList(RADAR_DL);
    glPopMatrix();

    glPopMatrix();
    checkgl();
}

/*
 * Draw a missile at x,y
 * Special: rotate the missile, to create a nice animation.
 */
static void render_missile(double x, double y)
{
/*    glColor3f(1.0, 0, 0); */

    glPushMatrix();
    glTranslated(x, y, 0);
    glTranslated(missile_center_x, missile_center_y, missile_center_z);
    glScalef(missile_scale, missile_scale, missile_scale);
    glTranslated(-missile_center_x, -missile_center_y, -missile_center_z);
    glRotatef((x+y)*1000*3.14, 0, 0, 1);
    glCallList(MISSILE_DL);
    glPopMatrix();
}

/*
 * glut callback that to notify change in the screen size
 * Setup the projection matrix.
 */
static void reshape_cb (int w, int h)
{
    screen_width = w;
    screen_height = h;

    glViewport (0, 0, w, h);
    glMatrixMode (GL_PROJECTION);
    glLoadIdentity ();
    glOrtho (0, 1, 0, 1, 0, 100);
    glMatrixMode (GL_MODELVIEW);
}

/*
 * glut callback to rener the screen (unused)
 */
static void display_cb (void)
{
    glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode (GL_MODELVIEW);
    glLoadIdentity ();
    glTranslated(0, 0, objects_depth);

    glutSwapBuffers ();
}

/*
 * glut callback to handle key press events
 * unused
 */
static void keyboard_cb (unsigned char key, int x, int y)
{
  /*    int modifiers =  glutGetModifiers (); */

    int redraw = 0;
    switch (key) {
    case 27:
        exit (0);
        break;
    default:
        redraw = 1;
        break;
    }
    if (redraw) {
        glutPostRedisplay ();
    }
}

/*
 * A hack:
 *   this routine is setup by InitRobGr to call the users
 *   main_loop (startup_routine) function.
 *   This hack is here because glutMainLoop must be called, but
 *   it never returns
 */
void timer_cb(int id)
{
    startup_routine();
}

/*
 * initialization of the RobGr library
 * Input:
 *      screen_width, screen_height - size of phisical screen in pixels
 *      robot_width   - size of a robot in board units
 *      missile_width - size of a missile in board units
 *      board_units   - Number of units (size of) on the board
 *      start         - a function that will be called immediately after
 *                      the graphics is initialized
 */
void InitRobGr(
    int screen_width,
    int screen_height,
    double robot_width, 
    double missile_width, 
    double board_units,
    t_program_start start)
{
    int argc=1;
    char *argv[]={""};
    assert(robot_width > 0);
    assert(missile_width > 0);
    assert(board_units > 0);

    _robot_width = robot_width;
    _board_units = board_units;
    _missile_width = missile_width;
    startup_routine = start;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(screen_width, screen_height);
    glutInitWindowPosition(0, 0);
    glutCreateWindow ("RobSim 02");
    init();
    build_display_lists();

    glutTimerFunc(100, timer_cb, 0);
    glutDisplayFunc(display_cb);
    glutReshapeFunc(reshape_cb);
    glutKeyboardFunc(keyboard_cb);
    glutMainLoop();
}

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
    int num_missiles)
{
    int i;

    glClear (GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glMatrixMode (GL_MODELVIEW);
    glLoadIdentity ();
    glTranslated(0, 0, objects_depth);

    for (i = 0; i < num_robots; ++i)
    {
        render_robot(
            robots_position[i].x / _board_units,
            robots_position[i].y / _board_units,
            robots_position[i].robot_angle,
            robots_position[i].cannon_angle,
            robots_position[i].radar_angle,
            robots_position[i].index);
    }

    for (i = 0; i < num_missiles; ++i)
    {
        render_missile(
            missiles_position[i].x / _board_units, 
            missiles_position[i].y / _board_units);
    }

    glutSwapBuffers ();
}

