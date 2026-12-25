/**************************************************************************
 * Positions.cpp: implementation of the Positions class.                  *
 * this class deals with points on the board                              *
 **************************************************************************/

#include "Positions.h"
#include "robsdefs.h"
#include "RSException.h"
#include <math.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// basic constructor
Positions::Positions()
{
  points = new PointsHMap(MAX_ROBOTS*2);
  RSMallocAssert((void*)points);
  points->setHashFunction(intHashCode);
}
//destructor
Positions::~Positions()
{
	for (int i=0;i<MAX_ROBOTS*2;i++)
		if (points->containsKey(i))
			points->remove(i);
	delete points;
}

// reset - set values for start/restart
void Positions::reset()
{
  for (int i=0;i<MAX_ROBOTS*2;i++)
	  updatePosition(i);
}

/* detectCollision - find if from (Sx,Sy) to (Ex,Ey) there is a collision *
 * arguments : Sx,Sy - start point coordinates                            * 
 *             (after will be changed to collide point)                   *
 *             Ex,Ey - end point coordinated                              *
 *             object - type of object in test                            *
 *             size - size of object in test                              *
 *  return : object hitted - robot+1 or -(missile+1)                      */
int Positions::detectCollision(float &Sx, float &Sy, float Ex, float Ey,
							   int object,int size)
{
    float x=Sx,y=Sy,xPrev=Sx,yPrev=Sy,dX = Ex-Sx,dY = Ey-Sy,m;
	int hit;
	if (isHorizontal(Sx,Sy,Ex,Ey)) 
	{
		m = (dX==0) ? 0 : dY/(float)fabs(dX);
		while ( (Sx<=Ex && x<=Ex) || (Sx>Ex && x>=Ex) ) 
		{
			if ((hit=collidePoint(x,y,object,size))) 
			{ // check hit of a single point ...
				if (size==0 && hit<=MAX_ROBOTS) 
				{ // this is a radar scan - 
					Sx = (*points)[hit-1]->x;// return robot 
					Sy = (*points)[hit-1]->y; // center point
				}
				else if (size==0 && hit==WALL) 
				     { // radar hits wall
                       if (x<0) Sx = 0;
        	   			   else if (x>BOARD_SIZE) Sx=BOARD_SIZE;
                       if (y<0) Sx = 0;
			        	   else if (y>BOARD_SIZE) Sy=BOARD_SIZE;
    				 }
	    			 else 
					 {
		    		   Sx = xPrev;    // got hit at this point,return one back
    				   Sy = yPrev;
	    			 }
		    		 return hit;
  			}
			xPrev = x;
			yPrev = y;
			y+=m;
			if (Ex>=Sx)
				x++;
			else
				x--;
		}
	}
	else {
		m = (dY==0) ? 0 : dX/(float)fabs(dY);
		while ( (Sy<=Ey && y<=Ey) || (Sy>Ey && y>=Ey) ) 		
		{
			if ((hit=collidePoint(x,y,object,size))) 
			{ // check hit of one point...
				if (size==0 && hit<=MAX_ROBOTS) 
				{ // this is a radar scan - 
					Sx = (*points)[hit-1]->x;// return robot 
					Sy = (*points)[hit-1]->y; // center point
				}
				else if (size==0 && hit==WALL) 	
				{ // radar hits wall
                   if (x<0) Sx = 0;
				   else if (x>BOARD_SIZE) Sx=BOARD_SIZE;
                   if (y<0) y = 0;
				   else if (y>BOARD_SIZE) Sy=BOARD_SIZE;
				}
				else 
				{
				  Sx = xPrev;    // got hit at this point,return one back
				  Sy = yPrev;
				}
				return hit;
			}
			xPrev = x;
			yPrev = y;
			x+=m;
			if (Ey>=Sy)
				y++;
			else
				y--;
		}
	}
	if ((hit=collidePoint(Ex,Ey,object,size))) 
	{ // check ending point
		Sx = xPrev;
		Sy = yPrev;
		return hit;
	}
    Sx = Ex;
	Sy = Ey;
	return 0; // no hit
 }

//updatePosition - make points in index "pos" to be dead
void Positions::updatePosition(int pos)
{
  if (points->containsKey(pos)) points->remove(pos);
}

//updatePosition - change points in index "pos" to (x,y)
void Positions::updatePosition(int pos, float x, float y)
{
	if (!points->containsKey(pos)) {
	   Point * newPoint = new Point();
       RSMallocAssert((void*)newPoint);
	   points->put(pos,newPoint);
	}
    (*points)[pos]->x = x;
    (*points)[pos]->y = y;
}

//isHorizonatal - return if the line (Sx,Sy)->(Ex,Ey) is more horizontal
bool Positions::isHorizontal(float Sx, float Sy, float Ex, float Ey)
{
  if (Ex==Sx)
	  return false;
  return (abs((int)((Ey-Sy)/(Ex-Sx)))<=1);
}

/* collidePoint - checks a point for collision                            *
 * arguments: x,y - the point coordinates                                 *
 *            object - object in test (number)                            *
 *            size - object's size                                        *
 * return : object hitted - robot+1 or -(missile+1)                       */
int Positions::collidePoint(float x, float y,int object,int size)
{
   float Xmax,Ymax,Xmin,Ymin,MyXmax,MyXmin,MyYmax,MyYmin;
   MyXmax = (float)(x + size/2.0); // bound object coordinates 
   MyXmin = (float)(x - size/2.0);
   MyYmax = (float)(y + size/2.0);
   MyYmin = (float)(y - size/2.0);

   if ((MyXmin<0)||(MyXmax>BOARD_SIZE)
     ||(MyYmin<0)||(MyYmax>BOARD_SIZE))
     return WALL;  // wall

   for (int i=0;i<MAX_ROBOTS*2;i++) // go over all objects
   {
	 if (i==object || ((object>=MAX_ROBOTS)&&(i==object-MAX_ROBOTS)) 
		 || (i>=MAX_ROBOTS && object<MAX_ROBOTS))
		 continue; // don't check for robot hitting missile or itself
	 
	 if (points->containsKey(i)) 
	 {
	   Point * p = (*points)[i];
       if (i<MAX_ROBOTS)  {  // ROBOT
 		 Xmax = (float)(p->x+ROBOT_WIDTH/2.0);
		 Ymax = (float)(p->y+ROBOT_WIDTH/2.0);
		 Xmin = (float)(p->x-ROBOT_WIDTH/2.0);
		 Ymin = (float)(p->y-ROBOT_WIDTH/2.0);
	   }
       else {  // MISSILE
		 Xmax = (float)(p->x+MISSILE_WIDTH/2.0);
		 Ymax = (float)(p->y+MISSILE_WIDTH/2.0);
		 Xmin = (float)(p->x-MISSILE_WIDTH/2.0);
		 Ymin = (float)(p->y-MISSILE_WIDTH/2.0);
	   }
       if ((MyXmin>Xmax) || (MyXmax<Xmin)) continue; // no hit
       if ((MyYmin>Ymax) || (MyYmax<Ymin)) continue; // no hit

	   return (i>=MAX_ROBOTS) ? (-(i-MAX_ROBOTS)-1) : i+1;
	 }
   }
   return 0; // no hit
}