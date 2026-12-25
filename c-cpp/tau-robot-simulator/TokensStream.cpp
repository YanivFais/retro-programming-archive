/**************************************************************************
 * TokensStream.cpp: implementation of the TokensStream class.            *
 *  a class handling with the text file as tokens stream                  *
 **************************************************************************/

#include "TokensStream.h"
#include "RSException.h"
#include <string>
/**************************** PUBLIC **************************************/

//basic constructor
TokensStream::TokensStream()
{
  pointer = 0; // uninitialized
}

//destructor
TokensStream::~TokensStream()
{
	for (unsigned i=0;i<size();i++)
		delete (*this)[i];
}

/* makeStream  - transform input file to a TokensStream                   *
 * arguments: fileName - input file name                                  *
 * return : void but throws exception if error                            */
void TokensStream::makeStream(char * fileName)
{
    char word[MAXLINE],textLine[MAXLINE],*neof ;
	FILE * file = fopen(fileName,"r");
	if (!file)
		throw (new RSException(fileName,ERR_FOPEN));
	int end,lineWordCount=1,line=1,index;
	StrVector * lineStr;
	do { // reads whole file 
		lineStr = new StrVector();
        RSMallocAssert((void*)lineStr);
        lineWordCount = index = end = 0;
   	    neof = fgets(textLine,MAXLINE,file); // read one line
		while (neof && end!=EOLN  && end!=EOF) 
		{
			try {
		      end=tokenize(textLine,index,word);
			  if (end==ERR_NOT)
 		  		 throw (new RSException(fileName,ERR_NOT,line));
			  if (word[0]) { // a word exist
			    string str(word);
			    lineStr->push_back(str);
	            lineWordCount++;
			  }
			}
			catch (RSException * error) {
				delete lineStr;
				throw (error);
			}
		} // end of line read
		if (end!=EOF && lineWordCount!=0) { // end of line & found words
		    lineStr->setLine(line);
			push_back(lineStr);
		}
		else delete lineStr;
		line++;
	} while (end!=EOF && neof); // end of file
	fclose(file);
	reset();
}

//getString - return current line as string
string * TokensStream::getString()
{
	reset();
	return begin()!=end() ? (*line)->toString() : NULL;
}


// returns next word in "stream"..
string TokensStream::next(bool advance)
{
    reset();
	if (!(*line)->eoln()) 
       return (*line)->next(advance);
    return empty;
}

void TokensStream::reset()
{
	if (pointer==0 || eof()) { // initialize
		line = begin();
		pointer = 1;
	}
}
//is "stream" over ?
bool TokensStream::eof()
{
  return (pointer>size());
}

//move line ahead
void TokensStream::operator ++(int)
{
  reset();
  pointer++;
  line++;
}

// end of line ? 
bool TokensStream::eoln()
{
  reset();
  return (*line)->eoln();
}

// shift right word in line 
void TokensStream::operator >>=(int i)
{
  reset();
  while (i-->0)
    (**line)++;
}

// shift left word in line 
void TokensStream::operator <<=(int i)
{
  reset();
  while (i-->0)
    (**line)--;
}








/**************************** PRIVATE *************************************/

/* tokenize - reads next word from input file to word[]                   *
 * argument: textLine - the line string from the file                     *
 *           index- location withing textLine to stars from (changes!)    *
 *           word[] - pointer to location of word to be placed            * 
 * return : end of file or line otherwise true but false for error        */
int TokensStream::tokenize(char textLine[],int &index,char word[])
{
	int ch,ch2,count=0;
	while ((ch=textLine[index++]) !=EOF)
	{
	  switch (ch) {
		case '+':case '-':case '*':	case '/':case '(':case ')':
		case ',':case '{':case '}': // make seperate word
				    if (count==0) {
				       word[count]= ch;
					   word[count+1]='\0'; // NULL terminated
					   return true;
					}
					else {
						index--;
  					    word[count]='\0'; // NULL terminated
						return true;
					}
		case '$': case '%': // make sperate word
			      if (count>0) 
					  return false;
				  word[count] = ch;
  				  word[count+1]='\0';
			      return true;
		case '!': //!=
		case '=': // = or ==
		case '<': 
		case '>': // <= or >= or < or >
				 if (count>0) {
					word[count] ='\0'; // NULL terminated
					index--;
					return true;
				 }
			     word[count++] = ch;
				 ch2=textLine[index++];
				 if (ch2 == '=') {
					 word[count] = '=';
					 word[count+1]='\0'; // NULL terminated
					 return true;
				 }
				 else if (ch=='!')
					 return ERR_NOT;
				 index--;
				 word[count]='\0'; // NULL terminated
				 return true;
		case '\0':
	    case EOLNCR: // stop the line
	    case EOLN: // stop the line
			     word[count]='\0'; // NULL terminated
				 return EOLN;
		case '#': // pause the word ,ignore rest of line
				  if (count>0) 
					  count++;
				  word[count]='\0'; // NULL terminated
				  return EOLN;
				  break;
	    case ' ': // stop the word and later ignore
	    case TAB:
		        if (count>0) {
				   word[count]='\0'; // NULL terminated
				   return true;
				}
		        break; //tab
        case '"':  // stop the word and later get all until next "
		        if (count>0) {
  				   index--;
				   word[count]='\0'; // NULL terminated
			   	   return true;
				}
				do {
				  word[count++] = ch;
				  ch = textLine[index++]; 
				} while (ch!='"' && ch!=EOF && ch!=0 && ch!=EOLN);
				word[count++] = ch;
				word[count] = '\0'; // NULL terminated
				return true;
	
	    default:word[count++] = ch; 
	  }
	}
	word[count] = '\0'; // NULL terminated
	return EOF;
}


