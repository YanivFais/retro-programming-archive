/****************************************************************
 * TokensStream.h: interface for the TokensStream class.        *
 *  a class handling with the text file as tokens stream        *
 ****************************************************************/

#if !defined(_TokensStream_H)
#define _TokensStream_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include <vector>
#include <iterator>
#include <stdio.h>
#include "robsdefs.h"
#include "StrVector.h"

using namespace std ;


class TokensStream : public vector<StrVector *> 
{

private:

    string empty; // the null string for return
	iterator line; // current line ptr
	unsigned int pointer; // line index

	// helper
    int tokenize(char textLine[],int &index,char word[]);

public:

    TokensStream();
	virtual ~TokensStream();
    
	// initilizer
	void makeStream(char * fileName);
	void reset();


	//get next word/line in stram
	string next(bool advance=true);
	string * getString();

	// advance stream
	void operator ++(int);
	void operator >>=(int i);
	void operator <<=(int i);
	
	// stream status
	bool eoln();
	bool eof();

};

#endif // !defined(_TokensStream_H)
