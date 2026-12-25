#include <bios.h>
#include <mcga.h>
#include <images2.h>
#include <stdlib.h>
#include "defs.h"  //definitions & some gloabal vars (used in other h's
#include "keyboard.h"  //keyboard class
#include "load.h"  //load class
#include "funcs.h"  // some funcs
#include "player.h"  // player class
#include "ball.h" //ball class
 PLAYER player(5,5,5,5,150,150,Left);
void main()
{
 initgraph(g320x200x256);
 loadcol("colors.col");
 bar(0,0,320,200,15);
 int key,oldkey;
 ball.get();
 while (key!=ESC+RELEASED)
 {
   if (keyboard.keypressed()!=0) {
     oldkey=key=keyboard.scan();
     while (key==oldkey) {
       oldkey=key;
       key=keyboard.scan();
       keyboard.clear();
       bar(player.x()-15,player.y()-15,player.x()+15+player.imagewidth(),player.y()+15+my,15);
       ball.move(player);
       player.move(key);
       player.put();
       stop();
       stop();
       stop();
     }
   }
   bar(player.x()-15,player.y()-15,player.x()+15+player.imagewidth(),player.y()+15+my,15);
   ball.move(player);
   player.move(RELEASED+1);
   player.put();
   stop();
   stop();
   stop();
 }
 initgraph(t80x25x16);
}
