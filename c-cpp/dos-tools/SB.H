#include <sbvoice.h>

class SB {
	 short int status;
       public:
	SB(void) { (initsb()==0) ? (setup_sb()==0) ? status=0 : status=-1 : status=-1; };
	~SB() { closedriver(); status=-1; };
	int get(void) { return status; };
};

