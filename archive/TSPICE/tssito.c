/*TSSITO.C*/
#include "global.h"




void preliminary_estimation(int I)
   {
 
   int n,m,i,j,k,s,l,gmax;
   float g,sig;
   int n13;      /* cube rt of data size*/
 
   float *Te,**A,*T,*V;
   float *Rh,**C,*P;

   float**kappa,**theta;

   if(tseries[I]->gamma_hat.malloc_indicator!=1)
   	{
   	pop_message("Estimate covariances first",1);
   	return;
   	}
 
   if(tseries[I]->iphihat==1||tseries[I]->ithetahat==1)
   	{
   	pop_message("Preliminary estimation already done",1);
   	return;
   	}


   say_prompt("Enter estimate of p ");
   wscanw(prompt,"%d",&tseries[I]->p_hat);
 
   say_prompt("Enter estimate of q ");
   wscanw(prompt,"%d",&tseries[I]->q_hat);
 
   say_prompt("");

   n=tseries[I]->p_hat;
   m=tseries[I]->q_hat;
   s=tseries[I]->X.n;
   gmax=tseries[I]->gamma_hat.n-2;

   i=_max(n,1);
   tseries[I]->phi_hat=(float*)malloc(i*sizeof(float));
   tseries[I]->phi_hat[0]=1;

   i=_max(m,1);
   tseries[I]->theta_hat=(float*)malloc(i*sizeof(float));
   tseries[I]->theta_hat[0]=1;

   n13=(int)pow(s,.333333);
   n13=_max(m+n,n13);

   theta=(float**)malloc((n13+2)*sizeof(float*));
    for(i=0;i<(n13+2);i++)theta[i]=(float*)malloc((i+1)*sizeof(float));

   kappa=(float**)malloc( gmax *sizeof(float*));
   for(i=0;i<gmax;i++)kappa[i]=(float*)malloc(gmax*sizeof(float));

   for(i=0;i<gmax;i++)
   for(j=0;j<gmax;j++)
   	kappa[i][j]=tseries[I]->gamma_hat.x[(int)(abs(i-j))];

   innovations(kappa,theta,n13+1);

   Te=(float*)malloc((m+n)*sizeof(float));
   for(i=1;i<m+n+1;i++)Te[i]=theta[n13][i];

   g=tseries[I]->gamma_hat.x[0];


   A=(float**)malloc((n+1)*sizeof(float*));
   for(i=0;i<(n+1);i++)A[i]=(float*)malloc((n+1)*sizeof(float));

   T=(float*)malloc((m+1)*sizeof(float));
   V=(float*)malloc((n+1)*sizeof(float));

   Rh=(float*)malloc((n+1)*sizeof(float));
   P=(float*)malloc((n+1)*sizeof(float));

   C=(float**)malloc((n+1)*sizeof(float*));
   for(i=0;i<(n+1);i++)C[i]=(float*)malloc((n+2)*sizeof(float));

   for(i=0;i<n;i++)
   for(j=0;j<n;j++)
   	{
	k=abs(i-j);
	if(i<=j && m-k>0)A[i][j]=A[i][j]+Te[m-k];
	if(i<=j && m-k<=0)A[i][j]=0;
	if(i>j)	A[i][j]=A[i][j]+Te[m+k];
      	}
		
   for(j=1;j<n+1;j++)
       {
	Rh[j]=0;
	{  
	Rh[j]=Rh[j]+Te[m+i];
	}
       }

   for(i=0;i<n;i++){
   for(j=0;j<n;j++){
 		    C[i][j]=A[i][j];
		   }
		    C[i][n]=Rh[i];
		   }

   for(i=0;i<n;i++)
	{
   for(j=i+1;j<n+1;j++){
		      C[i][j]=C[i][j]/C[i][i];
		       }
			C[i][i]=1;  
   for(k=0;k<i;k++)
	{
   for(j=i+1;j<n+1;j++){
		    C[k][j]=C[k][j]-C[k][i]*C[i][j];
		       }
		    C[k][i]=0;
 	}  
   for(k=i+1;k<n;k++)
	{
   for(j=i+1;j<n+1;j++){
		    C[k][j]=C[k][j]-C[k][i]*C[i][j];
	               }
		    C[k][i]=0;
   	}
	}
 
   for(i=0;i<n;i++){
		     P[i]=C[i][n];
		     tseries[I]->phi_hat[i+1]=P[i];
/*		     printf("\nP[%d]=%f",i+1,P[i]);  */
		   }

   for(j=1;j<m+1;j++)
		{
		if(j>n){
			for(i=1;i<n+1;i++)
			{
		         T[j]=Te[j]-P[i]*Te[j-i];
			}
		       }
		else{
			for(i=1;i<j+1;i++)
			{
		         T[j]=Te[j]-P[i]*Te[j-i];
			}
		    }
		 tseries[I]->theta_hat[j]=T[j];
/*		 printf("\nT[%d]=%f",j,T[j]);   */
		}
   for(i=1;i<m+1;i++)
		{
		V[0]=g;
		for(j=0;j<i;j++)
			{
			V[i]=g-Te[i-j]*Te[i-j]*V[j];
			}
		}
	sig=V[m];
	tseries[I]->sigsq_hat=sig;

/*	printf("\nsig=%f",sig);*/


display_phi_theta_sig(tseries[I]->phi_hat,tseries[I]->p_hat,
		      tseries[I]->theta_hat,tseries[I]->q_hat,
		      tseries[I]->sigsq_hat);

  tseries[I]->iphihat=1;
  tseries[I]->ithetahat=1;

  return;

  }

