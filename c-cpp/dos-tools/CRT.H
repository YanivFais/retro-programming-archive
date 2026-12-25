  /*  THIS FILE IS A HEADER FILE FOR CRT USES*/
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <io    .h>
#include <time    .h>
#include <string  .h>
#include <alloc   .h>
#include <ctype   .h>
#include <math    .h>
#include <errno   .h>
#include <dir     .h>
#include <limits  .h>
#include <mem  .h>
#include "c:\apps\compile\borlandc\bin\tools\keys.h"
#define TAB    3
#define BELL   7
#define up 0x06
#define down 0x07
#define MAXPAGE   8
#define MAXSTR 256
#ifdef __cplusplus
extern "C" {
#endif
int getvdev(void);
void write_screen(int row, int col, int wide, int deep, char *s);
int valid_date(int day, int month, int year);
void unpacktime(int *sec, int *min, int *hour, int num);
void unpackdate(int *day, int *month, int *year, unsigned int num);
void tone(int freq, int time);
int timeset(int hour, int min);
char *strsub(char *s, char *pat, char *rep);
void strreplace(char *s, char new, char old);
int strndel(char *s, int n);
char *strinsert(char *s, char insert);
char *strentab(char *s, int num);
void strdollar(double x, char *s);
void strdigit(char *s, int val, int flag);
int strndelend(char *s, int n);
void strdelcn(char *s, int n, char c);
void strdelc(char *s, char c);
int strcw(char *s);
void strbobb(char *s);
int startega43(void);
void sfiledate(FILE *fp, unsigned d);
void setvpage(int page);
void setvmode(int mode);
void setvflag(int flag);
void sfiletime(FILE *fp, unsigned d);
int set_cntrlbrk(int flag);
void saydollar(double x, char *s);
void save_screen(int row, int col, int wide, int deep, char *s);
char *rightstr(char *d, char *s, int num);
void read_scr(int row, int col, char *buff);
void read_mouse(int *row, int *col, int *button);
void putchars(char *s, int fcolor, int bcolor);
unsigned int packtime(int sec, int min, int hour);
unsigned int packstime(void);
unsigned int packsdate(void);
unsigned int packdate(int day, int month, int year);
void natldate(char *buff, int day, int month, int year, int sep, int where);
void mouse_vrange(int min, int max);
int mouse_status(int *buttons);
int mouse_release(int *row, int *col, int button);
int mouse_press(int *row, int *col, int button);
void mouse_hrange(int min, int max);
void mouse_cursor_t(int type, int screen, int mask);
void mouse_cursor_on(void);
void mouse_cursor_off(void);
void mouse_cursor_g(void);
void mouse_counters(int *row, int *col);
char *midstr(char *d, char *s, int start, int num);
void maketime(char *buff, int sep, int mode);
void makedate(char *buff, int sep, int zpad);
char *leftstr(char *d, char *s, int num);
int leapyear(int year);
int kill_file(char *fname);
int kbstatus(void);
int julian(int day, int month, int year);
int getfdate_time(char *buff, char *out, int which);
int getfiletime(FILE *fp);
int getfiledate(FILE *fp);
int getfileattrib(char *fname);
int getvmode(void);
int getvflag(void);
void getstrleft(int row, int col, char buff[], int max, char plot);
char *getsm(char *buff, int max);
int getint(int *ptr);
int getfsize(char *buff, long *size);
int getfilename(char *s);
void getfld(int row, int col, int f[], char delims[], char *s);
int getch(void);
int geditstr(int row, int col, char *s);
void eral(int row);
void eraeos(int row, int col);
void eraeol(int row, int col);
void erabos(int row, int col);
void erabol(int row, int col);
void endega43(int mode);
int egatest(void);
void cls(void);
int clrgetch(void);
int brkchk(void);
int getvmode(void);
int getvcols(void);
void setvmode(int);
void cursor(int,int);
void find_cursor(int*, int *);
void get_cursor_sign(int*, int *);
void set_cursor_sign(int,int);
int getvpage(void);
void setvpage(int);
void scroll(int row, int col, int wide, int deep, int num, int function);
void c_scroll(int , int , int , int , int , int , int );
void cls_c(int) ;
void colorchr(int , int , int );
void colorstr(char *, int , int );
void border(int );
void scrmem(int , int , int , int , char *, ...);
#ifdef __cplusplus
}
#endif
/*****

			     scroll()

      This function scrolls the screen via a call to interrupt
   0x10. The value of the variable-named function may be either
   0x06 for an upward scroll or 0x07 for a downward scroll. The
   arguments determine how many columns currently are in use on
   the screen.

   Argument list:    int row        the row position for the window
                     int col        the column position for the window
                     int wide       the width of the window
		     int deep       the depth of the window
		     int num        the number of lines to scroll within
				    the window (all are scrolled if 0)
		     int function   0x07 for up scroll, 0x06 for down

   Return value:     void

*****/

#include <dos.h>
#define UP 0x06
#define DOWN 0x07

void scroll(int row, int col, int wide, int deep, int num, int function)
{
   union REGS ireg;

   ireg.h.ah = function;
   ireg.h.al = num;
   ireg.h.ch = row - 1;       /* Index from (0, 0) */
   ireg.h.cl = col - 1;
   ireg.h.dh = row + deep;
   ireg.h.dl = col + wide;
   ireg.h.bh = 0;             /* attribute byte */

   int86(0x10, &ireg, &ireg);
}
/*****
                             getvdev()

      This function determines whether the video supports color.
   Note that the return value is not affected by the MS-DOS
   "mode" command. Bits 4 and 5 determine video status. If 4 and
   5 are on, it is a monochrome card.

   Argument list:    void

   Return value:     int         1   =  monochrome
                                 2   =  color
*****/

#include <dos.h>

#define VMASK   0x30             /* Bit mask for testing       */
#define VPORT   0x410            /* Port for equipment status  */

int getvdev(void)
{
   int i;

   i = peek(VPORT, 0x00);        /* This assumes OFFSET, SEGMENT */
   i = i & VMASK;
   if (i > 32)
      return 1;                         /* Monochrome */
   else
      return 2;                         /* Color */
}
/*****
			   write_screen()

      This function is used to write the contents of s to a screen
   position, starting at row-col for deep rows. Each row has wide
   characters in it. The contents are copied from the buffer to the
   screen.

   Argument list:    int row      starting row position
                     int col      starting column position
                     int wide     the width of each row to write
                     int deep     the number of rows to write
                     char *s      the buffer that holds the data

   Return value:     void
*****/

extern char far *start=0xB8000000;
extern int maxwide=80;

void write_screen(int row, int col, int wide, int deep, char *s)
{
   char far *base;
   int col_offset, i, j, pass, row_offset;

   base = (char far *) start;

   row--;
   col--;
   row_offset = maxwide * sizeof(int);   /* For a row increment       */
   col_offset = col * sizeof(int);       /* A column offset           */
   pass = wide * sizeof(int);            /* One element width         */

   base += (row * row_offset + col_offset);
   for (i = 0; i < deep; i++) {
      for (j = 0; j < pass; j++, s++) {
         *(base + (i * row_offset) + j) = *s;
      }
   }
}
/*****
                            valid_date()

      This function determines whether a date is valid.

   Argument list:    int month      the month
                     int day        the day
                     int year       the year

   Return value:     int            1 if valid, 0 if not

*****/

int valid_date(int day, int month, int year)
{
   static int days[] = {0, 31, 28, 31, 30, 31, 30,
			   31, 31, 30, 31, 30, 31};

   if (month > 12 || month < 1 || day > 31 || day < 1)
      return 0;

   if (day > days[month]) {
      if (month == 2 && day == 29) {   /* Special check for leap year */
         if (leapyear(year)) {
            return 1;
         }
      }
      return 0;
   }
   return 1;
}
/*****
                            unpacktime()

      This function collapses the time into an unsigned integer using
   the DOS disk format with bits: 0x00 - 0x04 = sec, 0x05 - 0x0a =
   minutes, and 0x0b - 0x0f = hour. Seconds are in two-second
   increments (0 - 29).

   Argument list:    int *sec      the day
                     int *min      the month
                     int *hour     the hour
                     int num       the packed number

   Return value:     void

*****/

void unpacktime(int *sec, int *min, int *hour, int num)
{
   *sec = (num & 0x1f) * 2;
   *min = (num & 0x7e0) >> 0x05;
   *hour = (num & 0xf800) >> 0x0b;
}
/*****
                            unpackdate()

      This function unpacks the date from an unsigned integer, using
   the DOS disk format with bits: 0x00 - 0x04 = day, 0x05 - 0x08 =
   month, 0x09 - 0x0f = year. The year is formed relative to 1980.

   Argument list:    int *day        the day
                     int *month      the month
                     int *year       the year
                     int num         the packed number

   Return value:     void

*****/

void unpackdate(int *day, int *month, int *year, unsigned int num)
{
   *day = num & 0x1f;
   *month = (num & 0x1e0) >> 0x05;
   *year = (num & 0xfe00) >> 0x09;
   *year += 1980;                        /* Add offset back in        */
}
/*****
                               tone()

      This function is used to generate a tone on the speaker port. By
   calling _delayset(), the routine attempts to adjust for different
   processor speeds. This function sets an external static named
   "constant" that is used in a timing loop.

   Argument list:    int freq      the frequency of the tone
                     int time      the duration of the tone (see text)

   Return value:     void

*****/



#define BEEPPORT     97
#define ON           79
#define TIMERMODE    182
#define FREQPORT     66
#define FREQSCALE    1190000L
#define T_MODEPORT   67

static long constant = 0L;
void _delayset(void);

void tone(int freq, int time)
{
   int i, hibyt, lobyt, port;
   long divisor, delay;
   clock_t et;

   if (constant == 0L)
      _delayset();
   if (freq == 0)
      freq = 1;
   divisor = FREQSCALE / (long) freq;
   lobyt = (int) (divisor % 256L);
   hibyt = (int) (divisor / 256L);
   outportb(T_MODEPORT, TIMERMODE);      /* NOTE: might be outp()     */
   outportb(FREQPORT, lobyt);
   outportb(FREQPORT, hibyt);
   port = inportb(BEEPPORT);             /* NOTE: might be inp()      */
   outportb(BEEPPORT, ON);
   divisor = 1L;
   delay = constant * (long) time;
   while (divisor < delay)
      divisor++;
   outportb(BEEPPORT, port);

}


