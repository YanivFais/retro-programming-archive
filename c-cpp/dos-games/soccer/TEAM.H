#ifndef __TEAM__H
#define __TEAM__H
#include "equation.h"
#include "name.h"
class TEAM {
	char Name[20];
	NAME Coach,Manager;
	int GameMethod;
	int Defence,HalfBack,Offence;
	PLAYER players[11]; //playing players
	PLAYER bench[5]; //bench player
	PLAYER others[5]; //not even on the bench
       public:
	TEAM(int gm,int df,int hb,int ofnc) {init(gm,df,hb,ofnc);};
	TEAM() {};
	TEAM(char * teamfile){};  //not coded yet
	void init(int gm,int df,int hb,int ofnc);
	void move(void);
	void put(void);
};
void TEAM::init(int gm,int df,int hb,int ofnc)
{
  GameMethod = gm;
  Defence = df;
  HalfBack = hb;
  Offence = ofnc;
  //initing players positions,in each job(defence,offence...)
  players[1].init(5,5,5,5,508,325,Left);
  players[2].init(5,5,5,5,590,551,Left);
  players[3].init(5,5,5,5,715,386,Left);
  players[4].init(5,5,5,5,804,404,Left);
  players[5].init(5,5,5,5,556,247,Left);
  players[6].init(5,5,5,5,644,271,Left);
  players[7].init(5,5,5,5,891,334,Left);
  players[8].init(5,5,5,5,979,390,Left);
  players[9].init(5,5,5,5,897,262,Left);
  players[10].init(5,5,5,5,1000,292,Left);
}

void TEAM::move(void)
{
  for (int i=0;i<11;i++)
    players[i].move(RELEASED+1);
}
void TEAM::put(void)
{
  for (int i=0;i<11;i++)
   players[i].put();
}
#endif