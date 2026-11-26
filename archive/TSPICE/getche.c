/* GETCHE.C */
#include curses

int getche()
   {
   int k=basgetkey();
   if(k=='')refresh_screen();
   return k;
   }