/*****
                             _delayset()

      This support function should be used with the tone() function
   to set the constant for use in the tone() delay loop.

   Argument list:    void

   Return value:     void

*****/

#define SCALE  20                        /* If super fast system...   */

void _delayset(void)
{
   long i, et, interval;
   clock_t clock();

   interval = 10000L;
   for (;;) {
      i = 0L;
      et = clock();
      while (i < interval)
         i++;
      et = clock() - et;
      if (et == 0L) {                    /* If fast system, try again */
         interval *= SCALE;
         continue;
      }                             /* If lousy resolution, try again */
      if (( ((double) et) / (double) CLK_TCK) < .5) {
         interval *= 2L;
         continue;
      }
      break;                             /* Everything is OK          */
   }
   constant = (long) (((double) interval / 1000.0) /
                      (((double) et) / (double) CLK_TCK));
}
/*****
                              timeset()

      This function sets the system time using interrupt 0x21. The
   time uses the 24-hour clock.

   Argument list:    int hour      the hour
                     int min       the minute

   Return value:     int           0 if successful, 0xff if not

*****/


int timeset(int hour, int min)
{
   union REGS ireg;

   ireg.h.ah = 0x2d;
   ireg.h.ch = hour;
   ireg.h.cl = min;
   ireg.h.dh = ireg.h.dl = 1;            /* Set seconds and 1/100th   */
   intdos(&ireg, &ireg);
   return (ireg.h.al);
}
/*****
                               strsub()

      This function searches a string for a specified pattern and
   replaces it with a new text string. Note that the pattern string
   is replaced with the replacement string, and that the two do not
   have to be the same length. It is assumed, however, that the
   original string is long enough to hold the result.

   Argument list:    char *s        the string to search
                     char *pat      the pattern to locate
                     char *rep      the replacement string

   Return value:     char *         pointer to the replaced string

*****/


char *strsub(char *s, char *pat, char *rep)
{
   char *ptr, *tptr;
   int plen, rlen;

   tptr = ptr = s;
   plen = strlen(pat);
   rlen = strlen(rep);

   if ( (ptr = strstr(s, pat)) == NULL) { /* Find a match?            */
      return NULL;
   }
                                          /* Buy some work space      */
   tptr = (char *) calloc(strlen(ptr)+1, sizeof(char));

   if (tptr == NULL)                      /* No memory left           */
      return NULL;

   strcpy(tptr, ptr + plen);              /* If space was left        */

   while (rlen--) {                       /* Copy replacement         */
      *ptr++ = *rep++;
   }

   strcpy(ptr, tptr);                     /* Add old stuff back       */
   free(tptr);

   return ptr - plen;                     /* Return pointer to change */
}
/*****
			      strrepl()

      This function scans the string passed to the function and
   replaces each occurrence of character "old" with character "new."

   Argument list:    char *s      the string to be searched
                     char new      the replacement character
                     char old      the character to be replaced

   Return value:     void

*****/


void strreplace(char *s, char new, char old)
{
   char *ptr;
   int len;

   len = strlen(s);
   while (len) {                           /* While some chars left   */
      ptr = memchr(s, old, len);
      if (ptr) {                           /* Pointer to "old"?       */
         *ptr = new;
         len -= (ptr - s);
         s = ptr + 1;
      } else {                             /* If null, no match       */
         break;
      }
   }
}
/*****
			      strndel()

      This function deletes a specified number of characters from a
   string.

   Argument list:    char *s      the string to be searched
                     int n        the number of characters to be
                                  deleted

   Return value:     int          0 if string unchanged, 1 otherwise

*****/


int strndel(char *s, int n)
{
   int len;

   len = strlen(s);
   if (len < n)
      return 0;

   strcpy(s, s + n);
   return 1;
}
/*****
                             strinsert()

      This function inserts a character into a string. The function
   is passed the address of the point in the string where the
   character is to be inserted.

   Argument list:    char *s        the point in the string where the
                                    character is to be inserted
                     char insert    the inserted character

   Return value:     char *         pointer to the inserted character

*****/


char *strinsert(char *s, char insert)
{
   char *sptr;

   sptr = (char*)calloc(strlen(s)+1, sizeof (char));

   if (sptr == NULL) {                     /* Was there room ?        */
      return NULL;
   }
   strcpy(sptr, s);                        /* Yep. Save old string    */
   *s = insert;                            /* Add new character       */
   strcpy(s + 1, sptr);                    /* Add the old string on   */
   free(sptr);                             /* Free the space up       */
   return s;
}
/*****
                              strentab()

      This function converts blank spaces into tabs. Variable num
   determines how many spaces are to be treated as a tab insert.

   Argument list:    char *s      pointer to the string to be
                                  detabbed
                     int num      the number of blanks to insert
                                  for a tab character

   Return value:     char *       pointer to new string

*****/

char *strentab(char *s, int num)
{
   char *sptr, *tptr;
   int flag, count;

   tptr = s;
   while (*s) {                              /* Walk through it       */
      if (*s == ' ') {                       /* Found one...          */
         sptr = s;
         count = num - 1;                    /* Enough others for tab */
         flag = 0;
	 s++;
         while (count--) {                   /* Count spaces for tab  */
            if (*s == ' ') {
               s++;
               flag = 1;
            } else {                         /* Not enough for tab    */
               flag = 0;
               break;
            }
         }
         if (flag) {                         /* There were enough     */
            *sptr = '\t';                    /* Insert the tab        */
            strcpy(sptr + 1, s);             /* Save old string       */
         }
      } else {
         s++;
      }
   }
   return tptr;
}
/*****
                             strdollar()

      This function builds a dollar amount from a double passed to the
   function and returns the result into the buffer passed to the
   function.

   NOTE: This function:

         1) rounds to the nearest penny
         2) assumes that doubles are capable of 17 significant digits
         3) returns an error message in the string space if the digits
            exceed the sprintf() format string (for example, "%17.2f"
	    below).

   These assumptions might require some modifications to the function
   if it does not meet your needs.

   Argument list:    double x      the double to be converted
		     char *s       pointer to a buffer where the
				   result is to be stored.

   Return value:     void

*****/



#define COMMA     1
#define NOCOMMA   0

void strdollar(double x, char *s)
{
   char buff[50];
   int comma, i, len, leadin, neg;

   neg = i = 0;
   if (x < 0.0) {                       /* Is it negative?            */
      neg = 1;
   }

   sprintf(buff, "%17.2f", fabs(x));    /* Format into a string       */
   while (isspace(buff[i]))             /* Eat white space            */
      i++;

   len = strlen(&buff[i]) - 3;          /* Ignore pennies .00 for now */

   if (len > 14) {                      /* Too long?  (14 = 17 - 3)   */
      strcpy(s, "**out of range**");
      return;
   }
   if (neg) {
      *s++ = '-';
   }

   comma = (len > 3) ? COMMA : NOCOMMA; /* At least one comma?        */

   *s++ = '$';                          /* Build string               */

   leadin = len % 3;                    /* Digits before first comma  */

   while (leadin--) {                   /* Do leading digits          */
      *s++ = buff[i++];
   }

   if (comma && len % 3) {              /* Do first comma if needed   */
      *s++ = ',';
   }

   len -= (len % 3);                    /* Subtract digits written    */

   while (len--) {                      /* Do rest of string          */
      *s++ = buff[i++];
      if (len % 3 == 0 && len) {        /* Another comma?             */
         *s++ = ',';
      }
   }
   *s = '\0';                           /* Make it a string           */
   strcat(s, &buff[i]);                 /* Add the pennies back in    */
}
/*****
			      strdigit()

      This function displays the string passed to the function as
   digits in one of three forms: octal, decimal, hexadecimal. If
   you want, the ASCII digits can be displayed below the string
   with the proper spacing for easy comparison.

   Argument list:    char *s       the string to be displayed
                     int val       the numeric form desired:
                                       1 = octal
                                       2 = decimal
                                       3 = hex
				   Any other values will be displayed
				   as characters.
                     int flag      a flag to display ASCII below
                                   digits

                                       0 = no display
                                       1 = display ASCII

   Return value:     void

*****/


void strdigit(char *s, int val, int flag)
{
   static char *form1[] = {"%3o ", "%3d ", "%3x "};
   char *ptr;

   ptr = s;
   if (val > 0 && val < 4) {               /* Proper range for val?   */
      while (*s) {                         /* If so, show it          */
         printf(form1[val - 1], *s++);
      }
   } else {
      flag = 1;                            /* If not, show ASCII      */
   }

   if (flag) {
      s = ptr;
      printf("\n");
      while (*s) {
         printf("%3c ", *s++);
      }
   }

}
/*****
                            strndelend()

      This function deletes a specified number of characters from the
   end of a string. Note that the function does not change the string if
   you try to delete more characters than actually are in the string.

   Argument list:    char *s      the string to be searched
                     int n        the number of characters to be
                                  deleted

   Return value:     int          0 if string unchanged, 1 otherwise

*****/


int strndelend(char *s, int n)
{
   int len;

   len = strlen(s);
   if (len < n)
      return 0;

   s[len - n] = '\0';
   return 1;
}
/*****
                              strdelcn()

      This function deletes the specified number of occurrences of a
   specified character from a string.

   Argument list:    char *s        the string to be searched
                     int n          the number of occurrences to delete
                     char c         the character to be deleted

   Return value:     void

*****/


void strdelcn(char *s, int n, char c)
{
   while (*s) {
      if (*s == c && n) {
         strcpy(s, s + 1);
         n--;
      } else {
         s++;
      }
   }
}
/*****
                              strdelc()

      This function deletes all occurrences of a character from a
   string.

   Argument list:    char *s       the string to be searched
                     char c        the character to be deleted

   Return value:     void

*****/


void strdelc(char *s, char c)
{
   while (*s) {
      if (*s == c) {
         strcpy(s, s + 1);
      } else {
         s++;
      }
   }
}
/*****
			       strcw()

      This function determines the number of words in a string.

   Argument list:    char *s      pointer to the string to search

   Return value:     int          the number of words found

*****/


int strcw(char *s)
{
   int count;

   count = 0;
   while (*s) {                         /* For the entire string...   */
      if (isalpha(*s)) {                /* If a word has started...   */
         while (isalpha(*s)) {          /* ...find its end...         */
            s++;
         }
         count++;                       /* ...and count it            */
      } else {
         while (!isalpha(*s)) {         /* Otherwise, spin though it  */
            if (*s == NULL)             /* unless you find its end    */
               break;
            s++;
         }
      }
   }
   return count;
}
/*****
                              strbobb()

      This function deletes all white space (as defined by the isspace()
   function) from the end of a string.

   Argument list:    char *s      the string to be searched

   Return value:     void

*****/

