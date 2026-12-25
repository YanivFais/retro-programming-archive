/****************************************************************
 * StrVector.h: interface for the StrVector class.              *
 *  a class handling a vector of strings                        *
 ****************************************************************/

#if !defined(_StrVector_H)
#define _StrVector_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <iterator>
#include <vector>

using namespace std ;

class StrVector  : public vector<string>
{
	unsigned int lineNumber;  // line number in original text
	unsigned int pointer; // points to word in line "stream"
	iterator tokenPtr; // word iterator

  public:

    StrVector();
	virtual ~StrVector();
	
	void setLine(unsigned l) { lineNumber = l; }

	// get next word/line
    string * toString();
    string next(bool increase);
	
	// advance stream
	void operator ++(int);
	void operator --(int);

	// line status
    bool eoln();

};


#endif 
