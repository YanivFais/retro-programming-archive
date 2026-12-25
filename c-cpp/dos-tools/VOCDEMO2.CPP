#include "SBVoice.h"

void test;
int main(void)
{
    if (setup_sb()!=0)
       {
	  return 1;
       }

    sb_setstatusword(FP_SEG(statusword),FP_OFF(statusword));
    sb_output(FP_SEG(test),FP_OFF(test)+26);
    while (statusword!=0) ;
    sb_uninstall();
}
