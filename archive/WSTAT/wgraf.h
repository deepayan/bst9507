

#include string
#include math
#include stdlib
#define max(a,b) ((a>b)?a:b)
#define min(a,b) ((a<b)?a:b)

#include "[user.bst9507.headers]getche.h"
#include "[user.bst9507.headers]window.h"

#define CLALW 1
#define CLINQ 0
#ifndef DFNO
#define DFNO 0
#define DFYES 1
#endif

char **arr;
char on[6];
int color;
int w_lenx,w_leny,w_begx,w_begy;
FILE *out;
char File1[10],File2[10],d[1];
int i,j,ix,iy,yy;
int max_wd,max_ht;

int sclr_mode,default_mode;


void point( int, int);
int get_color( int, int);
void line( int, int, int, int);
void load( int, int, int, int);
void triangle( int, int, int, int, int, int);
void border( void);
void scrprint( void);
void getfile( void);
void print( FILE*);
void clscreen( void); 
void wclscreen( void); 
void initgraph( void);
void abs_clscreen( void); 
void winitgraph( void);
void re_initgraph( void);
void drgraph( void);
void wdrgraph(void);
void drgraph_refined(char *);
void drgraph_refined_nowait(char *);
void plot_graph( float *, int);
void wplot_graph( float *, int);
void column( int, int, int, float, int, int, float, float, float, float);
int  xProj( int, int, int, float, float, float, float);
int  yProj( int, int, int, float, float, float, float);
void plot_graph_2( float **, int , int );
void wplot_graph_2( WINDOW*, float **, int , int );
void show_output(void);
void wshow_output(void);
void save_pix(char *fln);    /* save as .dgp file  */
void save_as_bmp(char *fln);    /* save as .bmp file  */


