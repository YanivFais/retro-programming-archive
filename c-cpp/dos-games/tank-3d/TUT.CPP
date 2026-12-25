
//               //
// INCLUDE FILES //
//               //

  #include <alloc.h>
                           // farcalloc()
  #include <conio.h>
                           // clrscr(), getch(), kbhit()
  #include <dos.h>
                           // FP_SEG, geninterrupt()
  #include <iostream.h>
			   // cout
  #include <math.h>
			   // sin(), cos()
  #include <stdlib.h>
			   // exit()
  #include "c:\compile\borlandc\3d\tutnew8\gfx1.cpp"

//          //
// TYPEDEFS //
//          //

  typedef unsigned char byte;
  typedef unsigned int  word;

//           //
// CONSTANTS //
//           //

  const MAXLINES = 12;     // the number of lines in our cube

  // The 3-D coordinates of our object ... stored as {X1,Y1,Z1},
  // {X2,Y2,Z2} ... for the two ends of a line
  const int Obj[MAXLINES][2][3] =
    { {{-10,-10,-10}, { 10,-10,-10}}, //  0        .-----2----.
      {{-10,-10,-10}, {-10, 10,-10}}, //  1       /|         /|
      {{-10, 10,-10}, { 10, 10,-10}}, //  2      9 |        A |
      {{ 10,-10,-10}, { 10, 10,-10}}, //  3     /  |       /  |
      {{-10,-10, 10}, { 10,-10, 10}}, //  4    .------6---.   3
      {{-10,-10, 10}, {-10, 10, 10}}, //  5    |   |      |   |
      {{-10, 10, 10}, { 10, 10, 10}}, //  6    |   1      7   |
      {{ 10,-10, 10}, { 10, 10, 10}}, //  7    |   |      |   |
      {{-10,-10, 10}, {-10,-10,-10}}, //  8    5   '----0-|---'
      {{-10, 10, 10}, {-10, 10,-10}}, //  9    |  /       |  /
      {{ 10, 10, 10}, { 10, 10,-10}}, //  A    | 8        | B
      {{ 10,-10, 10}, { 10,-10,-10}}  //  B    |/         |/
    };                                //       `-----4----'

//                     //
// FUNCTION PROTOTYPES //
//                     //

  // MEMORY ALLOCATION FUNCTIONS
  void SetUpVirtual ();
  void ShutDown     ();

  // LOGO-FUNCTION
  void DrawLogo     ();

  // 3D POINTS FUNCTIONS
  void SetUpPoints  ();
  void RotatePoints (int X, int Y, int Z);
  void DrawPoints   ();
  void ClearPoints  ();

  // MID-LEVEL FUNCTION
  void MoveAround   ();

//            //
// STRUCTURES //
//            //

  // The data on every point we rotate
  struct Point {
    float    x;
    float    y;
    float    z;
  };

//                              //
// GLOBAL VARIABLE DECLARATIONS //
//                              //

  byte far *Virscr=NULL;           // Pointer to our virtual screen
  word Vaddr;                      // Segment of our virtual screen
  float Lookup[360][2];            // Our sin and cos lookup table
  int Xoff, Yoff, Zoff;            // Used for movement of the objects
  Point Lines[MAXLINES][2];        // The base object rotated
  Point T[MAXLINES][2];   // The rotated object


///////////////////////////////////////////////////////////////////////////////
//                                                                           //
//                                MAIN FUNCTION                              //
//                                                                           //
///////////////////////////////////////////////////////////////////////////////

void main() {

  SetUpVirtual();
  clrscr();

  SetMCGA();

  SetUpPoints();
  MoveAround();

  ShutDown();
  SetText();

}


