#include curses
#include math

#include "[user.bst9507.headers]matrix.h"
#include "[user.bst9507.headers]getche.h"

extern float TIN(float*,float*);
extern float TDF(float*,float*);

extern float FIN(float*,float*,float*);
extern float FDF(float*,float*,float*);


void ols_regn(mat, mat);
mat beta_hat_ols(mat, mat);
void choose_variables_for_regression( sreg*);
void make_design_matrix( sreg*, mat*, mat*);
void test_for_beta(mat,mat,int);
void general_test_for_beta(mat ,mat,float);


void ols_regn(mat x,mat y)
   {
   mat beta,xt,xtx,xty;

   xt=transpose(x);
   xty=mmult(xt,y);
   xtx=mmult(xt,x);

   beta=lin_eqn(xtx,xty);

   printm(beta);

   return ;
   }



mat beta_hat_ols(mat x,mat y)
   {
   mat beta,xt,xtx,xty;

   xt=transpose(x);
   xty=mmult(xt,y);
   xtx=mmult(xt,x);

   beta=lin_eqn(xtx,xty);

   return beta;
   }






void choose_variables_for_regression(sreg *rr)
   {

   int i,j,c,count,k,effi;
   int row,col;
   char **list;
   int ans;
   int dep;

   row=eff_no_dat;
   col=no_var;

   rr->case_indic=(char*)malloc(no_dat*sizeof(char));
   rr->var_indic=(char*)malloc(no_var*sizeof(char));

   for(i=0;i<no_var;i++)rr->var_indic[i]=1;
   rr->const_indic=1;
   for(i=0;i<no_dat;i++)
	if(mask[i]==OFF)rr->case_indic[i]=1; else rr->case_indic[i]=0;



   list=(char**)malloc((col+2)*sizeof(char*));
   for(k=0;k<col+2;k++)
   	{
   	list[k]=(char*)malloc(80*sizeof(char));
   	}

   for(k=0;k<col;k++)
   	{
   	sprintf(list[k],"%-15s",var_names[k]);
   	}

   say_prompt("Choose the variable to be regressed by pressing <return>");
   dep=choose_long(list,col,20);
   rr->var_indic[dep]=5;
   rr->dep=dep;

   for(k=0;k<col;k++)
   	{
	sprintf(list[k+2],"%-15s  included",var_names[k]);
   	}

   sprintf(list[0],"EXIT");
   sprintf(list[1],"constant         included");
   sprintf(list[dep+2],"%-15s  excluded",var_names[dep]);

   say_prompt("Choose regressor variables .");

   while(  (ans=choose_long(list,col+2,40)  )  !=  0  )
	{
	if(ans==1)
		{
		if(rr->const_indic==1) { rr->const_indic=0; sprintf(list[1],"constant         excluded"); }
		else { rr->const_indic=1; sprintf(list[1],"constant         included"); }
		}
	else if(rr->var_indic[ans-2]==1)
		{
		rr->var_indic[ans-2]=0;
		sprintf(list[ans],"%-15s  excluded",var_names[ans-2]);
		}
	else if(rr->var_indic[ans-2]==0)
		{
		rr->var_indic[ans-2]=1;
		sprintf(list[ans],"%-15s  included",var_names[ans-2]);
		}

	}   /* end of while */


   say_prompt("");
   return;
   }




void make_design_matrix(sreg *rr,mat *xx,mat *y)
   {

/*takes as input char* rr.var_indic[] --- 5 for regressed, 
   				          1 for included ,
   				          0 for excluded  		
        and rr.const_indic;

*/


   int i,j,c,count,k,effi;
   int ans;
   int dep;
   int row;


   say_prompt("Constructing design matrix...");

   row=0;
   for(i=0;i<no_dat;i++)row+=rr->case_indic[i];

   count= -5+rr->const_indic;
   for(i=0;i<no_var;i++)
   	{
   	count+=rr->var_indic[i];
   	if(rr->var_indic[i]==5)dep=i;
   	}


   init_mat(xx,row,count);
   init_mat(y,row,1);


   effi=0;
   for(i=0;i<no_dat;i++)
     if(rr->case_indic[i]==1)
	{
	y->x[effi][0]=data[dep][i];
	effi++;
	}

   j=0;

   if(rr->const_indic==1)
	{
	say_prompt("Constant term included : coefficient beta_0...");
	for(k=0;k<row;k++) xx->x[k][0]=1;
	j++;
	}


   for(i=0;i<no_var;i++)
     if(rr->var_indic[i]==1)
   	{
	say_prompt("%s included : coefficient beta_%d...",var_names[i],j);
	effi=0;
   	for(k=0;k<no_dat;k++)
     	    if(rr->case_indic[k]==1)
		{
		xx->x[effi][j]=data[i][k];
		effi++;
		}

   	j++;
   	}

   say_prompt("");
   return;

   }