void strbobb(char *s)
{
   int len;

   len = strlen(s);
   len--;
   while (isspace(*(s + len) )) {
      len--;
   }
   *(s + len + 1) = '\0';
}
/*****
                            startega43()

      This function attempts to place an EGA screen into the 43-row
   mode. I/O in this mode requires the program to control all screen
   I/O before DOS 4.0.

   Argument list:    void

   Return value:     int       0 if an error, 1 otherwise

*****/


int startega43(void)
{
   unsigned int base;
   int mode;
   union REGS ireg;

   mode = egatest();
   if (mode < 0)                         /* No EGA present            */
      return 0;
   mode = getvmode();
   if (mode < 2 || mode > 3)
      return 0;
   ireg.x.ax = mode;                     /* Reset screen mode         */
   int86(0x10, &ireg, &ireg);
   ireg.x.ax = 0x1112;                   /* Set double dot            */
   ireg.h.bl = 0;                        /* for block load            */
   int86(0x10, &ireg, &ireg);

   poke(0x87, 0x40, peek(0x87,0x40) | 0x01);
   ireg.x.ax = 0x0100;
   ireg.h.bh = 0x00;
   ireg.x.cx = 0x0600;
   int86(0x10, &ireg, &ireg);

   base = peek(0x63, 0x40);              /* Port address for CRT      */
   outportb(base, 0x14);
   outportb(base + 0x01, 0x07);
   ireg.x.ax = 0x1200;                   /* Do EGA 43                 */
   ireg.h.bl = 0x20;
   int86(0x10, &ireg, &ireg);
   return 1;
}
/*****
                             sfiledate()

      This function sets the date stamp for the specified disk file.

   Argument list:    FILE *fp      pointer to the open file
                     unsigned d    the date as a packed number

   Return value:     int           the date as a DOS-packed number

*****/



void sfiledate(FILE *fp, unsigned d)
{
   union REGS ireg;

   ireg.h.ah = 0x57;
   ireg.h.al = 1;
   ireg.x.bx = fileno(fp);
   ireg.x.dx = d;
   intdos(&ireg, &ireg);
}
/*****
                             setvpage()

      This function sets the currently active video page. Valid
   page values are influenced by the current screen mode [see
   setvmode()] and the video hardware in use. No checking is
   performed other than ensuring that the page value does not
   exceed 7.

   Argument list:    int page       the page to be activated

   Return value:     void

*****/


#define MAXPAGE   8

void setvpage(int page)
{
   union REGS ireg;

   ireg.h.ah = 0x05;                            /* Function 0x05 */
   ireg.h.al = (page % MAXPAGE);

   int86(0x10, &ireg, &ireg);
}
/*****
                            setvmode()

      This function sets the display mode for the video device.

   Argument list:    int mode   The list of possible values
                                includes the following:

   0  40x25 BW text, color card         8  160x200 16-color PCjr
                                                   graphics
   1  40x25 color text                  9  320x200 16-color PCjr
                                                   graphics
   2  80x25 BW text                    10  640x200 4-color PCjr
						   graphics
   3  80x25 color                      13  320x200 16-color EGA
                                                   graphics
   4  320x200 4-color graphics         14  640x200 16-color EGA
						   graphics
   5  320x200 4-color graphics         15  640x350 monochrome EGA
                                                   graphics
   6  640x200 2-color graphics         16  640x350 4- or 16-color
                                                   EGA graphicsA
   7  monochrome text

   Return value:     void

*****/


void setvmode(int mode)
{
   union REGS ireg;

   ireg.h.ah = 0x00;                      /* Function 0 */
   ireg.h.al = mode;

   int86(0x10, &ireg, &ireg);
}
/*****
                             setvflag()

      This function turns the verify flag on or off.

   Argument list:    int flag      a value of 1 turns verify on; 0
                                   turns it off

   Return value:     void

*****/



void setvflag(int flag)
{
   union REGS ireg;

   ireg.h.ah = 0x2e;
   ireg.h.al = flag;
   ireg.h.dl = 0;
   intdos(&ireg, &ireg);
}
/*****
                             sfiletime()

      This function sets the time stamp for the specified disk file.

   Argument list:    FILE *fp      pointer to the open file
                     unsigned d    the time as a packed number

   Return value:     int           the time as a DOS-packed number

*****/


void sfiletime(FILE *fp, unsigned d)
{
   union REGS ireg;

   ireg.h.ah = 0x57;
   ireg.h.al = 1;
   ireg.x.bx = fileno(fp);
   ireg.x.cx = d;
   intdos(&ireg, &ireg);
}
/*****
                           set_cntrlbrk()

      This function is used to set Ctrl-Break or Ctrl-C checking.
   The state of the flag must be either 0 or 1.

   Argument list:    int flag      0 if no checking wanted;
                                   1 if checking is wanted

   Return value:     int           0 if Ctrl-Break is off;
                                   1 if it is on
*****/



int set_cntrlbrk(int flag)
{
   union REGS ireg;

   ireg.h.ah = 0x33;                     /* Function 51               */
   ireg.h.al = 0x01;                     /* Prepare for setting it    */
   ireg.h.dl = flag;
   intdos(&ireg, &ireg);

   return ireg.h.dl;
}
/*****
                             saydollar()

      This function converts a double to its verbal equivalent. It
   most likely would be useful for check printing. Note that the
   input range for the double should be less than one billion dollars,
   although you can extend the limit. Remember, however, that you
   will push the double's precision if you go much beyond the limit
   set here.

      One final caution: Be sure the character pointer is large
   enough to hold the output. You might want to make it at least 150
   bytes.

   Argument list:    double x      the amount to convert
		     char *s       the string to hold the result

   Return value:     void

*****/


void saydollar(double x, char *s)
{
   char buff[80], done[200];
   static char *units[] = {"0", "one", "two", "three", "four", "five",
                           "six", "seven", "eight", "nine"},
               *teens[] = {"ten", "eleven", "twelve", "thirteen",
                           "fourteen", "fifteen","sixteen",
                           "seventeen", "eighteen", "nineteen"},
                *tens[] = {"", "ten", "twenty", "thirty", "forty",
                           "fifty", "sixty", "seventy", "eighty",
                           "ninety"},
              *denoms[] = {"", " hundred ", " thousand ", " million "};

	int len, passes;

   sprintf(buff, "%.2f", x);
   done[0] = '\0';
   passes = len = strlen(buff) - 3;

   while (len > -1) {
      switch (len % 3) {                /* Divide into groups of 3     */
         case 0:                        /* Millions, thous, hundreds   */
            if (buff[0] == '.') {
               strcat(done, " dollars and ");
               len = 3;
            } else {
               if (len) {
                  if (strlen(done)) {
                     strcat(done, denoms[len / 3 + 1]);
                  }
                  if (buff[0] != '0') {
                     strcat(done, units[(int) (buff[0] - '0')]);
                     strcat(done, denoms[1]);
                  }
               } else {
                  if (done[strlen(done) - 2] == 'd') {
                     strcat(done, "no");
                  }
                  strcat(done, " cents");
               }
            }
            len--;
            break;
         case 1:                        /* Units                       */
            if (buff[0] != '0') {
               strcat(done, units[(int) (buff[0] - '0')]);
            }
            if (buff[0] == '0' && passes == 1) { /* No dollars         */
               strcat(done, "no dollars");
               len--;
               break;
            }
            if (len == 1 && strlen(done) == 1) { /* When just 1 dollar */
               strcat(done, "dollar");
            }
            len--;
            break;
         case 2:                        /* Tens                        */
            if (buff[0] == '1') {       /* Special case for teens amts */
               strcat(done, teens[buff[1] - '0']);
               strcpy(buff, &buff[1]);
               len -= 2;
               break;
            } else {
               strcat(done, tens[buff[0] - '0']);
               if (buff[0] != '0' && buff[1] != '0')
                  strcat(done, "-");
               len--;
            }
            break;
      }                                 /* End switch (len)            */
      strcpy(buff, &buff[1]);
   }                                    /* End while (len              */
   strcpy(s, done);
}
/*****
                            save_screen()

      This function is used to save the contents of a text screen,
   starting at row-col for deep rows. Each row has wide characters in
   it. The contents are copied into the buffer pointed to by s.

   Argument list:    int row      starting row position
                     int col      starting column position
                     int wide     the width of each row to save
                     int deep     the number of rows to save
                     char *s      a buffer to hold the data

   Return value:     void
*****/

extern char far *start;
extern int maxwide;


void save_screen(int row, int col, int wide, int deep, char *s)
{
   char far *base;
   int col_offset, i, j, pass, row_offset;

//   prepare();
   base = start;

   row--;                                /* Screen based on 0,0       */
   col--;
   row_offset = maxwide * sizeof(int);   /* For a row increment       */
   col_offset = col * sizeof(int);       /* A column offset           */
   pass = wide * 2;                      /* One element width         */

   base += (row * row_offset + col_offset);
   for (i = 0; i < deep; i++) {
      for (j = 0; j < pass; j++, s++) {
         *s =  *(base + (i * row_offset) + j);
      }
   }
}
/*****
                              rightstr()

      This function copies the right-most num characters from the
   source string to the destination string. If the length of the
   source string is less than num, NULL is returned. This function
   is similar to the RIGHT$() statement in Basic.

   Argument list:   char *d      the destination string
                    char *s      the source string
                    int num      starting character in the source
                                 string

   Return value:    char *       pointer to the destination string

*****/


char *rightstr(char *d, char *s, int num)
{
   char *temp;
   int len, offset;

   len = strlen(s);
   if (len < num) {
      return NULL;
   } else {
      temp = d;
      offset = len - num;         /* Starting offset in source string */
      s += offset;
      do {
         *d++ = *s;
      } while (*s++);
   }
   return temp;
}
/*****
			     read_scr()

      This function reads video memory and attempts to form a string
   using the word currently under the cursor. The program first scans
   left to find the start of the word and then scans right to find
   the end of the word. Scanning ends (in either direction) when the
   character read returns !isalpha(). If the cursor is not sitting on
   an alpha character (if it is sitting on a blank space, for example),
   a null string is returned.

      This function should be used only in the text mode--not graphics.


   Argument list:    int row      row cursor position
                     int col      column cursor position
                     char *buff   pointer to char to hold the string

   Return value:     void


      CAUTION: Because this function uses direct reads of video memory,
   it might not work on some not-so-compatible compatibles. Also, the
   function can be used only when compiled with a memory model using
   four-byte pointers (a large-model or a mixed-model compiler).
*****/

