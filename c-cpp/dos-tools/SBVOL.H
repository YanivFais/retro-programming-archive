#if !defined(__SBVOL_H)
#define __SBVOL_H
#include <dos.h>

/*
Sound Blaster Unit For Controling Volume ,
AutoDetect SB (returns the port address),
device ....  0,1=reset 6,7=fm 2,3=master 4,5=voc 8,9=cd 10,11=mic
*/

/*****************************************************************************/
unsigned int sb_port(void);
unsigned char sb_volume(unsigned char device,unsigned char volume);
unsigned char sb_get_volume(unsigned char device);
unsigned char sb_reset(void);
void sb_ful_vol(void);
/*****************************************************************************/
unsigned int sb_port(void)
{
   unsigned char device      ;
   unsigned int  p_control   ;
   unsigned int  p_volume    ;
   char          ch          ;
   unsigned char temp        ;
   unsigned char temp1       ;
   unsigned int  sw          ;
   unsigned char old_vol     ;

     old_vol=0;
     p_control=0x224; /*device port*/
     p_volume =0x225; /*volume port*/
     device= 2; /*0,1=reset 6,7=fm 2,3=master 4,5=voc 8,9=cd 10,11=mic*/
     sw=1;
     do {
	   outportb(p_control,device);
	   old_vol=inportb(p_volume);
	   outportb(p_control,device);
	   outportb(p_volume,17);
	   outportb(p_control,device);
	   temp=inportb(p_volume);

	   outportb(p_control,device);
	   outportb(p_volume,255);
	   outportb(p_control,device);
	   temp1=inportb(p_volume);

	   if ((temp1==255)&&(temp==17))
	      {
		   sw=0;
		   return p_control-4;
	      }
	   else
	      {
		   p_control+=10;
		   p_volume+=10;
		   if (p_control>254)
		      sw=0;
	      }
     } while (sw!=0);
     outportb(p_control,device);
     outportb(p_volume,old_vol);
     return 0;
}
/*****************************************************************************/
unsigned char sb_volume(unsigned char device,unsigned char volume)
{
   unsigned int p_control,p_volume;
     p_control=sb_port()+4; /*device port*/
     if (p_control==4)
	return 1;
     p_volume =p_control+1; /*volume port*/

     outportb(p_control,device);
     outportb(p_volume,volume);

     outportb(p_control,device);
     return inportb(p_volume);
}
/*****************************************************************************/
unsigned char sb_reset(void)
{
   unsigned int p_control,p_volume;
     p_control=sb_port()+4; /*device port*/
     if (p_control==4) return 1;
     p_volume =p_control+1; /*volume port*/

     outportb(p_control,0);
     outportb(p_volume,255);
     outportb(p_control,1);
     outportb(p_volume,255);

     outportb(p_control,0);
     return inportb(p_volume);
}
/*****************************************************************************/
void sb_ful_vol(void)
{
   unsigned int  p_control,p_volume;
   unsigned char i;

     p_control=sb_port()+4; /*device port*/
     if (p_control==4) return;
     p_volume =p_control+1; /*volume port*/

     for (i=2;i<=7;i++)
	 {
	      outportb(p_control,i);
	      outportb(p_volume,255);
	 }
}
/*****************************************************************************/
unsigned char sb_get_volume(unsigned char device)
{
   unsigned int p_control,p_volume;

     p_control=sb_port()+4; /*device port*/
     if (p_control==4) return 1;
     p_volume =p_control+1; /*volume port*/

     outportb(p_control,device);
     return inportb(p_volume);
}
/*****************************************************************************/

#endif  /* __SBVOL_H */
