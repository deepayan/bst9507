/* TSSTRUCT.H  */

typedef struct data
   {
   char *name;
   float*x;
   int n;
   char malloc_indicator;
   float min,max;           /* min & max of data */
   float grafmin,grafmax;   /* min & max to be used for pictures */

   } data;


typedef struct time_series_data
   {
   data X;

   float time_start,time_end;

   data rho_hat,gamma_hat,pacf_hat;
   int p_hat,d_hat,q_hat;
   float *phi_hat,*theta_hat;
   int iphihat,ithetahat,iphi,itheta; /* indicates whether malloced */
   float sigsq_hat;

   int mle_indic;
   data prediction;
   int numpred;

   data rho,gamma,pacf;
   int p,d,q;
   float *phi,*theta;
   float sigsq;

   } TSDATA;

