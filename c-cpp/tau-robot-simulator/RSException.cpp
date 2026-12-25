/***************************************************************************
 * RSException.cpp: implementation of the RSException class.               *
 * this class deals exceptions                                             *
 ***************************************************************************/

#include "RSException.h"
#include "robsdefs.h"
#include <stdio.h>


/**************************** PUBLIC ***************************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

//diffrent constructors
RSException::RSException(char * fileName,int errno)
{
  this->fileName = fileName;
  this->errno = errno;
  str = NULL;
}

//destructor
RSException::~RSException()
{
}

// print error message to stderr according to exception
void RSException::print()
{
  switch (errno) {
	case ERR_NOT: // line 
		fprintf(stderr,"Error:parsing %s,line %d,expecting '!='\n",
			fileName,line);	break;
	case ERR_ENDIF:
		fprintf(stderr,"Error:parsing %s,endif with no if:\n%s\n",
			fileName,str);	break;	
	case ERR_ENDWHILE:
		fprintf(stderr,"Error:parsing %s,endwhile with no while:\n%s\n",
			fileName,str);	break;
	case ERR_ROUTINEEND:
		fprintf(stderr,"Error:parsing %s,} but if/while not closed:\n%s\n",
			fileName,str);	break;
	case ERR_STAT:
		fprintf(stderr,"Error:parsing %s,unreconginzed statement:\n%s\n",
			fileName,str);	break;
	case ERR_EQUAL:
		fprintf(stderr,"Error:parsing %s,expecting '=':\n%s\n",
			fileName,str);	break;
	case ERR_ROUTINE:
		fprintf(stderr,"Error:parsing %s,undefined function or command:\n%s\n",
			fileName,str);	break;
	case ERR_ELSIF:
		fprintf(stderr,"Error:parsing %s,elseif with no if/elseif:\n%s\n",
			fileName,str);	break;
	case ERR_ELIF:
		fprintf(stderr,"Error:parsing %s,else with no if/elseif:\n%s\n",
			fileName,str);	break;
	case ERR_VAR:
		fprintf(stderr,"Error:parsing %s,bad variable:\n%s\n",
			fileName,str);	break;
	case ERR_CBRACK:
		fprintf(stderr,"Error:parsing %s,expecting ')':\n%s\n",
			fileName,str);	break;
	case ERR_PSIK:
		fprintf(stderr,"Error:parsing %s,expecting ',':\n%s\n",
			fileName,str);	break;
	case ERR_OBRACK:
		fprintf(stderr,"Error:parsing %s,expecting '(':\n%s\n",
			fileName,str);	break;
	case ERR_RO_VAR:
		fprintf(stderr,"Error:parsing %s,read only variable:\n%s\n",
			fileName,str);	break;
	case ERR_MALLOC1:
		fprintf(stderr,"RUN TIME Error: Memory allocation failed!\n");break;
	case ERR_MALLOC:
		fprintf(stderr,"Error:%s:Memory allocation error.\n%s\n",
			fileName,str);	break;
	case ERR_STRTFUNC:
		fprintf(stderr,
			"Error:parsing %s,bad function start or illegal name!\n%s\n",
			fileName,str);	break;
	case ERR_FOPEN:
		fprintf(stderr,"Error:unable to open file %s\n",fileName);	break;
	case ERR_NOPU:
		fprintf(stderr,"Error:parsing %s,no PowerUp.\n",fileName);	break;
	case ERR_NAME:
		fprintf(stderr,"Error:parsing %s,illegal name:\n%s\n",
			fileName,str);	break;
	case ERR_EXP:
		fprintf(stderr,"Error:parsing %s,expecting <expression>:\n%s\n",
			fileName,str);	break;
	case ERR_SEXP:
		fprintf(stderr,"Error:parsing %s,expecting simple <expression>:\n%s\n",
			fileName,str);	break;
	case ERR_SYNT:
		fprintf(stderr,"Error:parsing %s,bad syntax !\n%s\n",
			fileName,str);	break;
	case ERR_CUR_BRACK:
		fprintf(stderr,"Error:parsing %s,nested brackets!\n%s\n",
			fileName,str);	break;
	case ERR_FUNCDEF:
		fprintf(stderr,"Error:parsing %s,routine already defined!\n%s\n",
			fileName,str);	break;
	case ERR_EVAR:
		fprintf(stderr,"Error:parsing %s,expecting variable!\n%s\n",
			fileName,str);	break;
	case ERR_EASGN:
		fprintf(stderr,"Error:parsing %s,expecting assignment!\n%s\n",
			fileName,str);	break;
	case ERR_2MANY:
		fprintf(stderr,"Unable to add robot %s,robot number exceed %d..\n",
			fileName,MAX_ROBOTS);	break;
	case ERR_TTIMES:
		fprintf(stderr,"Error: unables to perform tournament %d times\n",
					line);	break;
	case ERR_LFILE:
		fprintf(stderr,"Error: unable to open log output file %s\n",
					fileName);	break;
	case ERR_CMDLN:
           fprintf(stderr,"Error:bad command line !,argument:%s\n",str);
           fprintf(stderr,
       "Expecting:%s {[-d <file>] [-t <times>][-s]} [-v] <robot1.bot> [...]\n",
	    fileName);	break;
	case ERR_REGPRIOR:
		fprintf(stderr,"Error: %s registerd event in illegal priority!\n%s\n",
					fileName,str);	break;
	}
}







// more constructurs
RSException::RSException(char * fileName,int errno,int line)
{
  this->fileName = fileName;
  this->errno = errno;
  this->line = line;
  str = NULL;
}
RSException::RSException(char * fileName,int errno,int line,const char * str)
{
  this->fileName = fileName;
  this->errno = errno;
  this->line = line;
  this->str = str;
}

//RSMallocAssert - sends malloc exception if p is null
void RSMallocAssert(void * p)
{
	if (!p) 
       throw (new RSException("RUN TIMR ERROR:",ERR_MALLOC1));
}