void read_scr(int row, int col, char *buff)
{
   char c, far *ptr;
   unsigned int mode, wide;

   mode = getvmode();               /* Get video mode                 */
   if (mode > 7 || (mode > 3 && mode < 7)) {
      *buff = '\0';                 /* Can't be in graphics mode      */
      return;
   }

   wide = getvcols();               /* Get column width               */

                                    /* This is why the large pointers */

   ptr = (mode == 7) ? (char far *) 0xb0000000 :
                       (char far *) 0xb8000000;

   ptr  += ((row - 1) * wide + col - 1) * 2;

   if (!isalpha(*ptr)) {            /* Are we in a word?              */
      *buff = '\0';                 /* Nope                           */
      return;
   }

   for (;;) {                       /* Scan left to start of word     */
      c = *ptr;
      if (isalpha(c))               /* Quit when no letter read       */
         ptr -= 2;
      else
         break;
   }

   for (;; buff++) {                /* Build string via screen        */
      ptr += 2;
      c = *ptr;
      if (!isalpha(c)) {            /* Quit when not a letter         */
         break;
      } else {
         *buff = c;
      }
   }
   *buff = '\0';
}
/*****
                            read_mouse()

      This function enables you to read the mouse's position and status.
   On return from the interrupt, the following information is available:

         ireg.x.bx  =  button status, where bits 0 and 1 are for the
                       left and right buttons. If the button is pressed,
                       the bit is 1. If there is a middle button, it
                       uses bit 2.

         ireg.x.cx  =  horizontal cursor position
         ireg.x.dx  =  vertical cursor position

      Therefore, the return values in ireg provide the necessary
   information.


   Argument list:    int *row      pointer to the row position of
                                   mouse cursor
                     int *col      pointer to the column position of
                                   mouse cursor
                     int *button   pointer to return the button status

   Return value:     void

*****/



void read_mouse(int *row, int *col, int *button)
{
   union REGS ireg;

   ireg.x.ax = 0x03;                /* Read mouse position and status */
   int86(0x33, &ireg, &ireg);
   *button = ireg.x.bx;
   *col = ireg.x.cx;
   *row = ireg.x.dx;

}
/*****

			   putchars()

      This function is used to print a string in color on the screen
   using direct video access. The function enables the foreground
   and background colors to be set. No error-checking is performed on
   the x-y coordinates or on the color values. The function assumes
   the cursor is positioned before the call.

   Argument list:    char *s        the string to be printed
                     int fcolor     the foreground color
                     int bcolor     the background color

   Return value:     void

*****/


#define TAB    3
#define BELL   7

void putchars(char *s, int fcolor, int bcolor)
{
   int col, row, wide;
   unsigned int far *ptr, far *base, attribute;

   wide = getvcols();                      /* Width of display */
   base = ptr = (getvdev() == 2) ? (unsigned int far *) 0xb8000000 :
                                   (unsigned int far *) 0xb0000000;
   attribute = (fcolor + bcolor) << 8;
   find_cursor(&row, &col);
   row--; col--;                   /* Adjust for 0,0       */
   ptr += row * wide + col;        /* Find screen location */
   while (*s) {
      switch (*s) {
         case '\n':
         s++;
         row++;
         ptr = base + row * wide;
	 break;
      case '\b':
         s++;
         ptr--;
         break;
      case '\r':
         s++;
         ptr = base + row * wide;
         break;
      case '\t':
         s++;
         ptr += TAB;
         break;
      case '\f':
         s++;
         break;
      case '\a':
         s++;
         putchar(BELL);
         continue;
      case '\\':
         ptr++;
            break;
         default:
         ptr++;
         break;
      }
      *ptr = *s++ + attribute;
   }
}
/*****
                             packtime()

      This function collapses the time into an unsigned integer using
   the DOS disk format with bits: 0x00 - 0x04 = sec, 0x05 - 0x0a =
   minutes, and 0x0b - 0x0f = hour. Seconds are in two-second
   increments (0 - 29).

   Argument list:    int sec        seconds
                     int min        minutes
                     int hour       hour

   Return value:     unsigned int   the packed time

*****/

unsigned int packtime(int sec, int min, int hour)
{
   unsigned int result;

   sec >>= 1;                   /* Divide seconds in half             */
   result = sec;
   min <<= 0x05;
   hour <<= 0x0b;
   result += min;
   result += hour;
   return result;
}
/*****
			     packstime()

      This function takes the system time and converts it to a packed
   DOS value for the time.

   Argument list:    void

   Return value:     unsigned int      the time as a DOS-packed number

*****/


unsigned int packstime(void)
{
   union REGS ireg;

   ireg.h.ah = 0x2c;
   intdos(&ireg, &ireg);
   return packtime(ireg.h.dh, ireg.h.cl, ireg.h.ch);
}
/*****
			     packsdate()

      This function takes the system date and converts it to a packed
   DOS value for the date.

   Argument list:    void

   Return value:     unsigned int      the date as a DOS-packed number

*****/


unsigned int packsdate(void)
{
   union REGS ireg;

   ireg.h.ah = 0x2a;
   intdos(&ireg, &ireg);
   return packdate(ireg.h.dl, ireg.h.dh, ireg.x.cx);
}
/*****
                             packdate()

      This function collapses the date into an unsigned integer, using
   the DOS disk format: 0x00 - 0x04 = day, 0x05 - 0x08 = month, 0x09 -
   0x0f = year. The year is formed relative to 1980.

   Argument list:    int day        the day
                     int month      the month
                     int year       the year

   Return value:     unsigned int

*****/

unsigned int packdate(int day, int month, int year)
{
   unsigned result = 0;

   result = day;
   month <<= 0x05;
   if (year < 100)                       /* No century given?         */
      year -= 80;
   else
      if (year >= 1980)
         year -= 1980;
   year <<= 0x09;
   result += month;
   result += year;
   return result;
}
/*****
                             natldate()

      This function returns the date in different formats.

   Argument list:    char *buff     to hold the resulting date string
                     int day        the day
		     int month      the month
                     int year       the year
                     int sep        the character used to separate
                                    dates
                     int where      which format to use:
                                       0 = US       mm/dd/yy
				       1 = Europe   dd/mm/yy
				       2 = Japan    yy/mm/dd

   Return value:     void

*****/

void natldate(char *buff, int day, int month, int year, int sep, int where)
{
   char form[20];

   while (year > 100)
      year -= 100;
   strcpy(form, "%02d%c%02d%c%02d");     /* Zero padding  */

   switch (where) {
      case 0:                            /* US            */
         sprintf(buff, form, month, sep, day, sep, year);
         break;
      case 1:                            /* Europe        */
         sprintf(buff, form, day, sep, month, sep, year);
         break;
      case 2:                            /* Japan         */
         sprintf(buff, form, year, sep, month, sep, day);
         break;
     default:                            /* Default is US */
         sprintf(buff, form, month, sep, day, sep, year);
         break;
   }
}
/*****
                           mouse_vrange()

      This function enables you to set the mouse max-min values for the
   row coordinates. The range permitted falls within 0, 200.

   Argument list:    int min      the min row position
                     int max      the max row position

   Return value:     void

*****/



void mouse_vrange(int min, int max)
{
   union REGS ireg;

   ireg.x.ax = 0x08;                /* Function to set vertical range */
   ireg.x.cx = min;
   ireg.x.dx = max;
   int86(0x33, &ireg, &ireg);
}
/*****
                           mouse_status()

      This function determines whether the mouse driver is installed
   and how many buttons the mouse has. The ax is loaded with the
   function number (0x00), and interrupt 0x33 is called.

   Argument list:    int buttons      pointer to the number of mouse
                                      buttons available

   Return value:     int              nonzero if the mouse is installed;
                                      0 if not. Note that after the call
                                      to int86(), the bx holds the number
				      of mouse buttons.

*****/


int mouse_status(int *buttons)
{
   union REGS ireg;

   ireg.x.ax = 0x00;                 /* Function 0x00--mouse status   */
   int86(0x33, &ireg, &ireg);        /* bx is number of mouse buttons */
   *buttons = ireg.x.bx;
   return ireg.x.ax;
}
/*****
                           mouse_release()

      This function enables you to see whether the mouse button has been
   released. The row and column values are those that existed when the
   button was released.

      Although it is not included in this function, ireg.x.bx holds the
   number of releases for the button after the interrupt. This counter
   is set to zero after the call.

   Argument list:    int row      the new row position
                     int col      the new column position
		     int button   the button to check

   Return value:     int          the button status: 1 if the button is
				  pressed, 0 if not

*****/



int mouse_release(int *row, int *col, int button)
{
   union REGS ireg;

   ireg.x.ax = 0x06;                    /* Function to get mouse data */
   ireg.x.bx = button;                  /* The button to inspect      */
   int86(0x33, &ireg, &ireg);
   *col = ireg.x.cx;
   *row = ireg.x.dx;
   return (ireg.x.ax);                  /* Return button status       */
}
/*****
                            mouse_press()

      This function enables you to check which mouse button was pressed
   and the mouse's row-column position when the press occurred. The
   button passed in is the one that is checked.

   Argument list:    int row      the new row position
                     int col      the new column position
                     int button   button to check

   Return value:     int          the button status

*****/



int mouse_press(int *row, int *col, int button)
{
   union REGS ireg;

   ireg.x.ax = 0x05;              /* Function to get mouse data       */
   ireg.x.bx = button;            /* Update only on this button press */
   int86(0x33, &ireg, &ireg);
   *col = ireg.x.cx;
   *row = ireg.x.dx;
   return (ireg.x.ax);            /* Return button status             */
}
/*****
                           mouse_hrange()

      This function enables you to set the mouse max-min values for the
   column coordinates. The range permitted must fall within 0-640.

   Argument list:    int min      the min column position
                     int max      the max column position

   Return value:     void

*****/



void mouse_hrange(int min, int max)
{
   union REGS ireg;

   ireg.x.ax = 0x07;              /* Function to set horizontal range */
   ireg.x.cx = min;
   ireg.x.dx = max;
   int86(0x33, &ireg, &ireg);
}
/*****
                          mouse_cursor_t()

      This function enables you to redefine the mouse cursor when in the
   text mode. Note that this function works only when in the text (not
   graphics) video mode, hence the 't' at the end of the function name.

      NOTE: If a hardware cursor is selected, the screen and mask
   arguments are interpreted to be the beginning and ending scan lines
   for the cursor.

   Argument list:    int type      the type of cursor:

				      0 = software will define the
                                          cursor
                                      1 = hardware will define it

                     int screen    defines the cursor screen
                     int mask      defines the cursor mask

   Return value:     void

*****/


