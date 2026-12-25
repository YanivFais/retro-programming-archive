################################################################################
#                        RobSim Project Makefile                               #
#                                                                              #
################################################################################

LIBS = -lrobgr -lglut -lGL -lGLU -lm 

CC = g++

CFLAGS = -O -Wall -I/usr/X11R6/include/

LIBRARIAN = ar

LIBFLAGS = r

LDFLAGS=-Wall -L . -L/usr/X11R6/lib

RM = rm -f

SOURCES = Assignment.cpp BinOp.cpp Cannon.cpp Conditional.cpp CPU.cpp \
Engine.cpp Event.cpp Expression.cpp FunctionCall.cpp JHashtable.cpp \
MathFunc.cpp Missile.cpp Parser.cpp Positions.cpp Radar.cpp Robot.cpp \
RobSim.cpp RobotTurningUnit.cpp RobotUnit.cpp RSException.cpp RSMath.cpp \
Simulation.cpp Statement.cpp StrVector.cpp TokensStream.cpp Value.cpp

OBJECTS := $(patsubst %.c,%.o,$(SOURCES))

LIBSOURCES = robgr.c
LIBOBJECTS := $(patsubst %.c,%.o,$(LIBSOURCES))

.c.o:
	$(CC) -c $(CFLAGS) $<

all: librobgr.a robsim

robsim: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

librobgr.a: $(LIBOBJECTS)
	$(LIBRARIAN) $(LIBFLAGS) $@ $^

clean: 
	$(RM) *.o *.a *~

depend:
	$(CC) -M $(SOURCES) > .depend

-include .depend

