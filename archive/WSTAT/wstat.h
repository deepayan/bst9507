#include stdio
#include string

int kernel_option,take_default,out_file_opt;


#define max_var 50


#define UNI 1  /*kernel chices*/
#define TRI 2
#define EPA 3
#define QUA 4
#define TRW 5
#define COS 6
#define GAU 7

#define INQ 100

#define DFYES 1   /*default mode : takes default choice everywhere*/
#define DFNO 0

#define OFNOADD 0
#define OFADD 1   /*output file opern mode*/
#define OFINQ 2

#define OFF 0
#define ON 1

#include "[user.bst9507.headers]wgraf.h"
#include "[user.bst9507.headers]wstat_proc.h"
#include "[user.bst9507.headers]distributions.h"


/*  Currently , this header file is meant for use solely with the
    program wstat.c (ie,wstat.exe) . However , it has several routines
    that can be used elsewhere, so keep this in mind                  */


extern void lm_analysis(void);




void initialise_defaults(void);
void say_prompt(char *);
init_1(WINDOW *,char *,float *,char *);
init_2(WINDOW *,char *,float *,float *,char *,char *);
void bivariate_summary( float**, char**);
int choose_kernel(void);
float fk(int, float);
void histogram( float *,char *);
void kernel(float *, char *);
void standardise(float *);
void kernel_2( float *, float *, char *, char *);
void scatter( float *, float *,  char *, char *);
void scatter_join( float *, float *,  char *, char *);
void transform( float *, int, char *);
void kern_regression(float *, float *,  char *, char *);
void bivariate_histogram( float *, float *, char *, char *);
void least_square(float *, float *,  char *, char *);
void kwixort(float **,int ,int ,int ,int );
void loc_lin(float *, float *, char *, char *);
void modify_setup( void);
void new_variables( void);
void increment_no_var(void);
void minmax(float *);
void set_range(void);
void set_mask(void);
void save_data_set(void);
void mask_using_scatter(void);
void mask_using_listing(void);


