# ifndef __WORLD3D__H
# define __WORLD3D__H
# include "world.h"
# include "graph3d.h"

class WORLD3D:public WORLD {
	POINT2D poly_points[4];  		/* Used to draw one polygon at a time */
	unsigned place;
       public:
	WORLD3D(void) { };
	void clear_last(void);
	void update_screen(void);
	void draw_polys(void);
	void set_virtscr(unsigned seg) { place=seg; };
};

# endif


