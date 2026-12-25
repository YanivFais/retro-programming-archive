#include <stdio.h>

#include "calcFormula.h"

void main() {
  calcFormula c("1+2=");
  printf("%d\n",c.calculate());
}