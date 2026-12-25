/*****************************************************************************
 * Parser.cpp: implementation of the Parser class                            *
 * a class dealing with parsing a file into a robot routines                 *
******************************************************************************/

#include "Parser.h"
#include "robsdefs.h"  
#include "RSException.h"  
#include "RSMath.h"  
#include <string>

//stringHashCode  - returns hash code of string !
// must be declared here ..
static const int MASQUE = sizeof(int) - 1;
unsigned stringHashCode (const string &str)
{
	int hash = STRING_PRIME_NUMBER;
	int i = 0;
	while ( (str.c_str())[i] ) {
		hash += (str.c_str())[i] << (8 * (i & MASQUE));
		i++;
	}
	return hash;
}

/****************************** PUBLIC ***************************************/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// basic constructor
Parser::Parser()
{
  routinesMap.setHashFunction(intHashCode);
  lVars.setHashFunction(stringHashCode);
  gVars.setHashFunction(stringHashCode);  
  routines.setHashFunction(stringHashCode);  
}

// destructor
Parser::~Parser()
{
	while (!typeStack.empty())
 	  typeStack.pop();
	while (!condStack.empty())
  	  condStack.pop();
	while (!postStack.empty())
	  postStack.pop();
	while (!whileStack.empty())
	  whileStack.pop();
}

/************************** PRIVATE ******************************************/

/* parseError - create exception to be thrown,also delete memory             *
 * arguments: errnum - type of error                                         *
 *            line - line number (default 0)                                 *
 * return : the exception created                                            */
RSException * Parser::parseError(const int errnum,int line)
{
  string * str1 = tokens.getString();
  const char * str = (str1) ? str1->c_str() : NULL;
  return new RSException(fileName,errnum,line,str);
}


/* isStrBinaryOperator - check a string for holding a binary operator        *
 * arguements : str - input string                                           *
 * return : false if not a binary type OW the binary type,i.e "+" -> PLUS    */
int Parser::isStrBinaryOperator(string str)
{
	if (str=="+") return PLUS;
	else if (str=="-") return MINUS;
	else if (str=="*")	return MULT;
	else if (str=="/")	return DIV;
	else if (str=="<")	return SMALL;
	else if (str==">")	return LARGE;
	else if (str=="<=")	return SMALL_OR_EQUAL;
	else if (str==">=")	return LARGE_OR_EQUAL;
	else if (str=="==")	return EQUAL;
	else if (str=="!=") return NOT_EQUAL;
	return false;
}

/* isStrNumber - check if a string holds a number                            *
 * arguments: str - a string                                                 *
 * return : false if not a number                                            */
int Parser::isStrNumber(string str)
{	
	bool after=false;
	for (unsigned i=0;i<str.length();i++) {
	  if (isdigit((str.c_str())[i]))
		  continue;
	  else if ((str.c_str())[i]=='.')
		      if (!after)
    		    after=true;
 		      else return false;
  	       else return false;
	}
    return true;
}

/* isLegalName - checks for string holdine a legal language name             * 
 * arguments : str - input string                                            *
 * return : false if illegal,true o.w                                        */
int Parser::isLegalName(string str)
{
	if (!(isalpha(str.c_str()[0])))	return false;
	for (unsigned int i=1;i<str.length();i++)
  	  if (!(isalnum(str.c_str()[i])))
			return false;
	if (str=="if" || str=="endif" || str=="elseif" || str=="else" ||
		str=="while" || str=="endwhile") // no reserved word !
		return false;
	return true;
}		

/* isStrMathFunc - checks for string holding a math function                 *
 * arguments : str - input string                                            *
 * return : false if not math function , OW the type,i.e "sin" -> Tasin      */
int Parser::isStrMathFunc(string str)
{
	if (str=="sin")	return Tsin;
	else if (str=="cos") return Tcos;
	else if (str=="tan") return Ttan;
	else if (str=="asin") return Tasin;
	else if (str=="acos") return Tacos;
	else if (str=="atan") return Tatan;
	else if (str=="sqrt") return Tsqrt;
	else if (str=="round") return Tround;
	else if (str=="random") return Trandom;
	return false;
}

