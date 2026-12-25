// uses
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <values.h>
// consts
#define NUMBER 5 // number of çâöéñ

// type definitions
typedef struct way {
  unsigned distance; // what's the distance
  unsigned is:1; // is there a road ?
};

typedef way ways[NUMBER][NUMBER];
//vars
  ways data;
  unsigned min_distance=MAXINT;
  char * road=" ";
  char numbers[NUMBER][3] = { "00" , "01" , "02" , "03" , "04" };
void main(void)
{
  int set_data(int&,int&,char *);
  void solve(int,int,unsigned,char *);
  int a, b;
  if (!set_data(a,b,"test.rd")) return;
  a--;b--;
  char * been = (char *) calloc(NUMBER*3+1,1);
  puts("--------\n");
  solve(a,b,0,been);
  if (min_distance!=MAXINT)
  printf("The shortest road from %d to %d goes in these points (by order):\n%s\nThe total distance is %u.\n",a,b,road,min_distance);
  else puts("from the given data I understand there's no road between these points at all !");
}
  // should solve, a is from,b is to,distance is distance so far,and been is a string containing where we've been...
  void solve(int a, int b, unsigned distance, char * been)
  {
    been = strcat(been,numbers[a]);  // setting the been string to show have been here..
    been = strcat(been,",");
    char * rvl;
    if (a == b) {
      if (distance<min_distance) {  // new and better road found ,,please update data...
	min_distance = distance;
	for (int i = 0 ; i <= strlen(been) ; i++ )
	   road [i] = been [i];
      }
      been[strlen(been)-3] = 0; // cut the 3 last chars (where we're now)
      return;  // hey ...reached end, don't move,
    }
    for (int i = 0 ; i < NUMBER ; i++ ) {  // scan all options
      rvl = strstr(been, numbers[i]);  // will return !NULL if been here
      if ( ( data[a][i].is == 1) && (rvl == NULL) )  // there a road & not been here
	solve(i, b, distance+data[a][i].distance, been);
    }
    been[strlen(been)-3] = 0; // cut the 3 last chars
  }

  //  set data from file fname and set starting point to a and ending point to b
  int set_data(int&a,int&b,char *fname)
  {
    FILE * file;
    if ((file = fopen(fname, "rt")) == NULL)
    {
       fprintf(stderr, "Cannot open input file %s.\n",fname);
       return 0;
    }
    int i, d;
    char c;
    for (int y = 0 ; y < NUMBER ; y++ )
      for (int x = 0 ;x < NUMBER ; x++ ) {
	fscanf(file , "%u %d%c", &i , &d, &c);
	if ((i != 0)&&(i != 1))
	{
	   fprintf(stderr, "Error in input file %s,line %d,hist %d.\n", fname, y, x);
	   return 0;
	}
	data[y][x].is = i; data[y][x].distance = d;
    }
    fscanf(file,"%d %d", &a, &b);
    fclose(file);
    return 1;
  }
