# ifndef __WORLD_3D__H
# define __WORLD_3D__H


void WORLD3D::clear_last(void)
{
  Cls(125,place);
}


void WORLD3D::update_screen(void)
/* Copy the regions of the background screen onto the visual screen */
{
  Flip(place,0xA000);
}


void WORLD3D::draw_polys(void)
/* Draw all of the polygons in order*/
{
  int d,e,a,Xoff,Yoff,Zoff;
  viewpoint.GetPoint(Xoff,Zoff,Zoff);
  if (Zoff>=0) return;
  for (d = 0; d < num_faces; d++) {
    a = sorted_faces[d];
    for (e = 0; e < 4; e++)  {
      poly_points[e].x = points[faces[a].points[e]].x;
      poly_points[e].y = points[faces[a].points[e]].y;
    }
    fillpoly(poly_points,4,faces[a].color,place);
  }
}



#endif