/* isStrInternalRoutine - checks for string holding an internal routine      *
 * arguments : str - input string                                            *
 * return : false if not internal, OW the type,i.e "shoot" -> SHOOT_ROUTINE  */
int Parser::isStrInternalRoutine(string str)
{
	if (str=="scan") return SCAN_ROUTINE;
	else if (str=="shoot") return SHOOT_ROUTINE;
	else if (str=="forward") return FORWARD_ROUTINE;
	else if (str=="stop") return STOP_ROUTINE;
	else if (str=="turnleft") return TURN_LEFT_ROUTINE;
	else if (str=="turnright") return TURN_RIGHT_ROUTINE;
	else if (str=="turnto") return TURN_TO_ROUTINE;
	else if (str=="cannonleft")	return CANNON_LEFT_ROUTINE;
	else if (str=="cannonright") return CANNON_RIGHT_ROUTINE;
	else if (str=="radarleft") return RADAR_LEFT_ROUTINE;
	else if (str=="radarright") return RADAR_RIGHT_ROUTINE;
	else if (str=="cannonturnto") return CANNON_TURN_TO_ROUTINE;
	else if (str=="radarturnto") return RADAR_TURN_TO_ROUTINE;
	else if (str=="clearcollide") return CLEAR_COLLIDE_ROUTINE;
	else if (str=="block") return BLOCK_ROUTINE;
	else if (str=="print") return PRINT_ROUTINE;
	else if (str=="registeridle") return REGISTER_IDLE_ROUTINE;
	else if (str=="registermissile") return REGISTER_MISSILE_ROUTINE;
	else if (str=="registercollision") return REGISTER_COLLISION_ROUTINE;
	else if (str=="registertargetdetect")return REGISTER_TARGET_DETECT_ROUTINE;
	else if (str=="return") return RETURN_ROUTINE;
	return false;
}

/* NumberOfArgumetsOfInternalRoutine - return the number of                  *
 * arguments for a routine                                                   *
 * argumetns : routine - routine type                                        *
 * return : the above number ,false for error                                */
int Parser::NumberOfArgumentsOfInternalRoutine(int routine)
{
	switch (routine) {
		case SCAN_ROUTINE: return 0;
		case SHOOT_ROUTINE: return 0;
		case FORWARD_ROUTINE: return 1;
		case STOP_ROUTINE: return 0;
		case TURN_LEFT_ROUTINE: return 1;
		case TURN_RIGHT_ROUTINE: return 1;
		case TURN_TO_ROUTINE: return 1;
		case CANNON_LEFT_ROUTINE: return 1;
		case CANNON_RIGHT_ROUTINE: return 1;
		case RADAR_LEFT_ROUTINE: return 1;
		case RADAR_RIGHT_ROUTINE: return 1;
		case CANNON_TURN_TO_ROUTINE: return 1;
		case RADAR_TURN_TO_ROUTINE: return 1;
		case CLEAR_COLLIDE_ROUTINE: return 0;
		case BLOCK_ROUTINE: return 0;
		case PRINT_ROUTINE: return 1;
		case REGISTER_IDLE_ROUTINE: return 1;
		case REGISTER_MISSILE_ROUTINE: return 2;
		case REGISTER_COLLISION_ROUTINE: return 2;
		case REGISTER_TARGET_DETECT_ROUTINE: return 2;
		case RETURN_ROUTINE: return 1;
		case 0: return false;
	}
	return false;
}





/* addRobotInternalVars - add robot's variables to global variables map      */
void Parser::addRobotInternalVars()
{
	globalsCount = -1;
	char * rVars[INTERNAL_VARS]={"targetdistance","targetheading","targetx",
		"targety","istargetwall","istargetrobot","robotheading",
		"cannonheading","robotx","roboty","radarheading","collidewall",
		"colliderobot","myenergy","false","true"};
	string xVars[INTERNAL_VARS];
	for (int j=0;j<INTERNAL_VARS;j++) 
		xVars[j].append(rVars[j]);
	for (int i=0;i<INTERNAL_VARS;i++) 
		gVars.put(xVars[i],++globalsCount);
}

/* parseRoutinevariable - read a name of function from tokens in location    *
 * return: the Value created,throw exception for error                       */
