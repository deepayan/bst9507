#include stdio
#include curses
#include math

#define OFINQ 2
#define OFADD 1
#define OFNOADD 0

#define OFF 0
#define ON 1

extern int out_file_opt;

extern FILE *prtout;

extern WINDOW *prompt;

extern float **data;
extern char **var_names;
extern int no_dat;
extern int no_var;
extern int eff_no_dat;   /*   no of unmasked data  */
extern char *mask;

#include "[user.bst9507.headers]regression.h"

#include "[user.bst9507.headers]linear_models.h"

void lm_analysis(void);
void standard_output_for_regression(WINDOW*,sreg*);


/* Software for linear model analysis */





void lm_analysis()
   {

   WINDOW *lm=newwin(22,79,1,0);
   sreg *rr_main;
   int ans;

   mvwaddstr(lm,2,2,"REGRESSION");
   scrollok(lm,TRUE);
   wrefresh(lm);
   choose_variables_for_regression(rr_main);
   run_regression(rr_main,1);         /*  1 for output option enabled */
   standard_output_for_regression(lm,rr_main);


return;

   say_prompt("Do you want to check for violation of assumptions ?");
   fflush(stdin);
   ans=getche();
   if(ans=='n'||ans=='N'){ delwin(lm); return; }






   delwin(lm);
   return;

   }






void standard_output_for_regression(WINDOW*lm,sreg *rr)
   {
   int i,j,ans,ans1;

   ans='n';
   if(out_file_opt==OFADD)ans='y';
   else if(out_file_opt==OFINQ)
   	{
   	say_prompt("Append results to printable output file ? [N]");
   	ans=getche();
   	}
   if(ans=='Y')ans='y';

   if(ans=='y')
	{
	fprintf(prtout,"\n\nestimated regression equation :\n\n");

	fprintf(prtout,"\n%-15s = %15g",var_names[rr->dep],rr->est_beta[0]);
	j=1;
	for(i=0;i<no_var;i++)
	    if(rr->var_indic[i]==1)
		{
		fprintf(prtout,"\n + %30g * %s",rr->est_beta[j],var_names[i]);
		j++;
		}
	}


   wprintw(lm,"\n\n\n   y           y_hat         e_hat \n\n");
   if(ans=='y')fprintf(prtout,"\n\n\n   y           y_hat         e_hat \n\n");
   wrefresh(lm);

   for(i=0;i<no_dat;i++)
	{
	wrefresh(lm);
	if(rr->case_indic[i]==0)
		{
		wsetattr(lm,_BOLD);
		if(ans=='y')fprintf(prtout,"(not used) ");
		}
	else 
		{
		wclrattr(lm,_BOLD);
		if(ans=='y')fprintf(prtout,"           ");
		}


	wprintw(lm,"%20g%20g%20g\n",data[rr->dep][i],rr->predy[i],rr->error[i]);
	if(ans=='y')fprintf(prtout,"%20g%20g%20g\n",data[rr->dep][i],rr->predy[i],rr->error[i]);
   	wrefresh(lm);
	}

   wclrattr(lm,_BOLD);

   wprintw(lm,"\n\nestimated variance :  %f\n",rr->var_est);
   if(ans=='y')fprintf(prtout,"\n\nestimated variance :  %f\n\n",rr->var_est);
   wrefresh(lm);


/*show_mat(var_mat);


   test_for_beta(beta,var_mat,xx.m-xx.n);             testing for beta


label1:
   printf("\nDo you want to test for some other values of beta ? [N] ");
   ans=getche();

   if((ans=='y')||(ans=='Y'))goto label1;
   printf("\nDo you want to test hypotheses of the form Aß=0 ? [N] ");
   ans=getche();
label2:
   if((ans=='y')||(ans=='Y'))general_test_for_beta(xx,,var_hat);

   if((ans=='y')||(ans=='Y'))
   {
      printf("\nDo you want to test another Aß=0? [N] ");
   ans=getche();
   }
   if((ans=='y')||(ans=='Y'))goto label2;
*/





   say_prompt("Do you want to save relevant variables ? [N]");

   ans=getche();

   if(ans=='y'||ans=='Y')
   	{

   	say_prompt("Save predicted values ? [Y]");
   	fflush(stdin);
   	ans1=getche();
   	if(ans1!='n'&&ans1!='N')
   	   {
   	   increment_no_var();
   	   sprintf(var_names[no_var-1],"pred_%d",no_var);
   	   for(i=0;i<no_dat;i++)data[no_var-1][i]=rr->predy[i];
   	   }
	minmax(data[no_var-1]);

   	say_prompt("Save residual values ? [Y]");
   	fflush(stdin);
   	ans1=getche();
   	if(ans1!='n'&&ans1!='N')
   	   {
   	   increment_no_var();
   	   sprintf(var_names[no_var-1],"resid_%d",no_var);
   	   for(i=0;i<no_dat;i++)data[no_var-1][i]=rr->error[i];
   	   }
	minmax(data[no_var-1]);

   	say_prompt("Save leverages ? [Y]");




   	say_prompt("Save standardised residuals ? [Y]");
   	fflush(stdin);
   	ans1=getche();
   	if(ans1!='n'&&ans1!='N')
   	   {
   	   increment_no_var();
   	   sprintf(var_names[no_var-1],"stdresid_%d",no_var);
   	   for(i=0;i<no_dat;i++)data[no_var-1][i]=rr->stdresid[i];
   	   }
	minmax(data[no_var-1]);


/*
   	say_prompt("Save confidence limits ?(not done properly yet) [Y]");
   	fflush(stdin);
   	ans1=getche();
   	if(ans1!='n'&&ans1!='N')
   	   {
   	   increment_no_var();
   	   sprintf(var_names[no_var-1],"upperlim_%d",no_var);
	   effi=0;
   	   for(i=0;i<no_dat;i++)
	      if(mask[i]==OFF)
		{
		data[no_var-1][i]=y_hat.x[effi][0]+3*var_hat;
		effi++;
		}
	      else data[no_var-1][i]=0;

	   minmax(data[no_var-1]);

   	   increment_no_var();
   	   sprintf(var_names[no_var-1],"lowerlim_%d",no_var);
	   effi=0;
   	   for(i=0;i<no_dat;i++)
	      if(mask[i1]==OFF)
		{
		data[no_var-1][i]=y_hat.x[effi][0]-3*var_hat;
		effi++;
		}
	      else data[no_var-1][i1]=0;

	   minmax(data[no_var-1]);
   	   }
*/

	}

   return;
   }




