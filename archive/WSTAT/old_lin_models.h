#include stdio
#include math
#include "[user.bst9507.headers]matrix.h"
#include "[user.bst9507.headers]getche.h"

extern float TIN(float*,float*);
extern float TDF(float*,float*);
extern float FIN(float*,float*,float*);
extern float FDF(float*,float*,float*);


void ols_regn(mat *,mat *);
mat beta_hat_ols(mat *,mat *);
void convert_to_design_mat(float **,int ,int ,mat *,mat *,char **);
void test_for_beta(mat *,mat *,int);
void general_test_for_beta(mat* ,mat *,float);


void ols_regn(mat *x,mat *y)
   {
   mat beta,a,b;

   a=transpose(x);
   b=mat_mult(&a,y);
   a=mat_mult(&a,x);

   beta=lin_eqn(&a,&b);

   show_mat(&beta);
   }



mat beta_hat_ols(mat *x,mat *y)
   {
   mat beta,a,b;

   a=transpose(x);
   b=mat_mult(&a,y);
   a=mat_mult(&a,x);

   beta=lin_eqn(&a,&b);

   return beta;
   }






void convert_to_design_mat(float **d,int  col,int row,mat *xx,mat *y,char **names)
   {
   int i,j,*ind,c,reg,count,k;

   col++;
   ind=(int*)malloc(col*sizeof(int));
   for(i=0;i<col;i++)ind[i]=1;

   printf("\033[2J");

   printf("\033[4;5H\033(0lqqqqqqqqqqqqqqqqqqqqqqqqqqqqqqqk\033(B");
   printf("\033[5;5H\033(0x\033(B       constant                \033(0x\033(B");
   for(i=1;i<col;i++) printf("\033[%d;5H\033(0x\033(B%15s                \033(0x\033(B",i+5,names[i-1]);
   printf("\033[%d;5H\033(0mqqqqqqqqqqqqqqqqqqqqqqqqqqqqqqqj\033(B",col+5);

   printf("\033[2H\033[7mPress SELECT to choose variable to be regressed.                               \033[0m");

   i=1;

   printf("\033[%d;21H*\033[D",i+5);
   while( (c=getche())!=SELECT )
   	{
   	if(c==UP)
   		{
   		printf("\033[%d;21H ",i+5);
   		i--;
   		if(i<1)i=col-1;
   		printf("\033[%d;21H*\033[D",i+5);
   		}
   	if(c==DN)
   		{
   		printf("\033[%d;21H ",i+5);
   		i++;
   		if(i>=col)i=1;
   		printf("\033[%d;21H*\033[D",i+5);
   		}
   	}


   printf("\033[%d;21H ",i+5);
   printf("\033[%d;25H\033[7mregressed\033[0m",i+5);
   ind[i]=5;
   reg=i;

   printf("\033[2H\033[7mPress RETURN to choose regressors.Press SELECT when complete.                  \033[0m");

   for(i=0;i<col;i++)
   	if(ind[i]==1)printf("\033[%d;25H\033[1mincluded\033[0m",i+5);

   i=0;

   printf("\033[%d;21H*\033[D",i+5);
   while( (c=getche())!=SELECT )
   	{
   	if(c==UP)
   		{
   		printf("\033[%d;21H ",i+5);
   		i--;
   		if(i<0)i=col-1;
   		if(ind[i]==5){i--;if(i<0)i=col-1;}
   		printf("\033[%d;21H*\033[D",i+5);
   		}
   	else if(c==DN)
   		{
   		printf("\033[%d;21H ",i+5);
   		i++;
   		if(i>=col)i=0;
   		if(ind[i]==5){i++;if(i>=col)i=0;}
   		printf("\033[%d;21H*\033[D",i+5);
   		}
   	else if(c==13)
   		{
   		if(ind[i]==1){ind[i]=0;printf("\033[%d;25Hexcluded",i+5);}
           else if(ind[i]==0){ind[i]=1;printf("\033[%d;25H\033[1mincluded\033[0m",i+5);}
   		}
   	}

   printf("\033[2J\033[3HConstructing design matrix...");

   count= -5;
   for(i=0;i<col;i++)count+=ind[i];

   printf("\n\nNo of explanatory variables : %d",count);

   init_mat(xx,row,count);
   init_mat(y,row,1);

   for(i=0;i<row;i++)y->x[i][0]=d[reg-1][i];
   ind[reg]=0;

   j=0;
   if(ind[0]==1)
	{
	printf("\n\nConstant term included : coefficient beta_0...");
	for(i=0;i<row;i++)xx->x[i][0]=1;
	j++;
	}

   for(i=1;i<=col;i++)
     if(ind[i]==1)
   	{
	printf("\n\n%s included : coefficient beta_%d...",names[i-1],j);
   	for(k=0;k<row;k++)xx->x[k][j]=d[i-1][k];
   	j++;
   	}

   return;
   }





void test_for_beta(mat *beta,mat *sigma, int dfr)
   {
   mat b;
   int i,k,ans;
   float T,a,s,pval,alpha,alp,blow,bup,se,deg=dfr;

   init_mat(&b,beta->m,1);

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
	se=sqrt(sigma->x[i][i]);
   	T=(beta->x[i][0]-b.x[i][0])/se;
   	s=fabs(T);
   	pval=1-TDF(&s,&deg);
   	pval *=2;
	bup=beta->x[i][0] + a*se;
	blow=beta->x[i][0] - a*se;
   	printf("\nbeta_%2d  %10.6f  %10.6f  %10.6f   %10.6f   %10.6f   %10.6f   %10.6f",i,beta->x[i][0],b.x[i][0],T,se,pval,blow,bup);
   	if(ans=='y')fprintf(prtout,"\nbeta_%2d  %10.6f  %10.6f  %10.6f   %10.6f   %10.6f   %10.6f   %10.6f",i,beta->x[i][0],b.x[i][0],T,se,pval,blow,bup);
   	}

   }



void general_test_for_beta(mat* x,mat *y,float var)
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
   printf("\nHere, k = %d . The test will not be correct if r(A)<r.",x->n);
   printf("\nFirst enter the value of r : ");scanf("%d",&r);
   printf("\nNow enter the matrix A : \n");


   init_mat(&a,r,x->n);

   for(i=0;i<r;i++)
   for(j=0;j< x->n; j++)
	scanf("%f",&a.x[i][j]);

   printf("\n\nTo test Aß=0, where A is");
   show_mat(&a);


   if(ans=='y')
   {
   fprintf(prtout,"\n\nTo test Aß=0, where A is");
   fshow_mat(&a,prtout);
   }

   printf("\n\n\nEnter the level of significance : ");scanf("%f",&alpha);

   if(ans=='y')fprintf(prtout,"\n\nlevel of significance : %f",alpha);


   xtx=transpose(x);
   xtx=mat_mult(&xtx,x);
   xtx=inverse(&xtx);

   at=transpose(&a);
   b=mat_mult(&xtx,&at);
   b=mat_mult(&a,&b);
   b=inverse(&b);

   at=mat_mult(&xtx,&at);
   at=mat_mult(x,&at);

   b=mat_mult(&at,&b);
   at=transpose(&at);
   b=mat_mult(&b,&at);


   at=mat_mult(&b,y);

   f=norm(&at);
   f/= r;
   f/=var;

   n1=r;
   n2=(x->m - x->n);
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