Value*  Parser::parseRoutineVariable(void)
{
  string strVar = tokens.next();
  if (!routines.containsKey(strVar))
	  throw parseError(ERR_VAR);
  float v =  (float) routines[strVar]; // reads variable which is a function 
  Value * value = new Value(v,true,false); 
  RSMallocAssert((void*)value);
  return value;
}

/* diagnoseLine - find the line type                                         *
 * arguments : firstWord - 1st word of the line                              *
 * return : line type as declared above                                      */
int Parser::diagnoseLine(string firstWord)
{
	if (firstWord=="$")	return ASSIGN_LOCAL_VAR;
	else if (firstWord=="%") return ASSIGN_GLOBAL_VAR;
	else if (firstWord=="if") return CONDITIONAL;
	else if (firstWord=="elseif") return CONDITIONAL_ELSEIF;
	else if (firstWord=="else") return CONDITIONAL_ELSE;
	else if (firstWord=="endif") return CONDITIONAL_END;
	else if (firstWord=="while") return WHILE_LOOP;
	else if (firstWord=="endwhile") return WHILE_LOOP_END;
	else if (firstWord=="}") return ROUTINE_END;
	else if (firstWord=="{") return ROUTINE_START;
	else if (isLegalName(firstWord)) return USER_ROUTINE_CALL;
    return false;
}

/* parse a string which is inside print()                                    *
 * return: the created value,throws exception if error                       */
Value *  Parser::parsePrintArgument(void)
{
    Value * value=NULL;
	if (tokens.eoln())
       throw parseError(ERR_EVAR);
	string token = tokens.next();
    const char * fullString = token.c_str();
	if (fullString[0]=='"' &&  // a string,take off ""
   	    fullString[strlen(fullString)-1]=='"') {
           string str(fullString+1,strlen(fullString)-2);
   	       value = new Value(str);
           RSMallocAssert((void*)value);
	} else { // variable not a string
	  tokens<<=1; // move back one word
	  value = parseValue();
	}
	return value;
}

/* parseValue - read a variable from tokens in location                      *
 * arguments:positiveOnly - indicator for a varialble withing                *
 *           a registerXXX(..,var) so var can't be smaller than 1            *
 * return: the Value created,throw exception for error                       */
Value * Parser::parseValue(bool positiveOnly)
{ 
  if (tokens.eoln())
	  throw parseError(ERR_EVAR);
  string wordStr1 = tokens.next();
  bool local,number=local=false;
  float v;
  if (isStrNumber(wordStr1)) {  // number
	v = (float)atof(wordStr1.c_str());
	number = true;
  }
  else {
    if (tokens.eoln())
	    throw parseError(ERR_EVAR);
    string wordStr2 = tokens.next();
    if (wordStr1=="-") {  // -number 
	  v = - (float)atof(wordStr2.c_str());
  	  if (positiveOnly && v<GREATEST_PRIORITY) 
		  // happens only when trying to register with 
	  	throw parseError(ERR_REGPRIOR); // illegal priority !
	  number = true;
	}
    else 
	{
		if (!isLegalName(wordStr2))
	      throw parseError(ERR_NAME);

        if (wordStr1=="%") {  //global
	      if (!gVars.containsKey(wordStr2)) { // add variable
		    v = ++globalsCount;
	        gVars.put(wordStr2,(int)v);
		  }
	      else v = (float)gVars[wordStr2];
	      local = false;
		}
        else if (wordStr1=="$") {  // local
	      if (!lVars.containsKey(wordStr2)) { // add variable
   		    v = ++localsCount;
	        lVars.put(wordStr2,(int)v);
		  }
	      else v = lVars[wordStr2];
	      local = true;
		} else throw parseError(ERR_VAR);
	} 
  } 
  Value * value = new Value(v,local,number); // create the value
  RSMallocAssert((void*)value);
  return value;
}













/* parseMathFunc - read a math func  from tokens in location                 *
 *  arguments:unc - the function type                                        *
 * return: a pointer to the expression created                               */
