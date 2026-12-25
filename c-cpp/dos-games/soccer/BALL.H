/*


		       IMPORTANT!!!! -
       THIS HEADER FILE IS COMPILED AFTER DECLARING PLAYER CLASS
       (SOMEWHERE IN PLAYER.H),BECAUSE BALL CLASS NEEDS PLAYER CLASS


*/
#ifndef _BALL__H
#define _BALL__H
#include "ximages2.h"
#include "3dpoint.h"
#define Kicked 1
#define UnderPosetion 2
#define Rolling 3
#define Standing 4
class BALL {  // X,Y,Z-the point,Target?-target 4 moving,T?/S?-helping verbs need 2 b global (ha-ha)
       int X,Y,Z,status,TargetX,TargetY,TargetZ,Tx,Ty,Tz,Sx,Sy,Sz,xp,yp;
       unsigned donebool:1; // a boolean if done process
       unsigned G_donebool:1;  // G force process boolean if done
       unsigned process:2;  // process indicator variable
       unsigned G_process:1; // G force process indicator
       unsigned ballcount:6;  //  index in ball images pointer
       unsigned speed:4;  // balls speed
       unsigned miss:4;  // balls miss
       unsigned KickType:1;  // the kick type (pass,kick)
       unsigned Distance:1;  // the distance (<200,>=200)
       void G_Force(void);  //(Gravity force)
      public:
       BALL() {} ;
       void kick(int Strength,int Miss,int XT,int YT,int ZT,int kctype,int dstnc);
       void move(void );
       void move(PLAYER);  //moves ball by player given
       void put(void);
       void pass(void) { KickType = 1; };  // set pass
       void get(void) { status = UnderPosetion; };  //get the ball (player)
       int x(void) { return X; };
       int y(void) { return Y; };
       int z(void) { return Z; };
       int error(void) { return status; };
};

