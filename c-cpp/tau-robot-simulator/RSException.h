/*****************************************************************************
 * RSException.h: interface for the RSException class.                       *
 * this class deals exceptions                                               *
 *****************************************************************************/

#if !defined(_RSEXCEPTION_H)
#define _RSEXCEPTION_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000




class RSException  
{
	int errno, // error type
		line;  // happend in line
	const char * str; // in that line it was written
	char * fileName; // the file which it happend in

public:

    RSException(char * fileName,int errno);
	RSException(char * fileName,int errno,int line);
	RSException(char * fileName,int errno,int line,const char * str);
	virtual ~RSException();

	// error output
	void print();
};


// global function - assures memory allocation went fine...
void RSMallocAssert(void * p);

#endif // !defined(_RSEXCEPTION_H)
