/*MLE.C*/
#include "global.h"

/* we need to keep local variables which will be treated as global
   only in the following portion of code . hope this will work     */



int n,p,q,m;
float **innov_theta,*dat,*innov_val,*error_theta,*error_phi,**kappa,*gamma;
float *theta,*phi;
float *PP,*TT;
float **UD,**LD,**A;
float *Psi,*Rh,**C;
float sigss;

void initialise_mle(int I);
void deinitialise_mle(int I);
float max_error(float *error1, int n1, float *error2,int n2);
void create_kappa();
void mle_model_acf();
void calculate_mle();
float small_l();
void mle_estimation(int I);



void initialise_mle(int I) 
   {

   int i,dim;

   innov_theta=(float**)malloc((n+1)*sizeof(float*));
   for(i=0;i<n+1;i++)innov_theta[i]=(float*)malloc((i+2)*sizeof(float));

   dim=p+q+4;
   dat=(float*)malloc((n+1)*sizeof(float));
   for(i=1;i<n+1;i++)dat[i]=tseries[I]->X.x[i-1];
   innov_val=(float*)malloc((n+1)*sizeof(float));innov_val[1]=dat[1];

   error_theta=(float*)malloc((q+1)*sizeof(float));error_theta[0]=0;
   error_phi=(float*)malloc((p+1)*sizeof(float));error_phi[0]=0;

   kappa=(float**)malloc((n+4)*sizeof(float*));
   for(i=0;i<n+4;i++)kappa[i]=(float*)malloc((n+4)*sizeof(float));

   gamma=(float*)malloc(m*sizeof(float));


   PP=(float*)malloc(dim*sizeof(float));
   TT=(float*)malloc(dim*sizeof(float));

   UD=(float **)malloc(dim*sizeof(float *));
   LD=(float **)malloc(dim*sizeof(float *));
   A=(float **)malloc(dim*sizeof(float *));
   C=(float **)malloc(dim*sizeof(float *));
   Psi=(float *)malloc(dim*sizeof(float ));
   Rh=(float *)malloc(dim*sizeof(float ));

   for(i=0;i<=dim;i++)
	{ 
	UD[i]=(float *)malloc(dim*sizeof(float));
        LD[i]=(float *)malloc(dim*sizeof(float));
        A[i]=(float *)malloc(dim*sizeof(float));
        C[i]=(float *)malloc(dim*sizeof(float));
        } 
   
   return;
   }








void deinitialise_mle(int I)
   {
   int i,dim;

   for(i=0;i<n+1;i++)free(innov_theta[i]);
   free(innov_theta);

   dim=p+q+4;
   free(dat);
   free(innov_val);

   free(error_theta);
   free(error_phi);

   for(i=0;i<n+2;i++)free(kappa[i]);
   free(kappa);

   free(gamma);


   PP=(float*)malloc(dim*sizeof(float));
   TT=(float*)malloc(dim*sizeof(float));

   for(i=0;i<=dim;i++)
	{ 
	free(UD[i]);
        free(LD[i]);
        free(A[i]);
        free(C[i]);
        } 

   free(UD);
   free(LD);
   free(A);
   free(C);
   free(Psi);
   free(Rh);

   
   return;
   }








void mle_estimation(int I)
   {
   int i;

   if(tseries[I]->iphihat!=1||tseries[I]->ithetahat!=1)
   	{pop_message("Compute preliminary estimates first",1);return;}

   n=tseries[I]->X.n;
   p=tseries[I]->p_hat;theta=tseries[I]->theta_hat;
   q=tseries[I]->q_hat;phi=tseries[I]->phi_hat;
   m=_max(p,q);

   initialise_mle(I);

   if(p=0)p=1;
   if(q=0)q=1;

   if(tseries[I]->mle_indic==1)
   	{
   	pop_message(" already computed",1);
   	display_phi_theta_sig(phi,p,theta,q,tseries[I]->sigsq_hat);
   	return;
   	}

   calculate_mle();

   tseries[I]->mle_indic=1;
   tseries[I]->sigsq_hat=sigss;
   display_phi_theta_sig(phi,p,theta,q,sigss);

   deinitialise_mle(I);
   return;
   }
