void mouse_cursor_t(int type, int screen, int mask)
{
   union REGS ireg;
   struct SREGS s;             /* CAUTION: MUST BE "SREG" FOR ECO-C88 */

   segread(&s);                          /* Read segment reg          */
   s.es = s.ds;                          /* Load es with dseg         */
   ireg.x.ax = 0x0a;                     /* Set text cursor           */
   ireg.x.bx = type;                     /* Type of cursor            */
   ireg.x.cx = (unsigned) screen;        /* Screen mask               */
   ireg.x.dx = (unsigned) mask;          /* Cursor mask               */
   int86x(0x33, &ireg, &ireg, &s);       /* Set all registers         */
}
/*****
                          mouse_cursor_on()

      This function enables you to turn the mouse cursor on. The
   function maintains an internal counter that determines whether the
   cursor is on; if the counter is 0, the cursor is on. By calling this
   function and function 0x02, you can turn the mouse cursor on and off.

   Argument list:    void

   Return value:     void

*****/


void mouse_cursor_on(void)
{
   union REGS ireg;

   ireg.x.ax = 0x01;                     /* Toggle cursor on          */
   int86(0x33, &ireg, &ireg);

}
/*****
                         mouse_cursor_off()

      This function enables you to turn the mouse cursor off. The
   function decrements the internal cursor counter. You should alternate
   calls to mouse_cursor_on() and mouse_cursor_off() for things to work
   properly.

   Argument list:    void

   Return value:     void

*****/


void mouse_cursor_off(void)
{
   union REGS ireg;

   ireg.x.ax = 0x02;                     /* Toggle cursor off         */
   int86(0x33, &ireg, &ireg);
}
/*****
                          mouse_cursor_g()

      This function enables you to redefine the mouse cursor. The
   code shown here defines an arrow to use as the mouse cursor. Note
   that this function works only when in the graphics (not text)
   video mode, hence the 'g' at the end of the function name.

      If you write out the binary bit positions for the mask[] array,
   you can see how the cursor is defined.

   Argument list:    void

   Return value:     void

*****/



void mouse_cursor_g(void)
{
   static unsigned int mask[] = {
      0x3ff, 0x1ff, 0x0fff, 0x7ff, 0x3ff, 0x1ff, 0xff, 0x7f,
      0x3f, 0x1f, 0x1ff, 0x10ff, 0x30ff, 0xf87f, 0xf87f, 0xfc3f,
      0x00, 0x4000, 0x6000, 0x7000, 0x7800, 0x7c00, 0x7e00, 0x7f00,
      0x7f80, 0x78c0, 0x7c00, 0x4600, 0x0600, 0x0300, 0x300, 0x0180};
   union REGS ireg;
   struct SREGS s;             /* CAUTION: MUST BE "SREG" FOR ECO-C88 */

   segread(&s);                          /* Read segment reg          */
   s.es = s.ds;                          /* Load es with dseg         */
   ireg.x.ax = 0x09;                     /* Set graphics cursor       */
   ireg.x.bx = 0x01;                     /* Column hot spot           */
   ireg.x.cx = 0x01;                     /* Row hot spot              */
   ireg.x.dx = (unsigned) mask;          /* Pointer to mask           */
   int86x(0x33, &ireg, &ireg, &s);       /* Set all registers         */
}
/*****
                          mouse_counters()

      This function enables you to read the mouse row-col counters.
   Each unit represents about .01 inch and has the range of a signed
   int (about plus/minus 32000).

      Note that the values returned represent the changes in the
   counts since the last call.

   Argument list:    int *row      pointer to the row count
                     int *col      pointer to the column count

   Return value:     void

*****/



void mouse_counters(int *row, int *col)
{
   union REGS ireg;

   ireg.x.ax = 0x0b;                /* Function to read motion counts */
   int86(0x33, &ireg, &ireg);
   *col = ireg.x.cx;
   *row = ireg.x.dx;
}
/*****
                               midstr()

      This function copies num characters from the source string
   to the destination string, beginning with element start. If
   the length of the source string is less than num, then NULL
   is returned. If num is 0, the function copies all characters
   from the source string beginning with the start character.
   This function is similar to the MID$() statement in Basic.

   Argument list:   char *d      the destination string
                    char *s      the source string
                    int start    starting character in the source
				 string
		    int num      the number of characters to copy

   Return value:    char *       pointer to the destination string

*****/


char *midstr(char *d, char *s, int start, int num)
{
   char *temp;
   int len, offset;

   len = strlen(s);
   if (len < num + start) {
      return NULL;
   } else {
      if (num == 0) {
         num = len - start + 1;
      }
      temp = d;
      offset = start - 1;  /* Starting offset in source string */
      do {
         *d++ = *(s + offset);
      } while (*s++ && num--);
   }
   *(d - 1) = '\0';
   return temp;
}
/*****
                             maketime()

      This function formats the system time into the string passed to
   the function, using interrupt 0x21. The function allows for a 12-
   or a 24-hour clock. If a 12-hour clock is used, the input string
   must allow for three more characters to hold the time.

   Argument list:    char *buff     pointer to a character array for
                                    the time
                     int sep        the character to be used to space
                                    the time fields
                     int mode       0 if a 12-hour clock is wanted,
				    nonzero for a 24-hour clock.

   Return value:     void
*****/


void maketime(char *buff, int sep, int mode)
{
   char time[3];
   union REGS ireg;

   ireg.h.ah = 0x2c;
   intdos(&ireg, &ireg);

   time[0] = '\0';
   if (mode == 0) {
      if (ireg.h.ch > 12) {
         ireg.h.ch -= 12;
         strcpy(time, " PM");
      } else {
         strcpy(time, " AM");
      }
   }
   sprintf(buff, "%02d%c%02d%c%02d %s", ireg.h.ch, sep, ireg.h.cl,
                 sep, ireg.h.dh, time);

}
/*****
                             makedate()

      This function formats the system date into the string passed to
   the function using interrupt 0x21.

   Argument list:    char *buff     pointer to a character array for
                                    the date
                     int sep        the character to be used to space
                                    the fields
                     int zpad       0 =  no leading zeros
                                    1 =  leading zeros to be printed
                                    ? =  free-form

   Return value:     void
*****/


void makedate(char *buff, int sep, int zpad)
{
   char form[20];
   union REGS ireg;

   ireg.h.ah = 0x2a;
   intdos(&ireg, &ireg);

   switch (zpad) {
      case 0:
         strcpy(form, "%02d%c%02d%c%02d");         /* Zero padding    */
         break;
      case 1:
         strcpy(form, "%2d%c%2d%c%2d");            /* Blank space     */
         break;
      default:
         strcpy(form, "%d%c%d%c%d");               /* Free form       */
         break;
   }
   sprintf(buff, form, ireg.h.dh, sep, ireg.h.dl, sep, ireg.x.cx - 1900);
}
/*****
                              leftstr()

      This function copies the left-most num characters from the
   source string to the destination string. If the length of the
   source string is less than num, then NULL is returned. This
   function is similar to the LEFT$() statement in Basic.

   Argument list:   char *d      the destination string
                    char *s      the source string
                    int num      starting character in the source
                                 string

   Return value:    char *       pointer to the destination string

*****/


char *leftstr(char *d, char *s, int num)
{
   int len;

   len = strlen(s);
   strncpy(d, s, num);
   if (num < len)
      d[num] = '\0';
   return d;
}
/*****
                             leapyear()

      This function determines whether a certain year is a leap year.

   Argument list:    int year      the year

   Return value:     int           1 if it is a leap year, 0 if not

*****/

int leapyear(int year)
{
   if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
      return 1;
   else
      return 0;
}
/*****
                             kill_file()

      This function deletes the specified disk file, and sets the
   global system variable (named errno) to the error condition.

   Argument list:    char *fname      the name of the file to delete

   Return value:     int              0 if OK, -1 on error

*****/

extern int errno;


int kill_file(char *fname)
{
   union REGS ireg, oreg;

   ireg.h.ah = 0x41;
   ireg.x.dx = (unsigned) fname;
   intdos(&ireg, &oreg);
   if (oreg.x.cflag) {                   /* An error?                 */
      errno = oreg.x.ax;
      return -1;
   }
   return 0;
}
/*****
                             kbstatus()

      This function returns the status of the keyboard. The return
   value is an integer whose bit interpretations are explained below.
   If the bit is turned on, it means that the key is pressed. Only the
   low byte has meaning.

   Argument list:    void

   Return value:     int       bit: 0     Right Shift key
                                    1     Left Shift key
                                    2     Control key
				    3     Alt key
                                    4     Scroll Lock key
                                    5     Num Lock key
                                    6     Caps Lock key
                                    7     Insert key

*****/


int kbstatus(void)
{
   union REGS ireg;

   ireg.h.ah = 0x02;                     /* Function 2, Int 0x16      */
   int86(0x16, &ireg, &ireg);
   return ireg.h.al;                     /* Return status byte        */
}
/*****
			      julian()

      This function determines the Julian date for the date specified.
   The count includes the day specified.

   Argument list:    int month      the month
                     int day        the day
                     int year       the year

   Return value:     int            the days from Jan 1 to the date

*****/

int julian(int day, int month, int year)
{
   static int runsum[] = {0, 31, 59, 90, 120, 151, 181, 212,
                          243, 273, 304, 334, 365};
   int total;

   total = runsum[month - 1] + day;
   if (month > 2) {
      total += leapyear(year);
   }
   return (total);
}
/*****
                           getfdate_time()

      This function returns the date or time associated with a disk
   file. The function can be used with wild cards (*, ?) if buff is
   passed as a null pointer on the second and subsequent calls.


   Argument list:    char *buff      pointer to the file mask. If
                                     multiple searches are made,
                                     all calls after the first call
                                     must pass a null pointer.

		     char *out       pointer to the string that will
                                     hold the date or time

                     int which       0 for the date, 1 for the time

   Return value:     int             0 if all goes well, -1 if error
                                     or if all files have been found

*****/


#define ERROREND -1

