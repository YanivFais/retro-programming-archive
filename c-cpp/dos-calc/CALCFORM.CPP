#include <CType.h>
#include <string.h>
#include <stdlib.h>

#include "number.h"
#include "operator.h"
#include "linkedLi.h"


class calcFormula {
    char * data;
    Operator top;
    linkedList list;
    void addNewNumber(char * );
    void addNewOperator(char * );
    int isoperator(char  );
  public :
    calcFormula(char * input) {
      data = input;
    }
    double calculate();
};

double calcFormula :: calculate() {
  int i = 0,n=0,oi=0;
  char * num,*o;
  while (i<strlen(data)) {
    if (isdigit(data[i])) {
      if (oi>0) {
	addNewOperator(o);
	oi=0;
      }
      num[n++]=data[i];
    }
    if (isoperator(data[i])) {
      if (n>0) {
	addNewNumber(num);
	n=0;
      }
      o[oi++]=data[i];
    }
    i++;
  }
  return 1.5;
}
void calcFormula :: addNewNumber(char * N) {
  char * endptr;
  Number newNumber(strtod(N,&endptr));
  list.add(&newNumber);
}
void calcFormula :: addNewOperator(char * O) {
  Operator newOperator(O);
  list.add(&newOperator);
}

int calcFormula :: isoperator(char c) {
  switch (c) {
    case (PLUS_SIGN) : return PLUS_SIGN;
    case (MINOS_SIGN) : return PLUS_SIGN;
    case (MULTIPLY_SIGN) : return PLUS_SIGN;
    case (DIVIDE_SIGN) : return PLUS_SIGN;
    default: return 0;
  }
}
