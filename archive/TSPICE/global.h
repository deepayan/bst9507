
/*   global.h  */

#ifndef GLOBAL_LOADED
#define GLOBAL_LOADED  1

#include curses
#include math
#include stdlib
#include "tsstruct.h"

#define _min(a,b) ((a<b)?a:b)
#define _max(a,b) ((a>b)?a:b)

#define maxtsdata 50 /* max no of realisations that can be stored at a time */
FILE *prtout;
WINDOW *prompt,*head;
TSDATA **tseries;
int ts_in_use;

char **aaa,**bbb,**ddd,**fff,**uuu;

char **arr;
char on[6];
int color;
int w_lenx,w_leny,w_begx,w_begy;
int ix,iy,yy;
int max_wd,max_ht;

int sclr_mode,default_mode,term_type;

#endif

