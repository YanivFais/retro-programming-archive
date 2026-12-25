package IGame.server3;

import java.io.*;
import java.util.*;
import java.lang.*;

class APlayer {
    private String name,user,password,email,location,extra;
    private int gamesPlayed,rating;
    private boolean playing = false;
    private String opponent;
    private int gameType=0;
    SendThread send;

    public APlayer(String GUser,String GPass,int gType) {
      gameType = gType;
      user = GUser;
      password = GPass;
      name = " ";
      email = " ";
      location = " ";
      extra = " ";
      rating = 1200;
      gamesPlayed = 0;
    }

    public APlayer(String data) {
      try {
        String [] temp = PersistString.parse(data);
        user = temp[1];
        password = temp[2];
        name = temp[3];
        email = temp[4];
        location = temp[5];
        extra = temp[6];
        rating = Integer.parseInt(temp[7]);
        gamesPlayed = Integer.parseInt(temp[8]);
      }
      catch (Exception e) {System.out.println("user read " + e); }

      System.out.println("record: " + data);
    }

    int endGame(int val) {
      if (playing) {
        playing = false;
        gamesPlayed++;
        rating+=val;
        return 0;
      }
      else return -1;
    }

    int setGame(String opponentV) {
      opponent = opponentV;
      if (playing) return -1;
      else {
        playing = true;
        return 0;
      }
    }

    boolean isPlaying() { return playing; };

    void setPlaying(boolean p) { playing=p; };

    void setGameType(int GT) { gameType=GT; };

    int getGameType() { return gameType; };

    int getRating() { return rating; };

    String getOpponent()  { return opponent; };

    String getUser()  { return user; };

    public String toString() { return user + " " + String.valueOf(rating)+" "+String.valueOf(gameType);};

    public int checkUser(String Guser,String GPass) {
      if (Guser.equals(user)) {
        if (GPass.equals(password)) return 0;else return 1;
      }
      else return -1;
    }
  public String output() {

     String [] temp = new String [9];
     temp[0] = "0";
     temp[1] =  user ;
     temp[2] =  password ;
     temp[3] =  name  ;
     temp[4] =  email;

     temp[5] =  location ;
     temp[6] =  extra  ;
     temp[7] =  String.valueOf(rating);
     temp[8] =  String.valueOf( gamesPlayed) ;
     return PersistString.concat(temp);
  }
}
