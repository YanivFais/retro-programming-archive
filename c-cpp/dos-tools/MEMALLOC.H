#if !defined(__MEMALLOC_H)
#define __MEMALLOC_H

#include <dos.h>
#include <_null.h>
/* Purpose is to provide the ability to create (destroy) dynamic variables  */
/* without needing to reserve heap space at compile time.                   */


unsigned Malloc(unsigned int Size);
// yaniv's style...
/* Allocate free memory and return a pointer to it.  The amount of memory      */
/* requested from DOS is calculated as (Size/4)+1 paragraphs.  If the          */
/* allocation is successful,the function returns the segmant else 0,*/

  unsigned Dalloc(void *Ptr);
/* Deallocate the memory pointed to by the untyped VAR parameter Ptr           */

  long DosMemAvail(void);
/* Return the size of the largest contiguous chuck of memory available for use */

/* --------------------------------------------------------------------------- */

/* --------------------------------------------------------------------------- */
#pragma warn -rvl
unsigned Malloc(unsigned Size)
{
 asm {
	    mov         ax,[Size]
	    mov         cx,4
	    shr         ax,cl
	    inc         ax
	    mov         bx,ax
	    mov         ah,0x48
	    int         0x21
      }
} /*Malloc*/

/* --------------------------------------------------------------------------- */

unsigned Dalloc(void * P)
{
   if ((P)!= NULL) {
	asm {
	    mov         ah,0x49
	    les         di,[P]
	es: les         di,[di]
	    int         0x21
	    jc          Exit
	    }
     NoError:asm    xor         ax,ax
     Exit:   asm    mov         [bp-2],ax
      (P)= NULL;
   } /*if*/
     else
      return  0;
} /*Dealloc*/

/* --------------------------------------------------------------------------- */

long DosMemAvail(void)
{
 asm	 mov         bx,0xFFFF
 asm	 mov         ah,0x48
 asm	 int         0x21
 asm	 mov         ax,bx
 asm	 mov         cx,16
 asm   	 mul         cx
 asm	 mov         [bp-4],ax
 asm	 mov         [bp-2],dx
} /*DosMemAvail*/

#endif  /* __MEMALLOC_H */
