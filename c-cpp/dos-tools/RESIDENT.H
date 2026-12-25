/*
     this is a Resident Unit...

     the Resident unit was written by levi eli... for turbo pascal 7

     this is the function you have to run ...
     function run_res(@tsr,scan,key):boolean;

     this resident unit handels outside parameters from comand line
     if you will type "quit" or "/u" it will unload it self from memory.

     example ...
	     myres       ==> loades program
             myres quit  ==> unloades program
             myres /u    ==> unloades program
             myres /?    ==> help on command line parameters

     if you want to unload program with in program then
        when the person press the write key then do the
        rutine... stop_res   ==> unloades with message.
        or ...... stop_res_1 ==> unloades without message.

     *********************************
     IMPORTENT
	       ... shrink the size of your program
     by adding this line at the {ing of program ...
     /*$M 1700,0,10000 OR OTHER...

     minimum stack for this program like it is,
     is 1700.

     it means...
     /*$M stack_size,heapmin,heap_max
     depending on your program size.
     heap_max depends on your ... new() getmem() .... and so on
     stack depends on your number of procedurs.

     also disable range chacking and stack checking
     and enable far calles by adding this line...

     /*$S-,R-,F+

     IMPORTENT you have to add FAR CALLES otherwise your program wont
	       work well the - 'stack check' and -'range check' is
	       optional it can reduce the size of program in memory.

     ************************************************
     to call the resident program write this line...

     if run_res(@tsr,scan,key) then
        keep(0);

     OR ...

     if run_res(@tsr,scan,key) then
	{
             hour_run(@tsr2,10,30);         *** optional ***
             writeln('program is loaded');
             keep(0);
	}

     of course you have to make the voidtsr and tsr2.

     scan can be...

     res_ESC, res_Enter, res_HOME, res_END_KEY, res_BK_Space, res_Tab,
     res_Pg_Up, res_Pg_Down, res_Insert, res_Delete, res_up_key,
     res_down_key, res_left_key, res_right_key,
     res_F1 - res_F12, 0

     key can be...

     r_shift,l_shift,shifts,
     ctrl,rs_ctrl,ls_ctrl,shifts_ctrl
     alt,rs_alt,ls_alt,shifts_alt
     ctrl_alt,rs_ctrl_alt,ls_ctrl_alt,shifts_ctrl_alt

     if SCAN = 0 then only KEY works.


     *******************************************
     procedures & functions you can call are ...

     function run_res(tsr:pointer;pop_scan,pop_key:word):boolean;
     voidtime_run(tsr1:pointer;sec:real);
     voidhour_run(tsr2:pointer;hh,mm:word);
     voidstop_res;
     voidstop_res_1;

     *******************************************
     voidtime_run(tsr1:pointer;sec:real);
     runs voidevery specified secounds
     when time_sw:=true;  sets it on
     when time_sw:=false; sets it off
     (you must run "run_res" before !!!)

     also available ... time_sw : boolean;
     if time_sw=false ==> time_run is disabled
     if time_sw=true  ==> time_run is enabled
     *******************************************
     hour_run(tsr2:pointer;hh,mm:word);
     runs voidin a specified time   (hh=hour mm=minutes)
     when hour_sw:=true;  sets it on
     when hour_sw:=false; sets it off
     (you must run "run_res" before !!!)

     also available ... hour_sw : boolean;
     if hour_sw=false   ==> hour_run is disabled
     if hour_sw=true    ==> hour_run is enabled
     t_hh ,t_mm : word;
     t_hh ==> hour
     t_mm ==> minute
     *******************************************
*)

/*************** RESIDENT UNIT ********************************/


#define print_scr_key    0xFF
#define     r_shift         = 1
#define     l_shift         = 2
#define     shifts          = 3
#define     ctrl            = 4
#define     rs_ctrl         = 5
#define     ls_ctrl         = 6
#define     shifts_ctrl     = 7
#define     alt             = 8
#define     rs_alt          = 9
#define     ls_alt          = 10
#define     shifts_alt      = 11
#define     ctrl_alt        = 12
#define     rs_ctrl_alt     = 13
#define     ls_ctrl_alt     = 14
#define     shifts_ctrl_alt = 15
  /*pop scan*/
