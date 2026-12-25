/********************************************************************
 * StrVector.cpp: implementation of the StrVector class.            *
 *  a class handling a vector of strings                            *
 ********************************************************************/

#include <string>
#include "StrVector.h"
#include "robsdefs.h"
#include "RSException.h"
#include <stdio.h>

/**************************** PUBLIC *********************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// basic constructor 
StrVector::StrVector()
{
	pointer = 0; // uninitialized
	lineNumber = 1;
}

// destructor - delete all
StrVector::~StrVector()
{
	while (size()>0) {
		pop_back();
	}
}

// toString() - return this line as a combined string for output
string * StrVector::toString()
{
  char lineString[10] = "123456789";
  sprintf(lineString,"%d",lineNumber); // assumption:line isn't 
  string * fullString = new string("[Line "),word; // larger than 10E10...
  RSMallocAssert((void*)fullString);
  fullString->append(lineString);
  fullString->append("] ");
  unsigned pos=1,i;
  iterator marker = begin();
  char chars[MAXLINE];
  while ( pos++<=size()) {
    for (i=0;i<(*marker).length();i++)
		chars[i] = tolower(((*marker).c_str()) [i]);
	chars[i] = '\0'; // NULL
	word = *(marker++);
	fullString->append(word); 
    if (   (  !strcmp(chars,"if"))
		  || (!strcmp(chars,"elseif"))
		  || (!strcmp(chars,"endif"))
		  || (!strcmp(chars,"while"))
		  || (!strcmp(chars,"endwhile")) )
	    fullString->append(" ");
  }
  return fullString;
}

// is end of line ?
bool StrVector::eoln()
{
  return (pointer>size());
}



// get next word in lowercase (move forward or not)
string StrVector::next(bool increase=true)
{
	if (pointer==0) { 
		tokenPtr = begin();  // initialize
		pointer = 1;
	}
    if (tokenPtr==end()) // eoln ?
	    return *begin();
	char word[MAXLINE] = {0};
	for (unsigned i=0;i<(*tokenPtr).length();i++)
		word[i] = tolower(((*tokenPtr).c_str()) [i]);
    string token(word);
    if (increase) {
	    pointer++;
        tokenPtr++;
	}
    return token;
}

//advance "stream"
void StrVector::operator ++(int)
{
  pointer++;
  tokenPtr++;
}

//withdraw "stream"
void StrVector::operator --(int)
{
  pointer--;
  tokenPtr--;
}