Expression * Parser::parseMathFunc(int func)
{
  Value * value1,*value2;
  MathFunc * math_func;
  if (tokens.next()=="(") 
  {
	  value1 = parseValue();
      if (func>0) { // one variable
		  if (tokens.next()==")") {
   		      if (!tokens.eoln()) 
				throw parseError(ERR_SEXP);
			math_func = new MathFunc(func,value1,NULL);
			if (!math_func)  {
			    delete value1;
				throw parseError(ERR_MALLOC);
			}
  			return (Expression*) math_func;
		  } else throw parseError(ERR_CBRACK);
	  }
	  else { // two variables
		  if (tokens.next()==",") {
			value2 = parseValue();
            if (tokens.next()==")") {
				 if (!tokens.eoln())
					throw parseError(ERR_SEXP);
	 		     math_func = new MathFunc(func,value1,value2);
				  if (!math_func) {
					  delete value1;
					  delete value2;
					  throw parseError(ERR_MALLOC);
				  }
				  return (Expression *) math_func;
			 } else throw parseError(ERR_CBRACK);
		  } else throw parseError(ERR_PSIK);
	  }    
  }  
  /*else*/ throw parseError(ERR_OBRACK);
}

/* parseExpression - read an  expression from tokens in location             *
 * return: a pointer to the expression created                               */
Expression * Parser::parseExpression()
{
  if (tokens.eoln())
	  throw parseError(ERR_EXP);
  string wordStr = tokens.next();
  int func;
  Value * value1,*value2;
  BinOp * bin;
  if ((func=isStrMathFunc(wordStr))) // math function
	  return parseMathFunc(func);
  tokens<<=1; // move back one word
  value1 = parseValue();
  if (tokens.eoln()) // only a variable
	  return (Expression*)value1;
  //else { // binnary operator
    int bin_op = isStrBinaryOperator(tokens.next());
    if (bin_op) {
		try {
		  value2 = parseValue();
		} catch (RSException * error) {
			delete value1;
			throw (error);
		}
		if (!tokens.eoln()) {
			delete value1;
			delete value2;
			throw parseError(ERR_SEXP);
		}
		bin = new BinOp(bin_op,value1,value2);
		if (!bin) {
			delete value1;
			delete value2;
			throw parseError(ERR_MALLOC);
		}
		return (Expression*)bin;
	}
	else throw parseError(ERR_SYNT);
}

/* parseAssignment - read an assignment from tokens in location              *
 * will also add variable to tokens if not exist                             *
 * arguments:local - indicator for local variable assignment                 *
 * return: a pointer to the assignment created                               */
Assignment * Parser::parseAssignment(bool local)
{
	string * str = tokens.getString();
    if (tokens.eoln())
	  throw  parseError(ERR_EASGN);
	string wordStr = tokens.next();
	if (!isLegalName(wordStr))
		throw parseError(ERR_NAME);
	
	int varNumber;
	bool exist =  (local) ? (lVars.containsKey(wordStr)) 
		                  : (gVars.containsKey(wordStr));
	if (!exist) { // havn't fount this var so add it 
		if (local)  
			lVars.put(wordStr,++localsCount);
		else 
			gVars.put(wordStr,++globalsCount);
	}
	varNumber=(local) ? lVars[wordStr] : gVars[wordStr];
	if (varNumber<INTERNAL_VARS && !local && varNumber) // assignment 
		throw parseError(ERR_RO_VAR); // to internal !
	if (!tokens.eoln() && tokens.next()=="=") {
		Expression * exp = parseExpression();
		Assignment * asgn = new Assignment(varNumber,local,exp,str);
		if (!asgn) {
			delete exp;
			throw parseError(ERR_MALLOC);
		}
		statVector->push_back(asgn);
		return asgn;
	}
	/*else*/ throw parseError(ERR_EQUAL); 
}














/* parseFunctionCall - read a  function call from tokens in location         *
 * will also add variable to tokens if not exist                             *
 * return: a pointer to the function call created                            */