/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// SetUpVirtual() - This sets up the memory needed for the virtual screen. //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void SetUpVirtual() {

  Virscr = (byte far *) farcalloc(64000,1);

  // always check to see if enough memory was allocated
  if (Virscr == NULL) {
    SetText();
    cout << "Insufficient memory for virtual screens, exiting...";
    exit(1);
  }

  Vaddr = FP_SEG(Virscr);

}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// ShutDown() - This frees the memory used by the virtual screen.          //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void ShutDown() {
  free(Virscr);
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// SetUpPoints() - This sets the basic offsets of the object, creates the  //
//                 lookup table, and moves the object from a constant to a //
//                 variable.                                               //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void SetUpPoints() {

  int i;

  // set the starting offsets of the cube
  Xoff =  160;
  Yoff =  100;
  Zoff = -256;

  // generate the sin() and cos() tables
  for (i=0; i<361; i++) {
    Lookup [i][0] = sin(rad(i));
    Lookup [i][1] = cos(rad(i));
  }

  // move the Obj constant array into the Lines array
  for (i=0; i<MAXLINES; i++) {
    Lines[i][0].x = Obj[i][0][0];
    Lines[i][0].y = Obj[i][0][1];
    Lines[i][0].z = Obj[i][0][2];
    Lines[i][1].x = Obj[i][1][0];
    Lines[i][1].y = Obj[i][1][1];
    Lines[i][1].z = Obj[i][1][2];
  }

}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// RotatePoints() - This rotates object lines by X, Y, and Z.  Then it     //
//                  places the result in T.                       //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void RotatePoints (int X,int Y,int Z) {

  int i;
  Point temp;

  // for each line...
  for (i=0; i<MAXLINES; i++) {

    // start point of line

    temp.x = Lines[i][0].x;
    temp.y = Lookup[X][1]*Lines[i][0].y - Lookup[X][0]*Lines[i][0].z;
    temp.z = Lookup[X][0]*Lines[i][0].y + Lookup[X][1]*Lines[i][0].z;
    T[i][0] = temp;

    if (Y > 0) {
      temp.x = Lookup[Y][1]*T[i][0].x - Lookup[Y][0]*T[i][0].y;
      temp.y = Lookup[Y][0]*T[i][0].x + Lookup[Y][1]*T[i][0].y;
      temp.z = T[i][0].z;
      T[i][0] =temp;
    }

    if (Z > 0) {
      temp.x = Lookup[Z][1]*T[i][0].x + Lookup[Z][0]*T[i][0].z;
      temp.y = T[i][0].y;
      temp.z = (-Lookup[Z][0])*T[i][0].x + Lookup[Z][1]*T[i][0].z;
      T[i][0] = temp;
    }

    // end point of line

    temp.x = Lines[i][1].x;
    temp.y = cos(rad(X))*Lines[i][1].y - sin(rad(X))*Lines[i][1].z;
    temp.z = sin(rad(X))*Lines[i][1].y + cos(rad(X))*Lines[i][1].z;
    T[i][1] = temp;

    if (Y > 0) {
      temp.x = cos(rad(X))*T[i][1].x - sin(rad(Y))*T[i][1].y;
      temp.y = sin(rad(Y))*T[i][1].x + cos(rad(Y))*T[i][1].y;
      temp.z = T[i][1].z;
      T[i][1] = temp;
    }

    if (Z > 0) {
      temp.x = cos(rad(Z))*T[i][1].x + sin(rad(Z))*T[i][1].z;
      temp.y = T[i][1].y;
      temp.z = (-sin(rad(Z)))*T[i][1].x + cos(rad(Z))*T[i][1].z;
      T[i][1] = temp;
    }
  }
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// DrawPoints() - This draws the T object to the virtual screen.  //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

float g[3][3];
float X,Y,Z;
float A,B,C=B=A=0;
void setGlobal(float a,float b,float c)
{
	g[0][0] = cos(c)*cos(a) + sin(c)*sin(b)*sin(a);
	g[1][0] = -sin(c)*cos(b);
	g[2][0] = sin(c)*sin(b)*cos(a) - cos(c)*sin(a);
	g[0][1] = sin(c)*cos(a) - cos(c)*sin(b)*sin(a);
	g[1][1] = cos(c)*cos(b);
	g[2][1] = -cos(c)*sin(b)*cos(a) - sin(c)*sin(a);
	g[0][2] = cos(b)*sin(a);
	g[1][2] = sin(b);
	g[2][2] = cos(b)*cos(a);
}
void global(float X,float Y,float Z,float * x,float * y,float * z)
{
	float tx,ty,tz;

	tx = X - Xoff;
	ty = Y - Yoff;
	tz = Z - Zoff;

	*x = g[0][0]*tx + g[1][0]*ty + g[2][0]*tz;
	*y = g[0][1]*tx + g[1][1]*ty + g[2][1]*tz;
	*z = g[0][2]*tx + g[2][2]*tz + g[1][2]*ty;
}


