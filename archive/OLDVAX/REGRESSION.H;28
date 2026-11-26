#include "[user.bst9507.headers]matrix.h"



typedef struct reg_struct
   {

   char const_indic;
   char* case_indic;
   char* var_indic;
   float* predy;
   float* error;
   float* leverage;
   float* stdresid;
   float* est_beta;
   float var_est;
   int df;              /* of var_est */
   int dep;             /* index of depend variable */

   }  sreg;





extern void ols_regn(mat, mat);
extern mat beta_hat_ols(mat, mat);
extern void choose_variables_for_regression( sreg*);
extern void make_design_matrix( sreg*, mat*, mat*);
extern void test_for_beta(mat,mat,int);
extern void general_test_for_beta(mat ,mat,float);





void run_regression(sreg*,int);


void run_regression(sreg *rr,int output_option)
   {
                                /* output_option, if 0, disables
                                  the option of printing the est 
                                  var cov mat of beta_hat(w/o sig²)
                                  to the output file              */

   mat xx,y,beta,y_hat,e_hat,e_tem,var_mat,XT,XTX,P;
   int i1,j1,ans,ans1,k;
   float var_hat;

   make_design_matrix(rr,&xx,&y);

   beta=beta_hat_ols(xx,y);

   rr->est_beta=(float*)malloc(beta.m*sizeof(float));
   for(i1=0;i1<beta.m;i1++)
   	rr->est_beta[i1]=beta.x[i1][0];


   y_hat=mmult(xx,beta);

   e_tem=scalar_mmult(y_hat,-1);
   e_hat=madd(y,e_tem);

   if(xx.m>xx.n)var_hat=norm(e_hat)/(xx.m-xx.n);
   else var_hat=0;

   rr->var_est=var_hat;
   rr->df=xx.m-xx.n;

   XT=transpose(xx);
   XTX=mmult(XT,xx);
   var_mat=inverse(XTX);
   var_mat=scalar_mmult(var_mat,var_hat);
   P=mmult(xx,var_mat);
   P=mmult(P,XT);


if(output_option==1)
   {
   say_prompt("Add estimated variance-covariance matrix of beta_hat to file ? [N]");
   fflush(stdin);
   ans=getche();

   if(ans=='y'||ans=='Y')
	{
	fprintf(prtout,"\n\nestimated variance-covariance matrix of beta_hat :  \n");
	fprintm(prtout,var_mat);
	}

   say_prompt("");
   }

   rr->predy=(float*)malloc((no_dat+6)*sizeof(float));
   rr->error=(float*)malloc((no_dat+6)*sizeof(float));
   rr->leverage=(float*)malloc((no_dat+6)*sizeof(float));
   rr->stdresid=(float*)malloc((no_dat+6)*sizeof(float));

   i1=0;
   if(rr->const_indic==1)
	{
   	for(k=0;k<no_dat;k++)rr->predy[k]=rr->est_beta[0];
	i1++;
	}
   else for(k=0;k<no_dat;k++)rr->predy[k]=0;

say_prompt("error 1");

   j1=0;
   for(;i1<beta.m;i1++)
   	{
   	while(rr->var_indic[j1]!=1)j1++;
   	for(k=0;k<no_dat;k++)
	   {
	   rr->predy[k]+=rr->est_beta[i1]*data[j1][k];
	   }

	j1++;
   	}

   j1=0;
   while(rr->var_indic[j1]!=5)j1++;
   for(k=0;k<no_dat;k++)rr->error[k]=data[j1][k]-rr->predy[k];

   j1=0;
   for(i1=0;i1<no_dat;i1++)
   	if(rr->case_indic[i1]==0)
		{
		rr->leverage[i1]=P.x[j1][j1];
		j1++;
		}
	 else rr->leverage[i1]=0;


   for(k=0;k<no_dat;k++)rr->stdresid[k]=rr->error[k]/sqrt(1-rr->leverage[k]);


   return;

   }






