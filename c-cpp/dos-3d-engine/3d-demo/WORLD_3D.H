# ifndef __WORLD__3D__H
# define __WORLD__3D__H
# include "world.h"
# include "graph3d.h"
class WORLD_3D:public WORLD {
	POINT2D poly_points[4];  		/* Used to draw one polygon at a time */
	unsigned place;
       public:
	WORLD_3D(void) { };
	void clear_last(void);
	void update_screen(void);
	void draw_polys(void);
	void set_virtscr(unsigned seg) { place=seg; };
};


void WORLD_3D::clear_last(void)
{
  Cls(125,place);
}


void WORLD_3D::update_screen(void)
/* Copy the regions of the background screen onto the visual screen */
{
  Flip(place,0xA000);
}


void WORLD_3D::draw_polys(void)
/* Draw all of the polygons in order*/
{
int d,e,a;
  for (d = 0; d < num_faces; d++) {
    a = sorted_faces[d];
    if (ztotal[a]>Zoff) continue; //don't draw if he's behind
    for (e = 0; e < 4; e++)  {
      poly_points[e].x = points[faces[a].points[e]].x;
      poly_points[e].y = points[faces[a].points[e]].y;
    }
    fillpoly(poly_points,4,faces[a].color,place);
  }
}



# endif
/* char *s=concat(6," Cube:",int2str(points[7].x),",",int2str(points[7].y),",",int2str(points[7].z));
 PrintStr(0,20,s,1,0,place);*/