float small_l()
   {
   float tem,l;
   int i,k,j;

   mle_model_acf();
   create_kappa();
   innovations(kappa, innov_theta, n);


/* NB:innov_val[0]=1 already */

   for(j=1;j<m;j++)
   	{
   	tem=0;
   	for(k=1;k<j+1;k++)tem+=innov_theta[j][k]*innov_val[j+1-k];
   	innov_val[j+1]=dat[j+1]-tem;
   	}

   for(j=m;j<n;j++)
   	{
   	tem=0;
   	for(k=1;k<p+1;k++)tem+=phi[k]*dat[j+1-k];
   	for(k=1;k<q+1;k++)tem+=innov_theta[j][k]*innov_val[j+1-k];
   	innov_val[j+1]=dat[j+1]-tem;
   	}

   tem=0;
   l=0;

   for(j=1;j<n+1;j++)
   	{
   	tem+=(innov_val[j]*innov_val[j])/innov_theta[j-1][0];
   	l+=log(innov_theta[j-1][0]);
   	}

   sigss=tem/n;
   l/=n;
   l+=log(tem)-log(n);
   return l;
   }






float max_error(float*error1,int n1,float*error2, int n2)
   {
   float e;
   int i;
   e=0;
   for(i=0;i<n1;i++)if(fabs(error1[i])>e)e=fabs(error1[i]);
   for(i=0;i<n2;i++)if(fabs(error2[i])>e)e=fabs(error2[i]);
   return e;
   }






void calculate_mle()
   {
   float tem,l1,l2,l3,dl,ddl,dl1,dl2;
   float delta=0.01;
   float error_limit=0.0001;
   int i,count;


   for(i=1;i<p+1;i++)error_phi[i]=1;error_phi[0]=0;
   for(i=1;i<q+1;i++)error_theta[i]=1;error_theta[0]=0;

   count=0;
   while(count<50&&max_error(error_phi,p+1,error_theta,q+1)>error_limit)
   	{
   	count++;
   	for(i=1;i<p+1;i++)
   	   {
	   say_prompt("");
   	   tem=phi[i];
   	   l2=small_l();
   	   phi[i]=tem-delta;l1=small_l();
   	   phi[i]=tem+delta;l3=small_l();
   	   dl=(l3-l1)/(2*delta);
   	   dl1=(l2-l1)/delta;
   	   dl2=(l3-l2)/delta;
   	   ddl=(dl2-dl1)/delta;
   	   phi[i]=tem-dl/ddl;
   	   error_phi[i]=phi[i]-tem;
	   say_prompt("phi");
   	   }

   	for(i=1;i<q+1;i++)
   	   {
	   say_prompt("");
   	   tem=theta[i];
   	   l2=small_l();
   	   theta[i]=tem-delta;l1=small_l();
   	   theta[i]=tem+delta;l3=small_l();
   	   dl=(l3-l1)/(2*delta);
   	   dl1=(l2-l1)/delta;
   	   dl2=(l3-l2)/delta;
   	   ddl=(dl2-dl1)/delta;
   	   theta[i]=tem-dl/ddl;
   	   error_theta[i]=theta[i]-tem;
	   say_prompt("theta");
   	   }


   	}  /* while-loop ends */

   small_l();

   return;
   }







