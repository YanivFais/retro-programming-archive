#ifndef __PLAYER__H
#define __PLAYER__H
#include "ximages2.h"
class PLAYER {
      private:
       int OldKey;
       unsigned Count,AfterCount;
      protected:
       int status;
       int X,Y;
       unsigned team:1;  //which team ?
       unsigned Direction:4;  // in which direction is he going ?
       unsigned Number:4; // which index in the images pointer to put...
       unsigned Ball_Posetion:1; // if he holds the ball
       unsigned KickAbility:4; // how well doe's he kick..
       unsigned AccurentAbility:4; //if he kicks accurent
       unsigned SpeedAbility:4;  // how fast can he move
       unsigned DribbleAbility:4;  // how good doe's he dribble
       unsigned YellowCards:4;  // how many global yellow cards doe's he have ?
       unsigned YellowInGame:2;  // how many yellow cards in this game..
       unsigned RedCards:3; //how many global red cards...
       unsigned RedInGame:1; //how many red cards in this game..
      public:
       PLAYER(void) {};
       PLAYER(int kc,int acrnt,int spd,int drbl,int xp,int yp,int drctn) { init(kc,acrnt,spd,drbl,xp,yp,drctn); };
       void init(int,int,int,int,int,int,int); //initilize with abillities
       void move(int);  //moves player with a key that user coose
       void put(void);  //puts
       int x(void) { return X; };
       int y(void) { return Y; };
       int dribble(void) { return DribbleAbility; };
       int direction(void) { return Direction; };
       int imagewidth(void) { return peek(FP_SEG(team1images[Direction][Number]),FP_OFF(team1images[Direction][Number])); };
};



#include "ball.h"  // must be defined here because it's used in PLAYER class..




void PLAYER::put(void)
{
  int cx=X-field.x(),cy=Y-field.y();
  if ((cx>-5)&&(cx<320)&&(cy>-my)&&(cy<200)) //no minos yet...
    (team==0) ? fullcheckoverputpic(cx,cy,0,team1images[Direction][Number]) : fullcheckoverputpic(cx,cy,0,team2images[Direction][Number]);
}

void PLAYER::init(int kc,int acrnt,int spd,int drbl,int xp,int yp,int drctn)
{
  AfterCount=Count=0;
  KickAbility = kc;
  AccurentAbility = acrnt;
  SpeedAbility = spd;
  DribbleAbility = drbl;
  X = xp;
  Y = yp;
  Direction = drctn;
  Ball_Posetion = TRUE;
}