int getfdate_time(char *buff, char *out, int which)
{
   int done, d, m, y;
   unsigned int temp;
   static struct ffblk p;

   if (buff != NULL) {
      done = findfirst(buff, &p, 0);
      if (done == ERROREND) {
         return ERROREND;
      }
   } else {
      done = findnext(&p);
   }
   if (done != ERROREND) {
      if (which) {                       /* Time */
       temp = p.ff_ftime;
 unpacktime(&d, &m, &y, temp);
 sprintf(out, "%02d:%02d:%02d", y, m, d);
      } else {                           /* Date */
       temp = p.ff_fdate;
 unpackdate(&d, &m, &y, temp);
 sprintf(out, "%02d/%02d/%02d", m, d, y);
      }
   } else {
      return ERROREND;
   }
   return 0;
}
/*****
			     getfiletime()

      This function gets the time stamp for the specified disk file.

   Argument list:    FILE *fp      pointer to the open file

   Return value:     int           the time as a DOS packed number

*****/



int getfiletime(FILE *fp)
{
   union REGS ireg;

   ireg.h.ah = 0x57;
   ireg.h.al = 0;
   ireg.x.bx = fileno(fp);
   intdos(&ireg, &ireg);
   return ireg.x.cx;
}

/*****
			     getfiledate()

      This function gets the date stamp for the specified disk file.

   Argument list:    FILE *fp      pointer to the open file

   Return value:     int           the date as a DOS packed number

*****/


int getfiledate(FILE *fp)
{
   union REGS ireg;

   ireg.h.ah = 0x57;
   ireg.h.al = 0;
   ireg.x.bx = fileno(fp);
   intdos(&ireg, &ireg);
   return ireg.x.dx;
}

/*****
			     getfileattrib()

      This function returns the attribute of a disk data file.

   Argument list:    char *fname      the name of the file

   Return value:     int               0 = normal disk file
                                       1 = read-only file
                                       2 = hidden file
                                       4 = system file
                                       8 = volume label
                                      16 = subdirectory
				      32 = archive

*****/


int getfileattrib(char *fname)
{
   union REGS ireg;

   ireg.h.ah = 0x43;
   ireg.h.al = 0;
   ireg.x.dx = (unsigned) fname;
   intdos(&ireg, &ireg);
   if (ireg.x.cflag) {                   /* An error                  */
      errno = ireg.x.ax;                 /* Global error variable     */
      return -1;
   } else {
      return ireg.x.ax;                  /* Attribute of file         */
   }
}

/*****
                             getvmode()

      This function determines the display mode for the
video device.

   Argument list:    void

   Return value:     int      the display mode, the value of
which has
			      the following meanings:

   0  40x25 BW text, color card      8  160x200 16-color
PCjr graphics
   1  40x25 color text               9  320x200 16-color
PCjr    "
   2  80x25 BW text                 10  640x200 4-color PCjr
"
   3  80x25 color                   13  320x200 16-color EGA
"
   4  320x200 4-color graphics      14  640x200 16-color EGA
"
   5  320x200 4-color graphics      15  640x350 monochrome
   6  640x200 2-color graphics      16  640x350 4 or 16-
color
                                    17  640x480 VGA 2-color
graphics
   7  monochrome text               18  640x480 VGA 16-color
"
				    19  320x200 VGA 256-
color  "

*****/


int getvmode(void)
{
   union REGS ireg;

   ireg.h.ah = 0x0f;          /* Function 0x0f gets video
mode */

   int86(0x10, &ireg, &ireg);
   return (ireg.h.al);
}
/*****
                             getvflag()

      This function returns the verify flag.

   Argument list:    void

   Return value:     int       0 if verify flag is off, 1 if on

*****/


int getvflag(void)
{
   union REGS ireg;

   ireg.h.ah = 0x54;
   intdos(&ireg, &ireg);
   return ireg.h.al;
}
/*****
                            getstrleft()

      This function uses cursor control to accept string input, but
   it displays the characters to the left as they are entered rather
   than to the right. When the input string is completed, the string
   is displayed, left-justified, in the input field width.

   Argument list:    int row        starting row position for input
                     int col        starting column position for input
                     char buff[]    where the input is placed
                     int max        the maximum field length of string
                     char plot      the character to be used for
				    displaying field length

   Return value:     void

*****/


#define ENTER  '\r'                /* NOTE: Some might use a newline  */
#define DEL    0x53                /* Special Function key Del        */
#define BACK   '\b'
#define BELL   7

void getstrleft(int row, int col, char buff[], int max, char plot)
{
   int fd, i;

   cursor(row, col);
   for (i = 0; i < max; i++)
      putchar(plot);

   fd = fileno(stdout);            /* Find fd for stdout              */
   col += max;
   i = 0;
   for (i = 0; i < max; ) {
      buff[i] = getch();
      if (buff[i] == ENTER) {      /* If end of input, make a string  */
         buff[i] = '\0';
         break;
      }
      if (buff[i] == 0) {          /* If special DEL function key     */
         buff[i] = getch();
         if (buff[i] == DEL) {
            buff[i] = BACK;        /* Make it a backspace             */
         }
      }
      switch (buff[i]) {
         case BACK:                /* Do backspace                    */
            if (i < 1) {           /* Make sure something is left     */
               putchar(BELL);
            } else {
               cursor(row, col - i);
               putchar(plot);      /* Rewrite prompt line character   */
               i--;
               if (i) {            /* Don't bother if nothing there   */
                  write(fd, buff, i);
               }
            }
            break;
         default:                  /* Write the character moving left */
            cursor(row, col - (i + 1));
            i++;
            write(fd, buff, i);
            break;
      }
   }
   cursor(row, col - max);         /* Rewrite string left justified   */
   write(fd, buff, i);
   for ( ; i < max; i++)
      putchar(plot);
}
/*****
                               getsm()

      This function behaves in a manner similar to gets(), except that
   it allows for a maximum number of input characters. The carriage
   return is not part of the character count.

   Argument list:    char *buff      the character array to hold the
                                     input
                     int max         maximum characters allowed

   Return value:     char *          pointer to start of string

*****/


#define ENTER  '\r'                   /* Might also be '\n'           */

char *getsm(char *buff, int max)
{
   char *ptr;
   int c, fd, i;

   ptr = buff;
   fd = fileno(stdout);               /* So we can use write()        */
   for (i = 0; i < max; ) {
      c = getch();
      if (c == ENTER) {               /* End of input?                */
         break;
      }
      if (c == '\b' && i > 0) {       /* Backspace but not first char */
         write(fd, "\b \b", 3);
         i--;
         buff--;
         continue;
      }
      if (c == '\b') {                /* Backspace and is first char  */
         write(fd, "\a", 1);
      } else {                        /* Looks OK now                 */
         *buff++ = (char) c;
         write(fd, &c, 1);
         i++;
      }
   }
   *buff = '\0';                      /* Make it a string             */
   if (i > max)                       /* It was too long              */
 return '\0';
   else
 return ptr;
}
/*****
                              getint()

      This function accepts input from the keyboard to form an integer
   number. When the input is entered, the value is converted to a long
   integer and checked against the symbolic constants as defined in
   the (ANSI) limits.h header file. If the value entered does not fall
   within the limits as defined in the header file, an error condition
   is returned.

   Argument list:    int *ptr      a pointer to the integer that will
                                   hold the integer value on success

   Return value:     int           0 on error, 1 if successful

*****/



int getint(int *ptr)
{
   char buff[10];
   long temp;

   gets(buff);
   temp = atol(buff);
   if ( (temp > (long) INT_MAX) || (temp < (long) INT_MIN) ) {
 *ptr = 0;
 return 0;
   } else {
 *ptr = (int) temp;
 return 1;
   }
}
/*****
									  getfsize()   BORLAND VERSION

      This function returns a disk file's size. If wild cards are
   used (such as * or ?), the function returns the size of each file
   that matches the file mask.

   Argument list:    char *buff      pointer to the file mask. If
                                     multiple searches are made,
                                     all calls after the first call
                                     must pass a null pointer.
		     long *size      pointer to the long that will
                                     hold the file size

   Return value:     int             0 if all goes well, -1 if error
                                     or if all files have been found

*****/

#define ERROREND    -1


int getfsize(char *buff, long *size)
{
   int done;
   static struct ffblk p;

   if (buff != NULL) {
      done = findfirst(buff, &p, 0);
      if (done == ERROREND) {
         return ERROREND;
      }
   } else {
      done = findnext(&p);
   }
   if (done != ERROREND) {
      *size = p.ff_fsize;
   } else {
      return ERROREND;
   }
   return 0;
}
/*****
                            getfilename()

      This function determines whether the string passed to it is a
   valid MS-DOS file name.

   Argument list:    char *s      the string to be tested

   Return value:     int          0 if not valid, 1 if okay

*****/


#define MAXFILELEN   12
#define PRIMARY      8
#define SECONDARY    3

int getfilename(char *s)
{
   char *ptr, *tptr;
   int i, len;

   ptr = s;
   len = strlen(s);
   if (len > MAXFILELEN || len == 0)
      return 0;

   tptr = memchr(s, '.', len);
   if (tptr) {                       /* There is an extension         */
      i = tptr - ptr;
      if (i > PRIMARY) {             /* Does primary name exceed 8?   */
        return 0;
      }                              /* Does secondary name exceed 3? */
      if (len - (i + 1) > SECONDARY) {
         return 0;
      }
   }

   while (*s) {
      if (!isprint(*s) ) {           /* Any ctrl or graphics chars?   */
         return 0;
      }
      switch (*s) {
         case ' ':                   /* Check for illegal characters  */
         case '^':
         case '+':
         case '=':
         case '/':
         case '[':
         case ']':
         case '\"':
         case ':':
         case ';':
         case ',':
         case '?':
         case '*':
         case '\\':
         case '<':
         case '>':
         case '|':
            return 0;
         default:
            s++;
      }
   }
   return 1;
}
/*****
			      getfld()

      This function gets input from the keyboard as a formatted
   string. The function uses getch() to input the characters
   entered. Because getch() is not buffered, no carriage-return
   (Enter key) needs to be pressed. Also note that because getch()
   does not echo the input to the screen, getch() is followed by a
   putchar() for the character entered. Some compilers provide
   the function getche(), which does echo the character entered
   and could be used instead of the getch()-putchar() pair.

      Output is specified in the arguments presented to the function.

   Argument list:    int row      row position for cursor
                     int col      column position for cursor
                     int f[]      an array that tells how the input
                                  fields are organized. That is:

                                     f[0] = total number of input
                                            fields (n)
                                     f[1] = length of field 1
                                       .
                                       . more field lengths
                                       .
				     f[n] = total input length

	       char delims[]      delimiters to use between fields
	       char *s            string to receive the input

   Return value:     void

*****/