FunctionCall * Parser::parseFunctionCall()
{
	string * str = tokens.getString();
	int routine,argNum; // routine map code/arguments number
	tokens<<=1; // move back one word
	string wordStr = tokens.next();
	FunctionCall * fc=NULL;
	if ((routine=isStrInternalRoutine(wordStr))) { // robot command
		if (tokens.next()=="(") {
			Value * arg1=NULL,*arg2=NULL; 
			bool onlyPositive = false;
			argNum = NumberOfArgumentsOfInternalRoutine(routine);
			switch (argNum) { // arguments number
				case 1:
					if (routine==REGISTER_IDLE_ROUTINE)  // read a pointer
						arg1 = parseRoutineVariable(); 
					else if (routine==PRINT_ROUTINE)  // print
				       arg1 = parsePrintArgument();
					else  arg1 = parseValue(); // normal
				    break;
				case 2:
				  if (routine<0)  {// register something ,read pointer
					arg1 = parseRoutineVariable(); 
					onlyPositive = true; // allow var in  registerXX(f,var) 
				  }                     // to be a positive number only !
				  else
					arg1= parseValue();
				  if (tokens.eoln() || tokens.next()!=",") 
					  throw parseError(ERR_PSIK); 
				  try {
				   arg2 = parseValue(onlyPositive);
				  } catch (RSException * error) {
					  delete arg1;
					  throw (error);
				  }
				  break;
			}
			if (!tokens.eoln() && tokens.next()==")") {
				fc = new FunctionCall(routine,arg1,arg2,false,str);
				if (!fc) {
					if (arg1) delete arg1;
					if (arg2) delete arg2;
			        throw parseError(ERR_MALLOC);
				}
			} else throw parseError(ERR_CBRACK); // no ')')
		} else throw parseError(ERR_OBRACK); //no '(' 
	}
	else 
		if (routines.containsKey(wordStr)) { // user routine
			routine=routines[wordStr];  
			if (tokens.next()!="(")
				throw parseError(ERR_OBRACK);
		    if (tokens.next()!=")") 
				throw parseError(ERR_CBRACK);
        	fc = new FunctionCall(routine,NULL,NULL,true,str);
            RSMallocAssert((void*)fc);
		} else throw parseError(ERR_ROUTINE); 
	if (!tokens.eoln())
		throw parseError(ERR_SYNT);
	statVector->push_back(fc);
	return fc;
}


/* parser modes -  explanation:                                              *
 * when the parser reaches special language words such as if/elseif/endif    *
 * or while/endwhile it changes mode using stack which uses LIFO for these   * 
 * nested statement called typeStack.                                        *
 * using this ability to know what to expect next,i.e elseif cannont come    *
 * prior to if,endwhile prior to while and etc.                              */


/* parsing conditional -  explanation:                                       *
   conditionals are unique since it is neccesery to know where they end and  *
   where is the else condition, also because they can be nested.             *
   therfor stacks were used - one for the else it is named condStack and     *
   the other for the statement after the conditional is closed that stack is *
   named postStack.                                                          *
   when parsing if the parser will continue to read after the if,incase he   *
   reaches else the he does what he needs (elaborated later) and pushes the  *
   created statement to the condStack, then the recursive function returns to*
   the if parsing and pops the else statement from the condStack.if there is *
   no else statement then meat than the else statement is poped from the     *
   next statement.                                                           *
   parsing else if similar to parsing else exept that while prsing elseif    *
   the parser continues to parse as if he is parsing if and then also crates *
   the conditional and pushes it to the condStack (allowing the previous     *
   if to treat it as the else statement)                                     *
   parsing endif is much simpler, the parser parses after the end if and then*
   pushes the created statements to the postStack allowing every one who     *
   needs this statements to reach it.                                        */

/* parseIf- parse statement starting with "if .."                            *
 * return : the statement read                                               */
Statement * Parser::parseIf()
{ 
      string * str = tokens.getString();	
	  Expression * cond = parseExpression();
	  typeStack.push(CONDITIONAL); // change mode
	  tokens++;
	  Statement * ifStatement = parseStatement(); // read next statements
	  Statement * elseStatement = (!condStack.empty())  // else stat..
		  ? condStack.top() 
		  : postStack.top(); 
	  if (!condStack.empty())
		  condStack.pop();
	  postStack.pop(); // clear 
	  Conditional * condIf = 
		  new Conditional(cond,ifStatement,elseStatement,str);
      RSMallocAssert((void*)condIf);
	  statVector->push_back(condIf);
	  return (Statement*)condIf;
}

/* parseIfElif - parse statement starting with "elseif.."                    *
 * return : the statement read                                               */