void PLAYER::move(int Key)  //as u can c the one he controls the player is user (by keyboard | joystick)
{
   if (AfterCount>0) {
     AfterCount++; //inc so later he coult reach the bound && stop
     Number=0;
     if (AfterCount>30) {
       AfterCount = 0; //reset - stop delay
       OldKey=0;
     }
     return; //stop here (this is the actual delay = we r not letting him do what he want's 2
   }
   switch (Key) {
     case HOME  :if (Count>0) Count=0;else { Direction = UpLeft;if (Number<NumberMax[Direction]) Number++;else Number = 1;X-=SpeedAbility/1.25,Y-=SpeedAbility/5;}break;
     case UP    :if (Count>0) Count=0;else { Direction = Up;if (Number<NumberMax[Direction]) Number++;else Number = 1;Y-=SpeedAbility;}break;
     case PGUP  :if (Count>0) Count=0;else { Direction = UpRight;if (Number<NumberMax[Direction]) Number++;else Number = 1;X+=SpeedAbility/1.25,Y-=SpeedAbility/5;}break;
     case LEFT  :if (Count>0) Count=0;else { Direction = Left ;if (Number<NumberMax[Direction]) Number++;else Number = 1;X-=SpeedAbility;}break;
     case RIGHT :if (Count>0) Count=0;else { Direction = Right ;if (Number<NumberMax[Direction]) Number++;else Number = 1;X+=SpeedAbility;}break;
     case END   :if (Count>0) Count=0;else { Direction = DownLeft;if (Number<NumberMax[Direction]) Number++;else Number = 1;X-=SpeedAbility/1.25,Y+=SpeedAbility/5;}break;
     case DOWN  :if (Count>0) Count=0;else { Direction = Down;if (Number<NumberMax[Direction]) Number++;else Number = 1;Y+=SpeedAbility;}break;
     case PGDN  :if (Count>0) Count=0;else { Direction = DownRight;if (Number<NumberMax[Direction]) Number++;else Number = 1;X+=SpeedAbility/1.25,Y+=SpeedAbility/5;}break;
     case ENTER :Count++;if (Ball_Posetion==TRUE) Number=Pass;break;
     case SPACE :Count++;if (Ball_Posetion==TRUE) Number=Pass;break;
   }
   field.checkout(X,Y,1);

   if ((Key>RELEASED)&&(Count==0)) Number=0; //stand if no key
   if (((OldKey==ENTER)&&(Key!=ENTER))
   ||  ((OldKey==SPACE)&&(Key!=SPACE))) {  // if kick or pass
     if (Ball_Posetion==TRUE) {
       unsigned Range = Count*KickAbility*5; //kick range
       if (Range<20) Range=50;  //range must be bigger than..
       int Z=0;
       int kctype=0;
       int dstnc;
       if (Range<200) dstnc=0;else dstnc=1;  // if small kick | a big one...
       if (OldKey==ENTER) {
	 Number = Kick;  // if kick (not pass(SPACE))
	 Z = 80;  // set height
	 kctype = 1;  //set kicktype to be a kick
       }
       switch (Direction) {  // the actual kick (switch is because 4 each direction their could be +|-)
	 case UpLeft    : ball.kick(KickAbility,AccurentAbility,X-Range/2,(Y+my)-Range/2,Z,kctype,dstnc);break;
	 case Up        : ball.kick(KickAbility,AccurentAbility,X+5,(Y+my)-Range,Z,kctype,dstnc);break;
	 case UpRight   : ball.kick(KickAbility,AccurentAbility,X+imagewidth()+Range/2,(Y+my)-Range/2,Z,kctype,dstnc);break;
	 case Left      : ball.kick(KickAbility,AccurentAbility,X-Range,Y+my,Z,kctype,dstnc);break;
	 case Right     : ball.kick(KickAbility,AccurentAbility,X+imagewidth()+Range,Y+my,Z,kctype,dstnc);break;
	 case DownLeft  : ball.kick(KickAbility,AccurentAbility,X-Range/2,(Y+my)+Range/2,Z,kctype,dstnc);break;
	 case Down      : ball.kick(KickAbility,AccurentAbility,X+5,(Y+my)+Range,Z,kctype,dstnc);break;
	 case DownRight : ball.kick(KickAbility,AccurentAbility,X+imagewidth()+Range/2,(Y+my)+Range/2,Z,kctype,dstnc);break;
       }
       Ball_Posetion=FALSE; // he does'nt hold the ball any more
       (OldKey==ENTER) ? Count=0 : Count=990; // if ENTER then set count 2 be matching 4 kick later : 4 pass
     }
   }
   if ((Key==ENTER)&&(Ball_Posetion==FALSE)&&(Number!=Slide)) { // if the player does'nt has a ball then he sould slide
     Count=1; // here we go again...
     Number = Slide; //slide index
     Y+=7;  // must increase Y because Slide image's height is smaller
   }
   if (Number==Slide) { // if sliding
     Count++;  // inc count
     switch (Direction) {  // the move if he slides (switch because there's + & there's -
       case UpLeft   :X-=SpeedAbility/2;Y-=SpeedAbility/2;break;
       case Up       :                  Y-=SpeedAbility/2;break;
       case UpRight  :X+=SpeedAbility/2;Y-=SpeedAbility/2;break;
       case Left     :X-=SpeedAbility/2;                 ;break;
       case Right    :X+=SpeedAbility/2;                 ;break;
       case DownLeft :X-=SpeedAbility/2;Y+=SpeedAbility/2;break;
       case Down     :                 ;Y+=SpeedAbility/2;break;
       case DownRight:X+=SpeedAbility/2;Y+=SpeedAbility/2;break;
     }
     if ((Count>12)&&(Key!=ENTER)||(Count>30)) { //had finished slidding (>30 because we can't let slide all the way...)
       Number=0;
       Count = 0;
       Y-=7;  // make sure the Y goes back!!!
       AfterCount=1; //set the delay var - (creat delay)
     }
   }
   if (Number==Kick) {  // if he's kicking...
     Count++; // inc so that when he reaches ten he will pass (he's 1 after ball.kick()
     if (Count>10)  { // now he pass ( this lookes like his leg is moving backwards)
       Number=Pass;
       Count=990; //set 990 so he'll be recognized as pass later
     }
   }
   if (Number==Pass) {  //is he passing..
     Count++;  // inc so that when he reaches 1000 it will be over (he's 990 after ball.kick() | kick
     if (Count==1000)
     {
       Number=0; //reset
       Count=0;
     }
   }
   if ((Ball_Posetion==FALSE)&&(Number!=Kick)&&(Number!=Pass)) { // the player takes the ball back (he can't do that if he just kicked the ball...)
     if (Number==Slide) {
       if ((X+20+(DribbleAbility*2)>ball.x())&&(X-(DribbleAbility*2)<ball.x())
       &&  (Y+my+(DribbleAbility*2)>ball.y())&&(Y+my-(DribbleAbility*2)<ball.y())) {
	 Ball_Posetion = TRUE; // he toched the ball
	 ball.get(); //set ball 2 b under posetion
	 AfterCount=1; //set the delay var - (creat delay)
       }
     }
     else
       if ((X+(DribbleAbility*2)>ball.x())&&(X-(DribbleAbility*2)<ball.x())
       &&  (Y+my+(DribbleAbility*2)>ball.y())&&(Y+my-(DribbleAbility*2)<ball.y())) {
	 Ball_Posetion = TRUE; // he toched the ball
	 ball.get(); //set ball to under posetion
       }
   }
   OldKey=Key; //save key
}
#endif