void BALL::kick(int Strength,int Miss,int XT,int YT,int ZT,int kctype,int dstnc)
{
 status=Kicked;
 speed=Strength;
 miss=Miss; ////////////////////////////////////////////////
 TargetX=XT;////////////////////////////////////////////////
 TargetY=YT;/// set the variables 4 this particular kick ///
 TargetZ=ZT;////////////////////////////////////////////////
 KickType=kctype;///////////////////////////////////////////
 Distance=dstnc;
 process=G_process=donebool=G_donebool=0;
 Sx = X;
 Sy = Y;
 Sz = Z;
}
void BALL::move(PLAYER player)
{
  ballcount++;  // inc the index in the images pointer array
   /*this is erasing the old ball - not actualy needed in real game
  xp=X;yp=Y;
  _3d_2_2d(xp,yp,Z);
  bar(xp,yp,xp+6,yp+6,15);
  bar(X,Y,X+5,Y+4,15);*/
//if ((status!=Rolling)&&(status!=Kicked)&&(status!=Standing)) status=UnderPosetion;  //
  if (status==UnderPosetion) {  // if someone is holding it
    int small=15-player.dribble();
    xp=player.x();  //temp vars
    yp=player.y()+my;
    // (KickType is temporary here) - if he is set (by BALL::pass) then it's kicking mode
    if (KickType==1) small=5;  // DOWN here it's fixing problems with images with kick
    if ((KickType==1)&&((player.direction()>Right)||(player.direction()==UpRight))) small=3; //some graphics prob's fixing
    // use player's direction to determine where the ball is
    switch (player.direction()) {  // the ball move (switch because there's + & there's -
      case UpLeft    :X=xp-small                    ;Y=yp-small/4;break;
      case Up        :X=xp+5                        ;Y=yp-small  ;break;
      case UpRight   :X=xp+small+player.imagewidth();Y=yp-small/4;break;
      case Left      :X=xp-small    		    ;Y=yp        ;break;
      case Right     :X=xp+small+player.imagewidth();Y=yp        ;break;
      case DownLeft  :X=xp-small		    ;Y=yp+small/4;break;
      case Down      :X=xp+5    		    ;Y=yp+small  ;break;
      case DownRight :X=xp+small+player.imagewidth();Y=yp+small/4;break;
    }
    G_Force();  // G_force warkes on the ball
  }
  if (status==Kicked) { // if he's kicked
    //there r 2 kinds of kick type - 1.pass 2.kick (at goal) - they r determined by kick type -
    //they r calculated by xp-if it's a kick then xp is bigger = increasing X,Y,Z in bigger = faster
    // yp is height of "rainbow" - if kick then "rainbow" is smaller
    if (KickType==0) {
    // there r more 2 kinds of kicks... 1.direct 2."rainbow" type kick - they r determined by Distence
      if (Distance==0) {
	xp=speed/1.5;  // small pass meanes huge rainbow & very low speed
	yp=(abs(Sx-TargetX))+(abs(Sy-TargetY));
      }
      if (Distance==1) {
	xp=speed;  // big pass means low speed & big rainbow
	yp=(abs(Sx-TargetX)/2)+(abs(Sy-TargetY)/2);
      }
    }
    else {
      if (Distance==0) {
	xp=speed*1.5;
	yp=50;     // small kick means normal speed & some rainbow
      }
      if (Distance==1) {
	xp=speed*2;  //big kick means full speed && almost no rainbow
	yp=35;
      }
    }
    // this r (..the voyagers..) processes of rainbow effect not realy omportant 2 explain...
    if ((process==0)&&(donebool==0)) {
      Tx = Sx - ((Sx - TargetX) / 2.5) ;
      if ((player.direction()==3)||(player.direction()==4)) {
	if (Sx<TargetX) Tx-=20;
	if (Sx>TargetX) Tx+=20;
      }
      Ty = Sy - ((Sy - TargetY) / 2.5 ) ;
      Tz = Sz + yp-20; //the height is bigger to creat that "rainbow" effect
      donebool = 1;
    }
    if ((process==1)&&(donebool==0)) {
      Tx = Sx - ((Sx - TargetX) / 2 ) ;
      if ((player.direction()==3)||(player.direction()==4)) {
	if (Sx<TargetX) Tx-=20;
	if (Sx>TargetX) Tx+=20;
      }
      Ty = TargetY + ((Sy - TargetY) / 2 );
      Tz = Sz + yp; //the height is bigger to creat that "rainbow" effect
      donebool = 1;
    }
    if ((process==2)&&(donebool==0)) {
      Tx = TargetX + ((Sx - TargetX) / 2.5) ;
      Ty = TargetY + ((Sy - TargetY) / 2.5 );
      Tz = TargetZ + ((Sz - TargetZ) / 2) + yp-20; //the height is bigger to creat that "rainbow" effect
      donebool = 1;
    }
    if ((process==3)&&(donebool==0)) {
      Tx = TargetX;
      Ty = TargetY;
      Tz = TargetZ;
      donebool = 1;
    }
  }
  if (status==Standing) G_Force();  // if the ball is standing then G force
  if ((status==Standing)||(status==Kicked)||((status==UnderPosetion)&&(Z>0))) {
    float XrY,XrZ;  // this is the ball movement
// first some calculations
    if (Tx-X==0) {  // "if" so that there'll b no A/0
       (Tz-Z!=0) ? XrY=((float)abs(Ty-Y)/abs(Tz-Z)) : XrY=1;  //the relation between z & y = e.g - 1.6 y's 4 each z. - condition to make sure no runerror - same down;
       (Ty-Y!=0) ? XrZ=((float)abs(Tz-Z)/abs(Ty-Y)) : XrZ=1;  //the relation between y & z = e.g - 1.6 z's 4 each y. - condition to make sure no runerror - same down;
    }
    else {
      XrY=((float)abs(Ty-Y)/abs(Tx-X));  //the relation between x & y = e.g - 1.6 y's 4 each x. - condition to make sure no runerror - same down
      XrZ=((float)abs(Tz-Z)/abs(Tx-X));  //the relation between x & z = e.g - 1.6 x's 4 each x.
    }
    // xp is like speed here....
//  then move the ball...
    if (Tx>X) {
      X+=xp;
      if (Tx<X) X=Tx;
    }
    if (Tx<X) {
      X-=xp;
      if (Tx>X) X=Tx;
    }
    if (Ty>Y) {
      Y+=XrY*xp;
      if (Ty<Y) Y=Ty;
    }
    if (Ty<Y) {
      Y-=XrY*xp;
      if (Ty>Y) Y=Ty;
    }
    if (Tz>Z) {
      Z+=XrZ*xp;
      if (Tz<Z) Z=Tz;
    }
    if (Tz<Z) {
      Z-=XrZ*xp;
      if (Tz>Z) Z=Tz;
    }
    if ((Ty==Y)&&(Tx==X)&&(Tz==Z)) {
      process++;   //readched place = finished this process
      G_process++;
      donebool = 0;  //now it will do the T?=?
      G_donebool = 0;  //now it will do the T?=?
    }
    if ((TargetY==Y)&&(TargetX==X)&&(TargetZ==Z)) {
      G_donebool = 0;  //now it will do the T?=?
      process = 0;
      G_process = 0;
      status = Standing;
      KickType = 0;  // had reached place
    }
  }
}

void BALL::put(void)
{
  int xs,ys;
  xp = xs = X - field.x(); //put in temporary
  yp = ys = Y - field.y();
  if ((xp>-5)&&(xp<320)&&(yp>-my)&&(yp<200)) {
    if (Z>0) {
       _3d_2_2d(xp,yp,Z);  //convert real coordinates (x,y,z) to screen coord. (x,y);
       fullcheckoverputpic(xs,ys,0,ballsimages[Shadow]);
    }
    fullcheckoverputpic(xp,yp,0,ballsimages[(ballcount / 13)+1]);
  }
}

void BALL::move(void)
{
}

void BALL::G_Force(void)
{
  if (Z>0) {  //creat the G force ( gravity )
    // processes of down moving - not realy important
    if ((G_process==0)&&(G_donebool==0)) {
      Tx = TargetX - (Sx-TargetX)/4;
      Ty = TargetY - (Sy-TargetY)/4;
      Tz = TargetZ / 2;
      donebool = 1;
    }
    if ((G_process==1)&&(G_donebool==0))
    {
      Tx = TargetX - (Sx-TargetX)/2;
      Ty = TargetY - (Sy-TargetY)/2;
      Tz = 0;
      donebool = 1;
    }
    if (KickType==0) (Distance==0) ? xp=speed/1.5 : xp=speed;
    else             (Distance==0) ? xp=speed*1.5 : xp=speed*2;  // set the speed
  }
}

 BALL ball;

#endif