Statement * Parser::parseIfElif()
{ 
	Statement * elseIfStatement,* elseStatement;
      Expression *cond = parseExpression();
	  typeStack.pop();
      typeStack.push(CONDITIONAL_ELSEIF); // change mode
      string * str = tokens.getString();
	  tokens++;
	  elseIfStatement = parseStatement(); // get next statements
	  if (condStack.empty())  // no "else" then else is after "endif"
	    elseStatement = postStack.top();
	  else { //o.w - else is from condStack..
		   elseStatement = condStack.top();
	       condStack.pop();
	  }
	  Conditional * condElseIf = new Conditional(cond,elseIfStatement,
		  elseStatement,str);
      RSMallocAssert((void*)condElseIf);
	  statVector->push_back(condElseIf);
	  condStack.push(condElseIf);  // push this to be caugh by "if/elseif"
    return postStack.top(); // but return the statement after "endif"
}

/* parseIfElse - parse statement starting with "else.."                      *
 * return : the statement read                                               */
Statement * Parser::parseIfElse()
{ 
    typeStack.pop();
    typeStack.push(CONDITIONAL_ELSE); // change mode
	Statement * s;
		tokens>>=1; // move forward one word
		if (!tokens.eoln())
			throw parseError(ERR_SYNT);
		tokens++;
   	    s = parseStatement(); // get next statements
	condStack.push(s);  // push it so it will be caugh by "if/elseif" 
	return postStack.top(); // but return the statement after "endif"
}

/* parseIfEnd - parse statement starting with "endif.."                      *
 * return : the statement read                                               */
Statement * Parser::parseIfEnd()
{ 
	typeStack.pop(); //change mode - "if" is over!
	Statement * s;
		if (!tokens.eoln())
			throw parseError(ERR_SYNT);
		tokens++;
  	    s = parseStatement(); // get next statement
	postStack.push(s); // push so will be caught by "if/elseif"
	return s;
}

/* parsing while - explanation:                                              *
 * the parses creates an empty conditional statement object and pushes it to *
 * the whileStack (again suits LIFO of the nested statements) and then       *
 * continues to parse after the while statement.                             *
 * when the parser reaches endwhile it pops from the whileStack and returns  *
 * this by that causing a loop !. the parser also (when parsing endwhile)    *
 * reads past the endwhile and pushes the created statement to the postStack,*
 * once the recursive function is done and returns to the initial parsing of *
 * the while it changes (!!!) the created conditional values so that the     *
 * statement if the conditional is true is the interior of the while and the *
 * false conditional statement is poped from the postStack and by so it is   *
 * the statement which is past the "endwhile"                                */
/* parseWhileStart - parse statement starting with "while .."                *
 * return : the statement read                                               */

Statement * Parser::parseWhileStart()
{
	Statement * s,*condWhile=0,*whileStatement;
	string * str = tokens.getString();
	  Expression * cond = parseExpression();
      typeStack.push(WHILE_LOOP); // change mode
	  s = condWhile = new Conditional(cond,NULL,NULL,str); // create empty...
      RSMallocAssert((void*)condWhile);
	  statVector->push_back(condWhile);
	  whileStack.push(condWhile); // push so will be caugh by "endwhile"
	  tokens++;
	  whileStatement = parseStatement(); // read next statements
    s = (Statement*)postStack.top(); // the statement after "endwhile"
	postStack.pop(); // change to "if  <exp> then <whileStatement> else <s>"
	((Conditional*)condWhile)->setWhile(whileStatement,s); 
	return condWhile;
}

/* parseWhileEnd - parse statement starting with "endwhile.."                *
 * return : the statement read                                               */
Statement * Parser::parseWhileEnd()
{ 
	typeStack.pop(); // change mode - while is over !
	if (!tokens.eoln())	throw parseError(ERR_SYNT);
	tokens++;
	Statement * loop =  whileStack.top();
	whileStack.pop();
  	postStack.push(parseStatement()); // get next&push so caugh by "while"
	return loop; // return the "while" statement ! creates a loop !
}

/* parseStatement - read statement  from tokens                              *
 * return : the statements read (stops reading according to type)            */
