/*****
                               SCOPY.EXE
                                Ver.1.0
                                7/16/91
                              Jack Purdum
                    C Programmer's Toolkit, 2nd Ed.

      This program copies, deletes, and finds disk files, and so on.

*****/

#define MAIN    1

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dir.h>

#include "win.h"          /* Header file with menu macros        */
#include "strconts.h"     /* String constants                    */

struct WINDOW main_screen;

void main(void)
{
   int i;
   unsigned int letter, temp;

   delta = 50;

   read_defaults();
   hot_key_color = FRED;
   file_source[0] = file_dest[0] = '\0';
   do_main_screen();

   cursor(1, 1);
   menu_start_new(menu0, main_menu_f, main_menu_b);

   menulen = 0;
   for (i = 0; menu0[i].prompt; i++) {
      if (menu0[i].plen > menulen)      /* Max menu width             */
         menulen = menu0[i].plen;
   }
   menucount = i;
   cptr = (char *) calloc(menucount, sizeof(char));/* Letter options */
   for (i = 0; i < menucount; i++) {
      cptr[i] = menu0[i].letter;        /* Single-letter choices      */
   }
   temp = last = 0;
   while (TRUE) {
      last = temp;
      cursor(1, nptr[last]);
      letter = menu_choice_new(menu0, main_menu_f, main_menu_b, LBUTTON, SIDEWAYS);
      if (letter == ENTER)
         temp = last;
      if (letter == ESCAPE) {
         break;
      }
      switch (last) {               /* Variable last is a global   */
         case 0:                     /* Copy */
            do_copy();
            break;
         case 1:                     /* Delete */
            do_delete();
            break;
         case 2:                    /* Search */
            do_search();
            break;
         case 3:                     /* Batch   */
            do_batch();
            break;
         case 4:                     /* Read   */
            do_read();
            break;
         case 5:                     /* Defaults   */
            do_defaults();                              /* in drive.c */
            break;
         case 6:                     /* Exit   */
            break;
         default:
            break;
      }
      last = temp;
      menu_off_new(menu0, main_menu_f, main_menu_b);
      if (menu0[last].letter == 'x' || letter == ESCAPE)
         break;
   }
   free(cptr);
   close_window(main_screen);
   menu_end();
   write_defaults();      /* NEW */
   cls();
}