void mle_model_acf()
   {                                    /* gamma values returned in G  */
 

   int i,j,k,l,mm,nn,dim;
   float sig=1;
   int lag=m;
   float *G=gamma;

   dim=p+q+4;
   PP[0]=phi[0];
   for(i=1;i<p+1;i++) PP[i]= -phi[i];     /*this part a bit dicey in original*/
   for(i=0;i<q+1;i++) TT[i]=theta[i];     /*program,check                    */
   nn=p+1;
   mm=q+1;
   if(lag<0) lag= -lag;
   l=lag;

   if(PP[0]!=1||TT[0]!=1)
	{
	say_prompt("first component of theta or phi apparently different from 1");
	pop_message("first components of phi,theta forced to 1",1);
	say_prompt("");
	}

   PP[0]=TT[0]=1;

   if(nn==1)
	{
   	for(j=0;j<mm;j++)
     		{
		G[j]=TT[j];
   		for(i=j+1;i<mm;i++)G[j]=G[j]+TT[i]*TT[i-j];
		G[j]=G[j]*sig;
     		}
   	for(i=mm;i<l+1;i++)G[i]=0;
        }

   else
	{
   	if(nn>mm)for(i=mm+1;i<nn+1;i++)TT[i]=0;
   	if(mm>nn)for(i=nn+1;i<mm+1;i++)PP[i]=0;

   	for(i=0;i<nn+1;i++)
   	for(j=0;j<nn+1;j++)
   		{
		UD[i][j]=0;
		LD[i][j]=0;
		}
	

   	for(i=0;i<nn+1;i++)
   	for(j=0;j<nn-i+1;j++)
		UD[i][j]=UD[i][j]+PP[j+i];
	
	
   	for(i=1;i<nn+1;i++)
   	for(j=1;j<i+1;j++)
		LD[i][j]=LD[i][j]+PP[i-j];

   	for(i=0;i<nn+1;i++)
   	for(j=0;j<nn+1;j++)
	   	A[i][j]=UD[i][j]+LD[i][j];
		

   	for(i=0;i<nn+1;i++)
    		{
		Psi[i]=TT[i];
   		for(k=0;k<i;k++)Psi[i]=Psi[i]-Psi[k]*PP[i-k];
    		}
  

   	for(j=0;j<nn+1;j++)
		{
		Rh[j]=0;
   		for(i=j;i<mm+1;i++)Rh[j]=Rh[j]+TT[i]*Psi[i-j];
		Rh[j]=Rh[j]*sig;
		}

   	for(i=0;i<nn+1;i++)
		{
   		for(j=0;j<nn+1;j++)C[i][j]=A[i][j];
		C[i][nn+1]=Rh[i];
		}

   	for(i=0;i<nn+1;i++)
		{
   		for(j=i+1;j<nn+2;j++)C[i][j]=C[i][j]/C[i][i];
		C[i][i]=1;  
   
   		for(k=0;k<i;k++)
		   {
   		   for(j=i+1;j<nn+2;j++)C[k][j]=C[k][j]-C[k][i]*C[i][j];
		   C[k][i]=0;
 		   }  


   		for(k=i+1;k<nn+1;k++)
		   {
   		   for(j=i+1;j<nn+2;j++)C[k][j]=C[k][j]-C[k][i]*C[i][j];
		   C[k][i]=0;
   		   }
		}
 
   	for(i=0;i<nn+1;i++)G[i]=C[i][nn+1];
   	for(i=nn+1;i<l+1;i++)
		{
		G[i]=0;
		for(k=1;k<nn+1;k++)G[i]=G[i]-PP[k]*G[i-k];
		}

	}

return;
}







void create_kappa()
   {
   int i,j,k;
   int lo,hi,ab;

   for(i=1;i<n+2;i++)
   for(j=1;j<n+2;j++)
   	{
   	kappa[i][j]=0;
   	lo=_min(i,j);
   	hi=_max(i,j);
   	ab=abs(i-j);

   	if(hi<=m)kappa[i][j]=gamma[ab];
   	else if(lo<=m&&m<hi&&hi<=2*m)
   	   {
   	   kappa[i][j]=gamma[ab];
   	   for(k=1;k<p+1;k++)kappa[i][j]-=phi[k]*gamma[abs( k-ab )];
   	   }
   	else if(lo>m)
   	   {
   	   kappa[i][j]=0;
   	   for(k=0;k<q+1;k++)
   	     if(abs(k+ab)<q+1)kappa[i][j]+=theta[k]*theta[abs(k+ab)];
   	   }

   	}

   return;
   }