Statement * Parser::parseStatement()
{
	int type = typeStack.top();
    Statement * s=NULL;
	if (tokens.eof()) //unexpected end of file
		throw parseError(ERR_SYNT);
	switch (diagnoseLine(tokens.next())) {
    	case ASSIGN_LOCAL_VAR:
			s = parseAssignment(true);	break;
		case ASSIGN_GLOBAL_VAR:
			s = parseAssignment(false);	break;
		case ROUTINE_START:
  		    throw parseError(ERR_CUR_BRACK);	break;
		case ROUTINE_END:
			if (type!=ROUTINE_START) 
			   throw parseError(ERR_ROUTINEEND);
			return NULL; // complete routine ! close link !
		case USER_ROUTINE_CALL:
			s=parseFunctionCall();   break;
		case CONDITIONAL:
			return parseIf();
		case CONDITIONAL_ELSEIF:
			if ((type==CONDITIONAL)||(type==CONDITIONAL_ELSEIF))
				return parseIfElif();
			else throw parseError(ERR_ELSIF);
		case CONDITIONAL_ELSE: 
			if ((type==CONDITIONAL)||(type==CONDITIONAL_ELSEIF)) 
				return parseIfElse();
			else throw parseError(ERR_ELIF);
		case CONDITIONAL_END:
			if ((type==CONDITIONAL)||(type==CONDITIONAL_ELSEIF)
				||(type==CONDITIONAL_ELSE)) 
				return parseIfEnd();
			else throw parseError(ERR_ENDIF);
		case WHILE_LOOP:
			  return parseWhileStart();
		case WHILE_LOOP_END:
			if (type==WHILE_LOOP) 
				return parseWhileEnd();
			else throw parseError(ERR_ENDWHILE);
		case 0:
			throw parseError(ERR_STAT);
	}
	tokens++; // advance line
	s->setNext(parseStatement()); // recursive read !
	return s;
}

/* parseRoutine - read a hold routine from tokens                            *
 * arguments:code - map code for this routine                                *
 *           powerUp - routine index to be set if powerUp routine            *
 * return : void                                                             */
void Parser::parseRoutine(int &code,int&powerUp)
{
	string resultStr("result");
	lVars.put(resultStr,0); // add this local variable always,map to 0
	localsCount=1;
	string routineName = tokens.next();
	if (routines.containsKey(routineName)) // read routing
	   throw parseError(ERR_FUNCDEF);
	if (isLegalName(routineName) &&	tokens.eoln()) {
		tokens++;
		if (tokens.next()=="{" &&	tokens.eoln() ) 
		{
		  tokens++;
		  routines.put(routineName,code);
		  if (routineName=="powerup") // found PowerUp !
		 	    powerUp = code;
		  Statement * rStatements = parseStatement(); // get statements 
		  Routine * routine = new Routine(localsCount,rStatements);          
          RSMallocAssert((void*)routine);
		  routinesMap.put(code++,routine);
		  lVars.clear();
		}
	    else throw parseError(ERR_STRTFUNC);
	}
    else throw parseError(ERR_STRTFUNC);
	tokens++;
}
/************************** PUBLIC *******************************************/

/* parse - transform a robot file into routines                              *
 * arguments: fileName - input file name                                     *
 * return : the compiled  robot program                                      *
 * throws exception if error                                                 */
RobotProgram * Parser::parse(char * fileName)
{
  statVector = new StatementVector();
  RSMallocAssert((void*)statVector);
  int routinesCount=0,powerUp=ILLEGAL_POSITIVE;
  this->fileName = fileName;
  try {
    tokens.makeStream(fileName); // build stream
	addRobotInternalVars(); // add local variables
	typeStack.push(ROUTINE_START); // set parser mode
    while (!tokens.eof())  // read until end of stream
		parseRoutine(routinesCount,powerUp); // read another routine
    
	if (powerUp==ILLEGAL_POSITIVE) 
   	  throw parseError(ERR_NOPU);
  } catch (RSException * error) {
	  // delete routines
	  for (int j=0;j<routinesCount;j++)
		  delete routinesMap.get(j);
	  for (unsigned i=0;i<statVector->size();i++)
			delete (*statVector)[i];
	  delete statVector;
	  throw (error);
  }
  // create program struct
  RobotProgram * program = new RobotProgram(routinesMap,statVector,
	                                        ++globalsCount,powerUp);
  RSMallocAssert((void*)program);
  return program;
}