#define EVER   ;;

void getfld(int row, int col, int f[], char delims[], char *s)
{
   int count, i, fields, sub;

   fields = f[0];                        /* How many fields           */
   cursor(row, col);
   sub = i = 0;
   count = 1;
   for (EVER) {
      if (i == f[fields + 1]) {
         break;
      }
      if (f[count] == sub && delims[count - 1]) {
         *s++ = delims[count - 1];
         putchar(delims[count++ - 1]);
         sub = 0;
         i++;
      }
      *s = getch();
      putchar(*s++);
      i++;
      sub++;
   }
   *s = '\0';
}
/*****
                               getch()

      This function does unbuffered input from the keyboard and
   performs Ctrl-C and Ctrl-Break checking. If either of these two
   input conditions is sensed, interrupt 0x23 is executed. Note
   that input characters are not echoed.

   Argument list:    void

   Return values:    int       the character entered at the keyboard

*****/


int getch(void)
{
   union REGS ireg;

   ireg.h.ah = 0x08;                     /* Function 8                */
   intdos(&ireg, &ireg);

   return ireg.h.al;
}
/*****
                             geditstr()

      This function enables input and editing of string data. If the
   input strings are empty, the function receives the data in the
   normal manner. If the first character of s is non-null, it is
   assumed that a valid string has been passed for editing. When the
   Enter key is pressed (that is, c == NEWLINE), the new string data
   is copied into s. If Escape is pressed, the edit is aborted and no
   change is made to the contents of s.

   Argument list:    int row      the row address for the cursor
                     int col      the column address for the cursor
		     char *s      the input string

   Argument list:    int          NEWLINE if data accepted,
                                  ESCAPE if edit aborted

*****/


#define MAXSLEN   256

#ifndef TRUE
   #define TRUE  1
#endif

#define MAXSLEN   256

int geditstr(int row, int col, char *s)
{
   char buff[MAXSLEN], *ptr;
   int bindex, c, c1, len, temp,arow,acol;

   c1 = col;
   bindex = 0;
   memset(buff, 0, MAXSLEN);             /* Clear buffer              */
   if (*s) {
      cursor(row, col);
      strcpy(buff, s);
      puts(buff);
   }
   cursor(row, col);
   while (TRUE) {
      c = getch();
      switch (c) {
         case FKEY:                      /* Special function keys     */
            c = getch();
            switch (c) {
               case HOME:                /* Go to start of string     */
                  c1 = col;
                  bindex = 0;
                  cursor(row, c1);
                  break;
   do_ctrl_d:  case RARROW:              /* Move cursor 1 right       */
                  c1++;
                  cursor(row, c1);
                  bindex++;
                  break;
               case END:                 /* Go to end of string       */
                  bindex = strlen(buff);
                  c1 = col + bindex;
                  cursor(row, c1);
                  break;
   do_ctrl_s:  case LARROW:              /* Move cursor 1 left        */
                  c1--;
                  cursor(row, c1);
                  bindex--;
                  break;
   do_ctrl_g:  case DELETE:              /* Delete char at cursor     */
                  len = strlen(buff);
                  strcpy(&buff[bindex], &buff[bindex + 1]);
                  buff[len] = '\0';
                  cursor(row, c1);
                  puts(&buff[bindex]);
                  cursor(row, col + len - 1);
                  putchar(' ');
                  cursor(row, c1);
                  break;
               case INSERT:              /* Insert char at cursor     */
                  cursor(row, c1 + 1);
                  puts(&buff[bindex]);
                  len = strlen(&buff[bindex]);
                  memmove(&buff[bindex + 1], &buff[bindex], len + 1);
                  buff[bindex] = ' ';
                  cursor(row, c1);
                  putchar(' ');
                  cursor(row, c1);
                  break;
               default:
                  putchar(BELL);
                  break;
            }                            /* End of inner switch       */
            break;                       /* for FKEYS                 */

         case NEWLINE:                   /* End of input              */
            strcpy(s, buff);
            break;
         case BACKSPACE:                 /* Backspace                 */
            strcpy(&buff[bindex - 1], &buff[bindex]);
            bindex--;
            c1--;
            cursor(row, c1);
            puts(&buff[bindex]);
            len = strlen(buff);
            cursor(row, col + len);
            putchar(' ');
            cursor(row, c1);
            break;
         case CTRL_A:                    /* Move word left            */
            if (bindex) {
               temp = buff[bindex - 1];
               buff[bindex - 1] = '\0';
               ptr = strrchr(buff, ' ');
               buff[bindex - 1] = temp;
               if (ptr) {
                  bindex = ptr - buff + 1;
               } else {
                  bindex = 0;
               }
            }
            c1 = col + bindex;
            cursor(row, c1);
            break;
         case CTRL_D:                    /* Move letter right         */
            goto do_ctrl_d;
         case CTRL_F:                    /* Move word right           */
            len = strlen(&buff[bindex]);
            ptr = memchr(&buff[bindex + 1], ' ', len);
            if (ptr) {
               bindex = ptr - buff + 1;
            } else {
               bindex = strlen(buff);
            }
            c1 = col + bindex;
            cursor(row, c1);
            break;
         case CTRL_G:                    /* Delete char (= DELETE)    */
            goto do_ctrl_g;
         case CTRL_S:                    /* Move letter left          */
            goto do_ctrl_s;
         case CTRL_T:                    /* Delete word right         */
            len = strlen(&buff[bindex]);
            if (len) {
               ptr = memchr(&buff[bindex + 1], ' ', len);
               if (ptr) {
                  strcpy(&buff[bindex], ptr + 1);
               } else {
                  buff[bindex] = '\0';
		  find_cursor(&arow,&acol);
		  eraeol(arow,acol);
		  break;
               }
               if (strlen(&buff[bindex])) {
                  cursor(row, c1);
                  printf("%s", &buff[bindex]);
		  find_cursor(&arow,&acol);
		  eraeol(arow,acol);
		  cursor(row, c1);
               }
            }
            break;
         default:                        /* ASCII key pressed         */
            cursor(row, c1);
            putchar(c);
            buff[bindex] = c;
            bindex++;
            c1++;
            break;
      }
      if (c == NEWLINE || c == ESCAPE)
         break;
   }                                     /* End while (TRUE)          */
   if (c == NEWLINE) {
      strcpy(s, buff);
   }
   return c;
}
/*****
                               eral()

      This function erases a line on the screen at the specified
   row position.

   Argument list:    int row    the line (row) to be erased

   Return value:     void

*****/



void eral(int row)
{
   eraeol(row, 1);
}
/*****
                              eraeos()

      This function erases to the end of the screen. The call to
   getvcols() determines the number of columns currently in use
   on the screen.

   Argument list:    int row    the row position for the cursor
                     int col    the column position for the
				cursor
   Return value:     void

*****/


#define DOWN    0x07

void eraeos(int row, int col)
{
   eraeol(row, col);
   scroll(row, 1, getvcols(), 24 - row, 0, DOWN);
}

/*****
                              eraeol()

      This function erases to the end of the specified line. The
   call to getvcols() determines how many columns currently are
   in use on the screen. Because columns are assumed to begin at
   1 (not 0), the starting column value has 1 subtracted from it.

   Argument list:    int row    the row position for the cursor
                     int col    the column position for the
                                cursor
   Return value:     void

*****/



#define DOWN    0x07
#define UP      0x06


void eraeol(int row, int col)
{
   scroll(row, col, getvcols() - col, 1, 1, DOWN);
}
/*****

			     erabos()

      This function erases to the beginning of the screen. The
   call to getvcols() determines the number of columns currently in
   use on the screen.

   Argument list:    int row    the row position for the cursor
		     int col    the column position for the
				cursor
   Return value:     void

*****/

#define UP      0x06

void erabos(int row, int col)
{

   erabol(row, col);
   scroll(1, 1, getvcols(), row - 1, 0, UP);
}
/*****

                             erabol()

      This function erases to the beginning of the line. The
   getvcols() call determines the number of columns currently in
   use on the screen.

   Argument list:    int row    the row position for the cursor
		     int col    the column position for the
				cursor

   Return value:     void

*****/

#define DOWN 0x07

void erabol(int row, int col)
{
   int wide;

   wide = getvcols();
   cursor(row, 1);
   if (col > wide)                     /* Is the column value too big */
      col = wide;
	scroll(row, 1, col, 1, 1, DOWN);
}
/*****
                             endega43()

      This function places the screen back to mode 3 and restores
   the cursor to a start line of 6 and an end line of 7. Note that
   peek() and poke() are assumed to work on a word (16 bits).

   Argument list:    int mode      the desired screen mode on exit
                                   from the 43-line mode.

   Return value:     void

*****/


void endega43(int mode)
{
   union REGS ireg;

   poke(0x85, 0x40, (peek(0x85,0x40) & 0xff00) | 0x000e);
   poke(0x88, 0x40, (peek(0x88,0x40) & 0xff00) | 0x00f9);
   poke(0x87, 0x40, peek(0x87, 0x40) & 0xfffe);
   ireg.x.ax = mode;
   int86(0x10, &ireg, &ireg);
}
/*****
			      egatest()
      This function determines whether an EGA system is present for
   video display.

   Argument list:    void

   Return value:     int       -1 if no EGA present; otherwise, the
                               number of 64K EGA memory blocks
                               available (0 = 64K, 1 = 128K, etc.)
*****/


int egatest(void)
{
   union REGS ireg;

   ireg.h.ah = 0x12;
   ireg.h.al = 0x00;
   ireg.h.bl = 0x10;
   int86(0x10, &ireg, &ireg);
   if (ireg.h.bl == 0x10)
      return -1;
   else
      return ireg.h.bl;
}
/*****
			       cls()

      This function is used to clear the screen and home (row = 1,
   col = 1) the cursor.

   Argument list:    void

   Return value:     void

*****/


void cls(void)
{
   scroll(1, 1, getvcols(), 25, 0, 0x07);
}
/*****
                             clrgetch()

      This function clears the keyboard type-ahead buffer before
   reading a single character from the keyboard. The keyboard input
   routine is interrupt 0x21, function 0x08, which waits for a key to
   be entered.

   Argument list:    void

   Return value:     int       the character entered

*****/