void DrawPoints() {

  setGlobal(A,B,C);
  int i, nx, ny, nx2, ny2, temp;

  for (i=0; i<MAXLINES; i++) {
    if ((T[i][0].z+Zoff<0) && (T[i][1].z+Zoff<0)) {

	 global(T[i][0].x,T[i][0].y,T[i][0].z,&X,&Y,&Z);
	 Z = Z*0.02;    // camera angle thingy.
	 nx = X / Z;
	 ny = Y / Z;

      // end point of line
	 global(T[i][1].x,T[i][1].y,T[i][1].z,&X,&Y,&Z);
	 Z = Z*0.02;    // camera angle thingy.
	 nx2 = X / Z;
	 ny2 = Y / Z;

      // check to make sure the line is within bounds
      if ((nx >-1) && (nx <320) && (ny >0) && (ny <200) &&
	  (nx2>-1) && (nx2<320) && (ny2>0) && (ny2<200))
	Line(nx,ny,nx2,ny2,13,Vaddr);
    }
  }
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// ClearPoints() - This clears the T object from the virtual      //
//                 screen ... believe it or not, this is faster than a     //
//                 straight cls(0,vaddr);                                  //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void ClearPoints() {

  int i, nx, ny, nx2, ny2, temp;

  for (i=0; i<MAXLINES; i++) {
    if ((T[i][0].z+Zoff<0) && (T[i][1].z+Zoff<0)) {

	  global(T[i][0].x,T[i][0].y,T[i][0].z,&X,&Y,&Z);

	 Z = Z*0.02;    // camera angle thingy.
	 nx = X / Z;
	 ny = Y / Z;

      // end point of line
	  global(T[i][1].x,T[i][1].y,T[i][1].z,&X,&Y,&Z);
	 Z = Z*0.02;    // camera angle thingy.
	 nx2 = X / Z;
	 ny2 = Y / Z;
      // check to make sure the line is within bounds
      if ((nx >-1) && (nx <320) && (ny >0) && (ny <200) &&
	  (nx2>-1) && (nx2<320) && (ny2>0) && (ny2<200))
	Line(nx,ny,nx2,ny2,0,Vaddr);
    }
  }
}

/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// MoveAround() - This is the main display function.  First it brings the  //
//                object towards the viewer by increasing the Zoff, then   //
//                it passes control to the user.                           //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

void MoveAround() {

  // For some reason, the values we defined Xoff, Yoff, and Zoff to be in
  // the function SetUpPoints() won't hold until this point.  If you know
  // the reason, please send it to r3cgm@dax.cc.uakron.edu
  Xoff =  -1650;  // redefined
  Yoff =  -550;  // redefined
  Zoff = -550;  // redefined

  int deg=0, i;
  byte ch=1; // assign a dummy value to ch

  Cls(0,Vaddr);

  //  DrawLogo();

/*  for (i=(-256); i<(-39); i++) {
    Zoff = i * 2;
    RotatePoints(deg,deg,deg);
    DrawPoints();
    Flip(Vaddr,VGA);
    ClearPoints();
    deg = (deg + 5) % 360;
  }*/

  do {

    if (kbhit()) {
      ch = getch();
      switch (ch) {
	// We are not going to use toupper() because if we did, we'd have
	// to include the whole ctype.h file.  This might take a little more
	// time, but the program will be smaller.  We already have 7 include
	// files, and its getting a bit rediculous.
	case 'A': case 'a': Zoff += 15; break;  // away
	case 'Z': case 'z': Zoff -= 15; break;  // toward
	case ',':           Xoff -= 15; break;  // left
	case '.':           Xoff += 15; break;  // right
	case 'S': case 's': Yoff -= 15; break;  // down
	case 'X': case 'x': Yoff += 15; break;  // up
	case 75:            A -= 0.1; break;  // up
	case 77:            A += 0.1; break;  // up
	case 72:            B -= 0.1; break;  // up
	case 80:            B += 0.1; break;  // up
	case '+':            C -= 0.1; break;  // up
	case '-':            C += 0.1; break;  // up
	case ' ':            C = C; break;  // up
      }
    }
    DrawPoints();
    Flip(Vaddr,VGA);
    ClearPoints();
    RotatePoints(deg,deg,deg);
    deg = (deg + 5) % 360;

    // if the key pressed above was 0 (i.e. a control character) then
    // read the character code
//    if (ch == 0) ch = getch();
    delay(150);
  } while (ch != 27); // if the escape code was 27 (escape key) then exit
}
