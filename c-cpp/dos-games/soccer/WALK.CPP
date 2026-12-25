#include <yf.h>
#include <mcga.h>
#include "ximages2.h"
#include <stdlib.h>
#include "defs.h"  //definitions & some gloabal vars (used in other h's
#include "field.h"  //field class
#include "keyboard.h"  //keyboard class
#include "load.h"  //load class
#include "funcs.h"  // some funcs
#include "player.h"  // player class
#include "ball.h" //ball class
#include "field2.h"  //field move function which needs ball.h
  PLAYER player(5,5,5,5,550,350,Left);
  SCREEN screen(MCGA);
  YF soccer;
void main()
{
 if (field.error()!=NOERROR)       /* if no XMS driver present then do not use XMS */
    return;
 loadcol("colors.col");
 int key,oldkey;
 ball.get();
 field.add2x(400);
 field.add2y(200);
 while (key!=ESC+RELEASED)
 {
   if (keyboard.keypressed()!=0) {
     key=keyboard.scan();
     while (key<RELEASED) {
       oldkey=key;
       while (key==oldkey) {
	 oldkey=key;
	 key=keyboard.scan();
	 keyboard.clear();
	 ball.move(player);  //1st do all the calcs - it's a delay
	 field.move();
	 player.move(key);

	 field.put();  //then put on-screen
	 ball.put();
	 player.put();

	 stop();
	 stop();  //more delay
	 stop();
       }
     }
   }
   field.move();
   ball.move(player);  //1st the calcs - it's a delay
   player.move(RELEASED+1);

   field.put();  //then the puts
   ball.put();
   player.put();

   stop();
   stop();  //more delay
   stop();
 }
}