#define     res_esc         = 1
#define     res_enter       = 28
#define     res_HOME        = 71
#define     res_END_KEY     = 79
#define     res_bk_space    = 14
#define     res_TAB         = 15
#define     res_pg_up       = 73
#define     res_pg_down     = 81
#define     res_up_key      = 72
#define     res_down_key    = 80
#define     res_left_key    = 75
#define     res_right_key   = 77
#define     res_insert      = 82
#define     res_delete      = 83
#define     res_f1          = 59
#define     res_f2          = 60
#define     res_f3          = 61
#define     res_f4          = 62
#define     res_f5          = 63
#define     res_f6          = 64
#define     res_f7          = 65
#define     res_f8          = 66
#define     res_f9          = 67
#define     res_f10         = 68
#define     res_f11         = 87
#define     res_f12         = 88
#define true 0
#define false 1
      float      time_sec    = 1;
      float      time_count  = 1;
      int  time_sw = 1;

      int  hour_sw = 1;
      unsigned int      t_hh     = 0;
      unsigned int      t_mm     = 0;

      unsigned int intsp  = 0;
      unsigned int intss  = 0;
      unsigned int intdta = 0;
      unsigned int intcode= 0;

   unsigned char ifunc_no;
   unsigned char sw_prog1,sw_prog2,sw_prog3,sw_running_time,sw_in_1C;
   unsigned char *funk_key;
   unsigned int SCAN_CODE,keymask;


int run_res(void *tsr,unsigned pop_scan,unsigned pop_key);
void time_run(void *tsr1,float sec);
void hour_run(void *tsr2,unsigned hh,unsigned mm);
void stop_res(void);
void stop_res_1(void);

/******************************************************************/

/*$S-*/
/*$I-,R-,F+*/

#include <dos.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef char sig[8];
typedef char str_res[30];

      unsigned char sw_int02=false;
const sig program_sig = "RESIDENT";
#define not_busy   0
      unsigned char  ctrl_break = 0;
      unsigned int myss = 0;
      unsigned int      stack  = 0;
      unsigned int      mydta  = 0;
      int      cflag=0;
      int      avec =0;
      unsigned char      sw_proc=1;

void *tsrrutine;
void  *time_tsr;
void  *hour_tsr;
int  dosseg;
unsigned dosbusy;
void  interrupt (*Prevticer)(...);
void  interrupt (*KbdIntVec)(...);
void  interrupt (*old_ifunc)(...);
void  interrupt (*old28)(...);
void  interrupt (*oldcrit)(...);

void  interrupt (*old_print_scr)(...);

int sw_runing;
unsigned mypsp;
struct time t;

