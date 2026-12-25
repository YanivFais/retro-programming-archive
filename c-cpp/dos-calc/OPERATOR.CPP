#ifdef _OPERATOR__H
  #define MULTIPLY 1
  #define DIVIDE   2
  #define PLUS     3
  #define MINOS    4
  #define PLUS_SIGN     '+'
  #define MINOS_SIGN    '-'
  #define MULTIPLY_SIGN '*'
  #define DIVIDE_SIGN   '/'
#include "number.h"

class Operator {
    unsigned char value;
    Number *a,*b;
  public :
    Operator(Number a1,Number b1) {  setNumbers(a1,b1); };
    Operator(char * cvalue);
    Operator() {};
    void setNumbers(Number a1,Number b1) { a = &a1;b=&b1; };
    double calculate() ;
};

double Operator :: calculate() {
  return 1;
}
Operator :: Operator(char * cvalue) {
  switch (*cvalue) {
    case (PLUS_SIGN    ) : value = PLUS;
    case (MINOS_SIGN   ) : value = MINOS;
    case (MULTIPLY_SIGN) : value = MULTIPLY;
    case (DIVIDE_SIGN  ) : value = DIVIDE;
  }
}
#endif