int clrgetch(void)
{
   union REGS ireg;

   ireg.h.ah = 0x0c;                     /* Function 12               */
   ireg.h.al = 0x08;                     /* Prepare for function 8    */
   intdos(&ireg, &ireg);

   return ireg.h.al;
}
/*****
			      brkchk()

      This function detects whether the Ctrl-Break or Ctrl-C
   checking flag is set or clear. If the flag is set, a process
   (for example, disk I/O) could be interrupted and cause problems
   later.

   Argument list:    void

   Return value:     int       0 if Ctrl-C-Break is off;
                               1 if it is on

*****/



int brkchk(void)
{
   union REGS ireg;

   ireg.h.ah = 0x33;                     /* Function 51               */
   ireg.h.al = 0x00;                     /* Just read current status  */
   intdos(&ireg, &ireg);

   return ireg.h.dl;
}
/*****
			    getvcols()

      This function determines the number of columns being used
   by the video display via interrupt 0x10, function 0x0f. Most
   compilers require including the dos.h header file. Several
   other library routines call this function, such as ereol(),
   erabos(), and so on.

   Argument list:    void

   Return value:     int      the number of columns currently being used
                              by the video display (40 or 80). 0 is for
			      graphics mode.

*****/



int getvcols(void)
{
   union REGS ireg;

   ireg.h.ah = 0x0f;

   int86(0x10, &ireg, &ireg);
   if (ireg.h.al < 2)
      return 40;              /* 40-column mode */

   if (ireg.h.al > 3 && ireg.h.al != 7)
      return 0;               /* Return 0 for any graphics mode */
   else
      return 80;              /* 80-column mode */
}
/*****

                             cursor()

      This function places the cursor at row-col as given by the
   function arguments. NOTE: For speed reasons, valid row and
   column numbers are NOT checked. getvcols() could be used to
   check valid columns; rows should not exceed 25. The value 1 is
   subtracted from row and column so that the upper left corner
   of the screen is 1,1 rather than 0,0.

   Argument list:    int row    the row position for the cursor
                     int col    the column position for the
				cursor

   Return value:     void

*****/



void cursor(int row, int col)
{
   union REGS ireg;

   ireg.h.ah = 0x02;                      /* Function number 2 */
   ireg.h.bh = getvpage();                /* Page ?            */
   ireg.h.dh = row - 1;
   ireg.h.dl = col - 1;

   int86(0x10, &ireg, &ireg);

}
/*****
			   find_cursor()

      This function finds the current row and column position of
   the cursor, and fills in the two pointers with the appropriate
   values. The value of 1 is added to the results to agree with a
   home position of 1,1 rather than 0,0.

   Argument list:    int *row      the row position for the cursor
                     int *col      the column position for the
				   cursor

   Return value:     void

*****/



void find_cursor(int *row, int *col)
{
   union REGS ireg;

   ireg.h.ah = 0x03;                   /* Function 3 */
   ireg.h.bh = getvpage();             /* Page ?     */
   int86(0x10, &ireg, &ireg);

   *row = (int) ireg.h.dh + 1;
   *col = (int) ireg.h.dl + 1;
}
/*****

			   get_cursor_sign()

      This function reads the cursor's starting and ending scan
   lines. Normal values are: start = 6, end = 7. The function
   fills in the two pointers with the appropriate values.

   Argument list:    int *start      the starting scan line for
                                     the cursor
                     int *end        the ending scan line for the
				     cursor

   Return value:     void

*****/




void get_cursor_sign(int *start, int *end)
{
   union REGS ireg;

   ireg.h.ah = 0x03;                   /* Function 3 */
   ireg.h.bh = getvpage();             /* Page 0     */
   int86(0x10, &ireg, &ireg);

   *start = (int) ireg.h.ch;
   *end = (int) ireg.h.cl;
}
/*****

			   set_cursor_sign()

      This function changes the size of the cursor. Normal values
   would be: start = 6, end = 7. If the value of start is larger
   than the value of end, a split cursor results (for example,
   start = 8, end = 1).

   Argument list:    int start      the starting scan line for
                                    the cursor
		     int end        the ending scan line for the
                                    cursor

   Return value:     void

*****/



void set_cursor_sign(int start, int end)
{
   union REGS ireg;

   ireg.h.ah = 0x01;
   ireg.h.ch = (char) start;
   ireg.h.cl = (char) end;

   int86(0x10, &ireg, &ireg);

}
/*****
			     getvpage()

      This function gets the active video page.

   Argument list:    void

   Return value:     int        the currently active page

*****/




int getvpage(void)
{
   union REGS ireg;

   ireg.h.ah = 0x0f;                            /* Function 0x0f */

   int86(0x10, &ireg, &ireg);
   return (ireg.h.bh);
}
/*****
                             c_scroll()

      This function scrolls the screen by way of a call to interrupt
   0x10. The function is the same as scroll(), except that the color
   can be changed.

   Argument list:    int row        the row position for the window
		     int col        the column position for the window
                     int wide       the width of the window
                     int deep       the depth of the window
                     int num        the number of lines to scroll within
				    the window (all are scrolled if 0)
		     int f          0x06 for up-scroll, 0x07 for down
                     int color      attribute for blanks in window

   Return value:     void

*****/



void c_scroll(int row, int col, int wide, int deep, int num, int f, int color)
{
   union REGS ireg;

   row--;                               /* Index from (1, 1)  */
   col--;
   ireg.h.ah = f;
   ireg.h.al = num;
   ireg.h.ch = row;
   ireg.h.cl = col;
   ireg.h.dh = row + deep - 1;
   ireg.h.dl = col + wide;
   ireg.h.bh = color;

   int86(0x10, &ireg, &ireg);
}
/*****
                              cls_c()

      This function clears the screen using the background color
   passed to the function. The colors are the normal background
   colors for the attribute byte.

   Argument list:    int color      the color for the background

   Return value:     void

*****/


void cls_c(int color)
{
   c_scroll(1, 1, getvcols(), 25, 0, 0x07, color);
}
/*****
                             colorchr()

      This function is used to print a character on the screen in
   color and enables foreground-background colors to be set. The
   valid colors are the following:

   ---------- Foreground -------------        -- Background --

   0   black         8   gray                   0   black
   1   blue          9   light blue             1   blue
   2   green        10   light green            2   green
   3   cyan         11   light cyan             3   cyan
   4   red          12   light red              4   red
   5   magenta      13   light magenta          5   magenta
   6   brown        14   yellow                 6   brown
   7   white        15   light white            7   white


   Notice that bit 3 (values above 8) sets the intensity bit. If
   bit 7 is set, the data are set to the blink mode.

   Argument list:    int c          the character to be printed
		     int fcolor     the foreground color
		     int bcolor     the background color

   Return value:     void

*****/



void colorchr(int c, int fcolor, int bcolor)
{
   union REGS ireg;

   ireg.h.ah = 0x09;                      /* Function 0x09        */
   ireg.x.cx = 1;                         /* Number of characters */
   ireg.h.bh = getvpage();                /* Video page           */
   ireg.h.al = (char) c;
   ireg.h.bl = (char) (fcolor | bcolor);

   int86(0x10, &ireg, &ireg);
}
/*****

                            colorstr()

      This function is used to print a string in color on the
   screen. The function allows the foreground and background
   colors to be set. No error-checking is performed on the x-y
   coordinates or on the color values.

   Argument list:    char *s        the string to be printed
                     int fcolor     the foreground color
                     int bcolor     the background color

   Return value:     void

*****/



void colorstr(char *s, int fcolor, int bcolor)
{
   int col, row, wide;

   wide = getvcols();                        /* Width of display */
   find_cursor(&row, &col);
   while (*s) {
      switch (*s) {
	 case '\n':
            s++;
            row++;
	    col = 1;
	    break;
	 case '\b':
            s++;
	    col--;
            break;
         case '\r':
	    s++;
	    col = 1;
            break;
	 case '\t':
            s++;
            col += TAB;
	    break;
	 case '\f':
	    s++;
            break;
	 case '\a':
            s++;
	    putchar(BELL);
	    continue;
	 case '\\':
            col++;
	    break;
         default:
            col++;
	    break;
      }
      cursor(row, col);
      colorchr(*s++, fcolor, bcolor);
      if (col > wide) {
         row++;
         col = 1;
      }
   }
   cursor (row, col);
}
/*****

			     border()

      This function sets the border to the color specified as the
   argument to this function. This function can be used only when
   mode 4 is active. The symbolic constants are provided in
   color.h.

   Argument list:    int color       the color for the border
				     with the following values:

	0   black             8   gray
	1   blue              9   light blue
        2   green            10   light green
	3   cyan             11   light cyan
	4   red              12   light red
	5   magenta          13   light magenta
	6   brown            14   yellow
	7   white            15   light white

   Return value:     void

*****/


void border(int color)
{
   union REGS ireg;

   int mode;

   mode = getvmode();
   if ((mode > 3 && mode < 7) || mode > 7)
      return;
   if (getvmode() != 0x04)          /* Only set border color in this mode */
      return;
   ireg.h.ah = 0x0b;                /* Function 0x0b                      */
   ireg.h.bh = 0;                   /* Must be 0 to set border            */
   ireg.h.bl = color;

   int86(0x10, &ireg, &ireg);

}
/*****
			      scrmem()

      This function is used to format and write an argument directly
   to video memory. The fifth argument is a control string (control)
   that uses the normal printf()-type string with conversion characters.
   The sixth (and subsequent) argument(s) must agree with the number
   and sequence in the control string.

   Argument list:   int row        the row position for output
		    int col        the column position for output
                    int fore       the foreground color
                    int back       the background color
		    char *control  the control string
		    ...            the arguments to print

     Return value:       void

*****/

void scrmem(int col, int row, int fore, int back, char *control, ...)
{
   unsigned char buff[MAXSTR], *ptr;
   unsigned int far *s;                 /* We need large pointer */
   unsigned attr, byte;
   int mode, width;
   va_list parms;

   width = getvcols();                  /* Get columns           */
   mode = getvmode();                   /* Get mode              */
   attr = ((back << 4) + fore) << 8;    /* Set colors            */
					/* Which base memory?    */
   s = (mode == 7) ? (unsigned int far *) 0xb0000000L :
		     (unsigned int far *) 0xb8000000L;
   s += row * width + col;
   ptr = buff;
   va_start(parms, control);
   vsprintf(buff, control, parms);

   while (*ptr) {
      *s++ = attr + *ptr++;
   }
   va_end(parms);
}