void test_for_beta(mat beta,mat sigma, int dfr)
   {
   mat b;
   int i,k,ans;
   float T,a,s,pval,alpha,alp,blow,bup,se,deg=dfr;

   init_mat(&b,beta.m,1);

   printf("\n\n\nPress any key to continue...");
   getche();

   printf("\033[2J\033[H\nTEST FOR BETA ");
   printf("\n\ndeg of f'dom : %f ",deg);

   printf("\nAppend to output file ? [N] ");ans=getche();
   if(ans=='Y')ans='y';

   if(ans=='y')fprintf(prtout,"\n\n\n\nTEST FOR BETA\n\ndeg of f'dom : %f ",deg); 

   printf("\n\n\nGive the level of significance alpha : \n");scanf("%f",&alpha);
   alp=alpha/2;

   if(ans=='y')fprintf(prtout,"\nlevel of significance : %f ",alpha); 


   printf("\n\nThe hypothesis tested by default is ß=0.Do you want other values ? [N]\n\n");
   i=getche();
   if((i=='y')||(i=='Y'))
	for(k=0;k<b.m;k++){printf("Ho value of beta_%2d :",k);scanf("%f",&b.x[k][0]);}

   a=TIN(&alp,&deg);
   a=fabs(a);
   printf("\n\ntabulated t-value : %f",a);
   if(ans=='y')fprintf(prtout,"\n\ntabulated t-value : %f",a);


   printf("\ncoeff      estimate     ß | Ho     T-value      S.E.         p-value        confidence_int\n");
   if(ans=='y')fprintf(prtout,"\ncoeff      estimate     ß | Ho     T-value      S.E.         p-value        confidence_int\n");

   for(i=0;i<b.m;i++)
   	{
	se=sqrt(sigma.x[i][i]);
   	T=(beta.x[i][0]-b.x[i][0])/se;
   	s=fabs(T);
   	pval=1-TDF(&s,&deg);
   	pval *=2;
	bup=beta.x[i][0] + a*se;
	blow=beta.x[i][0] - a*se;
   	printf("\nbeta_%5g%13g%13g%13g%13g%13g%13g%13g",i,beta.x[i][0],b.x[i][0],T,se,pval,blow,bup);
   	if(ans=='y')fprintf(prtout,"\nbeta_%5g%13g%13g%13g%13g%13g%13g%13g",i,beta.x[i][0],b.x[i][0],T,se,pval,blow,bup);
   	}

   }



void general_test_for_beta(mat x,mat y,float var)
   {
   mat a,b,at,xtx;
   int ans,r,i,j;
   float f,alpha,n1,n2,crv;

   printf("\033[23HPress any key to continue...");
   getche();

   printf("\033[2J\nGeneral test of the form Aß=0");

   printf("\nAppend to output file ? [N] ");ans=getche();
   if(ans=='Y')ans='y';

   printf("\n\nEnter the matrix A of order r x k , r <= k");
   printf("\nHere, k = %d . The test will not be correct if r(A)<r.",x.n);
   printf("\nFirst enter the value of r : ");scanf("%d",&r);
   printf("\nNow enter the matrix A : \n");


   init_mat(&a,r,x.n);

   for(i=0;i<r;i++)
   for(j=0;j< x.n; j++)
	scanf("%f",&a.x[i][j]);

   printf("\n\nTo test Aß=0, where A is");
   printm(a);


   if(ans=='y')
   {
   fprintf(prtout,"\n\nTo test Aß=0, where A is");
   fprintm(prtout,a);
   }

   printf("\n\n\nEnter the level of significance : ");scanf("%f",&alpha);

   if(ans=='y')fprintf(prtout,"\n\nlevel of significance : %f",alpha);


   xtx=transpose(x);
   xtx=mmult(xtx,x);
   xtx=inverse(xtx);

   at=transpose(a);
   b=mmult(xtx,at); at=mcopy(b);
   b=mmult(a,b);
   b=inverse(b);

   at=mmult(x,at);

   b=mmult(at,b);
   at=transpose(at);
   b=mmult(b,at);


   at=mmult(b,y);

   f=norm(at);
   f/= r;
   f/=var;

   n1=r;
   n2=(x.m - x.n);
   alpha=1-alpha;
   crv=FIN(&alpha,&n1,&n2);


   printf("\nDegrees of f'dom : %f    %f",n1,n2);
   printf("\ntabulated F = %f",crv);
   printf("\n observed F = %f",f);

   printf("\n\nSo, the hypothesis is ");
   if(f<crv)printf("accepted.");else printf("rejected");

   if(ans=='y')
   {
   fprintf(prtout,"\nDegrees of f'dom : %f    %f",n1,n2);
   fprintf(prtout,"\ntabulated F = %f",crv);
   fprintf(prtout,"\n observed F = %f",f);

   fprintf(prtout,"\n\nSo, the hypothesis is ");
   if(f<crv)fprintf(prtout,"accepted.");else fprintf(prtout,"rejected");
   }

   crv=1-FDF(&f,&n1,&n2);

   printf("\n\nP-value for this hypothesis : %f",crv);
   if(ans=='y')fprintf(prtout,"\n\nP-value for this hypothesis : %f",crv);

   }