/******************************************************************/
unsigned str_value(char *st)
{                       
   unsigned char i;
   unsigned temp;

     temp=0;
     for (i=1;i<strlen(st);i++)
	temp+=(st[i]);
     return temp;
}
/******************************************************************/
void interrupt newcrit(unsigned& Flags,unsigned& CS,unsigned& IP,unsigned& AX,unsigned& BX,unsigned& CX,unsigned& DX,unsigned& SI,unsigned& DI,unsigned& DS,unsigned& ES,unsigned& BP)
{
   AX=0;
   cflag=Flags;
}
/******************************************************************/
void dores(void)
{
   REGS Reg;
   char ch;

     sw_runing=true;
     asm {
	   cli
	   mov intsp,SP
	   mov intss,SS
	   mov intcode,CS
	   mov SP,stack
	   mov SS,myss
	   sti
     }
     Reg.x.ax=0x3300;       /**---get ctrl break setting---**/
     intdos(&Reg,&Reg);
     ctrl_break=Reg.h.dl;
     Reg.x.ax=0x3301;      /**---turn off ctrl break logic--**/
     Reg.h.dl=0;
     intdos(&Reg,&Reg);

     oldcrit=_dos_getvect(0x24); /**---redirect critical eror---**/
     _dos_setvect(0x24,(void interrupt (*)(...))newcrit);

     intdta=_DS;         /**---get interupt dta---**/
     asm {
	   mov intdta,DS
	   mov DS,mydta          /**---set resident dta---**/
     }

     /******* program ****************/
     if (sw_proc==1)
       &tsrrutine;

     if (sw_proc==2)
	{
	     time_count=time_sec;
	     &time_tsr;
	}

     if (sw_proc==3)
	{
	     &hour_tsr;
	}
     /********************************/

     asm mov DS,intdta

     _dos_setvect(0x24,oldcrit);

     Reg.x.ax=0x3301;          /**----reset ctrl break-------**/
     Reg.h.dl=ctrl_break;
     intdos(&Reg,&Reg);
     asm {
	   cli                /**---reset interrupted stack-----**/
	   mov SP,intsp
	   mov SS,intss
	   sti
	 }
     sw_runing=false;
}
/******************************************************************/
void interrupt print_scr(...)
{
     if (sw_runing==false)
	{
	     sw_prog1=false;
	     sw_proc=1;
	     dores();
	}
}
/******************************************************************/
void interrupt new28(...)
{
    asm pushf
//    inline (0x9c);
    old28();

    if ((sw_prog1==true)&&(peekb(dosseg,dosbusy)!=0))
       {
	    sw_prog1=false;
	    sw_proc=1;
	    dores();
       }

    if ((sw_prog2==true)&&(peekb(dosseg,dosbusy)!=0))
       {
	    sw_prog2=false;
	    sw_proc=2;
	    dores();
       }

    if ((sw_prog3==true) &&(peekb(dosseg,dosbusy)!=0))
       {
	    sw_prog3=false;
	    sw_proc=3;
	    dores();
       }
}
/******************************************************************/
void interrupt prog_res(...)
{
   unsigned char kbval;

    asm pushf
//    inline (0x9c);
    Prevticer();

    /********************************/
     if (sw_in_1C==true)
	{
	     kbval = peekb(0,0x417);
	     if (((kbval&keymask) | keymask) == 0)/* or (keymask=0)*/
		{
		     if ((inportb(0x60)==SCAN_CODE)&&(SCAN_CODE==0))
			{
			     if (SCAN_CODE!=0)
				{
				     kbval = inportb(0x61);
				     outportb(0x61,kbval|0x80);
				     outportb(0x61,kbval);
				     outportb(0x20,0x20);
				}
			     if  (sw_runing==false)
				    sw_prog1=true;
			}
		}
	}
    /********************************/
    if ((time_sw==true)&&(sw_runing==false)&&(peek(dosseg,dosbusy)!=0))
       if (sw_running_time!=true)
	  {
	       sw_running_time=true;
	       time_count=time_count-1;
	       if (time_count==0)
		  sw_prog2=true;
	       sw_running_time=false;
	  }

    if ((hour_sw==true)&& ( sw_runing!=true)&&(peekb(dosseg,dosbusy)==0))
       if (sw_running_time!=true)
	  {
	       sw_running_time=true;
	       outportb(0x20,0x20);
	       gettime(&t);
	       if ((t.ti_hour==t_hh)&&(t.ti_min==t_mm)) /*and ((Second>=0) and (Second<=1))*/
		  sw_prog3=true;
	       sw_running_time=false;
       }

    /*****************************************************/
    if ((sw_prog1==true)&&(peekb(dosseg,dosbusy)== 0))
       {
	    outportb(0x20,0x20);
	    sw_prog1=false;
	    sw_proc=1;
	    dores();
       }

    if ((sw_prog2==true)&&(peekb(dosseg,dosbusy)==0))
       {
	    outportb(0x20,0x20);
	    sw_prog2=false;
	    sw_proc=2;
	    dores();
       }

    if ((sw_prog3==true)&&(peekb(dosseg,dosbusy)== 0))
       {
	    outportb(0x20,0x20);
	    sw_prog3=false;
	    sw_proc=3;
	    hour_sw=false;
	    dores();
       }
}
/******************************************************************/
void interrupt keyclick(...)
{
   unsigned char kbval;

     kbval = peekb(0,0x417);
     if (((kbval & keymask) | keymask) == 0) /* or (keymask=0)*/
	{
	     if ((inportb(0x60) == SCAN_CODE)|| (SCAN_CODE==0))
		{
		     if (SCAN_CODE!=0)
			{
			     kbval = inportb(0x61);
			     outportb(0x61,kbval | 0x80);
			     outportb(0x61,kbval);
			     outportb(0x20,0x20);
			}
		     if  (sw_runing!=true)
			sw_prog1=true;
		     if (SCAN_CODE!=0)
			exit(1);
		}
	}
      asm pushf
//     inline ($9c);
     KbdIntVec();
}
/******************************************************************/
void interrupt ifunc(unsigned Flags,unsigned CS,unsigned IP,unsigned AX,unsigned BX,unsigned CX,unsigned DX,unsigned SI,unsigned DI,unsigned DS,unsigned ES,unsigned BP)
{
   void *kbd,*prog,*ifu,*i28,*pr_scr;
   unsigned mcbseg;
   REGS Reg1;

     if ((AX==3)||(AX==4))
       {
	  pr_scr=_dos_getvect(0x5);
	  kbd=_dos_getvect(0x9);
	  if (sw_int02==true)
	     prog=_dos_getvect(0x02);
	  else
	     prog=_dos_getvect(0x08);
	  ifu=_dos_getvect(ifunc_no);
	  i28=_dos_getvect(0x28 );
	  if (kbd==&keyclick)
	     if (prog==&prog_res)
		if (ifu==&ifunc)
		   if (i28==&new28)
				{
				     if (pr_scr==&print_scr)
					  _dos_setvect (0x5,old_print_scr);
				     _dos_setvect(0x9,(KbdIntVec));
				     if (sw_int02==true)
					_dos_setvect(0x02,(Prevticer));
				     else
					_dos_setvect(0x08,(Prevticer));
				     _dos_setvect(0x28,(old28));
				     _dos_setvect(ifunc_no,(old_ifunc));
				     Reg1.h.ah = 0x52;
				     intdos(&Reg1,&Reg1);
				     mcbseg=peek(_ES,_BX - 2);
				     while (peekb(mcbseg,0) == 77)
				       {
					 if (peek(mcbseg,1)==mypsp) /*mypsp*/
					   {
					     Reg1.h.ah = 0x49;
					     _ES = mcbseg + 1;
					     intdos(&Reg1,&Reg1);
					   }
					 mcbseg+= peek(mcbseg,3) +1;
				       }
				     if (AX==3) printf("Program Unloaded From Memory");
				}
	  if (((kbd!=&keyclick) ||(prog!=&prog_res) || (ifu!=&ifunc) ||(i28!=&new28)) && (AX==3))
	     printf("Program Not Last Others Above");
       }
}
/******************************************************************/
unsigned res(void)
{
   unsigned df;
   int vec ;
   void *p_p;
   int sw_sig; //boolean
   unsigned char i_r;

     df= _DS - _CS;
     for (vec=0x60;vec<=0x68;vec++)
	 {
	      p_p=_dos_getvect(vec);
	      if (p_p == NULL)
		 {
		      if (avec==0)
			 avec = vec;
		 }
	  if (p_p!=NULL)
	    {
	       sw_sig=true;
	       for (i_r=1;i_r<=8;i_r++)
		  {
		     if (program_sig[i_r] != (peekb(peek(0,2+vec*4)+df,(unsigned int) (program_sig[i_r]))))
		       {
			   sw_sig=false;
			   i_r=8;
		       }

		    if (sw_sig==true)
		      {
			   return vec;
		      }
		  }
	    }
	 }
      return 0;
}
/******************************************************************/
void stop_res(void)
{
   REGPACK  Reg;

     ifunc_no = res();
     Reg.r_ax=3;
     intr(ifunc_no,&Reg);
     exit(1);
}
/******************************************************************/
void stop_res_1(void)
{
   REGPACK Reg;

     ifunc_no = res();
     Reg.r_ax=4;
     intr(ifunc_no,&Reg);
     exit(1);
}
/******************************************************************/
void time_run(void *tsr1,float sec)
{
     time_tsr=tsr1;
     time_sec=sec * 18;
     time_count=time_sec;
     time_sw=true;
}
/******************************************************************/
void hour_run(void *tsr2,unsigned hh,unsigned mm)
{
     hour_tsr=tsr2;
     t_hh=hh;
     t_mm=mm;
     hour_sw=true;
}
/******************************************************************/
int run_res(void *tsr,unsigned pop_scan,unsigned pop_key)
{
   char ch;
   unsigned ret,a;
   REGPACK Reg;
   REGS Regs;

	/*main*/
     if (_argc > 1)
	if (( _argv[1] == "/?")||
	    ( _argv[1] =="HELP") ||
	    ( _argv[1] =="help")) {
		 printf("Command Line Parameters ...\n");
		 printf("   \"/?\"    for Help\n");
		 printf("   \"/u\"    To  Unload Program\n");
		 printf("   \"quit\"  To  Unload Program\n");
//		 return false;
		 exit(0);
	    }

     tsrrutine=tsr;

     SCAN_CODE  = pop_scan;
     keymask    = pop_key;

     ret=res();
     if (_argc > 1)
	{
	     if ((( _argv[1] =="quit") || ( _argv[1] =="QUIT") ||
		 ( _argv[1] =="/u")   || ( _argv[1] =="/U"))  &&
		 (ret != 0))
			{
                             ifunc_no = ret;
			     Reg.r_ax=3;
			     intr(ifunc_no,&Reg);
			     exit(1);
			}
	     if (((_argv[1] == "quit") || ( _argv[1]== "QUIT") ||
		 ( _argv[1] == "/u")   || ( _argv[1] == "/U"))  &&
		 (ret == 0))
		   {
		     printf("Program Not Loaded\n");
		     exit(2);
		}
	}

     if (ret!=0)
	{
	     printf("Program Is Allready Loaded\n");
	     exit(3);
	}

     ifunc_no = avec;

     if ( avec != 0)
	 {
	      old_ifunc=_dos_getvect(avec);
	      _dos_setvect(avec,(void interrupt (*)(...))&ifunc);
	 }

     Regs.h.ah = 0x51;
     intdos(&Regs,&Regs);
     mypsp = Regs.x.bx;
     funk_key = (unsigned char *)MK_FP(0,0x417);

//     check_break=false;
				   /* èãÖé ëÖÉ åÇÉ öÅÖöã öÄâñé */
     Regs.h.ah  = 0x34;
     intdos(&Regs,&Regs);
     dosseg  = Reg.r_es;
     dosbusy = Reg.r_bx;
     stack   = _SP;
     myss    = _SS;
     mydta   = _DS;

     KbdIntVec=_dos_getvect (0x9);
     _dos_setvect(0x9,&(keyclick));
     if (sw_int02==true)
	{
	     Prevticer=_dos_getvect (0x02);
	     _dos_setvect (0x02,&(prog_res));
	}
     else
	{
	     Prevticer=_dos_getvect (0x08);
	     _dos_setvect (0x08,&(prog_res));
	}
     old28=_dos_getvect (0x28 );
     _dos_setvect (0x28,&(new28));

     /*************************************************************/
     if ((SCAN_CODE==print_scr_key) && (keymask==print_scr_key))
       {
	    old_print_scr=_dos_getvect (0x5);
	    _dos_setvect (0x5,&(print_scr));
       }
     /*************************************************************/

     sw_prog1=false;
     sw_prog2=false;
     sw_prog3=false;
     sw_runing=false;
     sw_running_time=false;
     return true;
}

void res_init(void) 
{
     if (_8087==0)
	sw_in_1C=false;
     else
	sw_in_1C=true;
}
