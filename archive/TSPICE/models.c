/*MODELS.C*/
#include "global.h"

#include "distributions.h"  /* Deepayan's, contains normal(mean,var) */
                            /* needs extern float crand() function   */
                            /* which may be linked from crand.obj    */



void simulate_ts_data();
void theoretical_models();
void calculate_model_acf(int I, int lag, float sig);
void model_pacf(int I);
void choose_phi_and_theta(int I);

void model_acf(int lag, float *Phi,int p,
			float* Theta,int q,float sig,
			float *G);

extern float minabsroot(int *ndeg, float*coeff); /* gives min (abs) root
			of the roots of the ndeg degree pol given by coeff*/
extern caus_inv(int*n1,float*co1,int*n2,float*co2);


void simulate_by_sitos_routine(int I,int size,float sig);

float model_acf_for_simul(int lag, float *Phi,int p,
			float* Theta,int q,float sig);


float key_i_j(const int i,const int j,float *phi,int p,
   		float *theta,int q,float sigma);

void innovations_arma_simul(float * phi,int p,float * theta,int q,float sigma,
   			float ** innov,int K);

void simulate_arma(float *P,int p,float*T,int q,float sig,
   			int k_many,float *k_armas);





void simulate_by_sitos_routine(int I,int size,float sig)
   {
   float *P,*T;
   int p,q;
   float *k_armas;

   p=tseries[I]->p;
   q=tseries[I]->q;
   P=tseries[I]->phi;
   T=tseries[I]->theta;

   tseries[I]->X.x=(float*)malloc(size*sizeof(float));
   tseries[I]->X.malloc_indicator=1;
   tseries[I]->X.n=size;

   simulate_arma(P,p,T,q,sig,size,tseries[I]->X.x);

   compute_minmax( &(tseries[I]->X));

   return;
   }




float model_acf_for_simul(int lag, float *Phi,int p,
			float* Theta,int q,float sig)
   {                                    /* gamma values returned in G  */
 
   int i,j,k,l,m,n,dim;
   float *P,*T ,*G;
   float **UD,**LD,**A;
   float *Psi,*Rh,**C;
   dim=p+q+4;

   P=(float*)malloc(dim*sizeof(float));
   T=(float*)malloc(dim*sizeof(float));
   G=(float*)malloc(lag*sizeof(float));
   UD=(float **)malloc(dim*sizeof(float *));
   LD=(float **)malloc(dim*sizeof(float *));
   A=(float **)malloc(dim*sizeof(float *));
   C=(float **)malloc(dim*sizeof(float *));
   Psi=(float *)malloc(dim*sizeof(float ));
   Rh=(float *)malloc(dim*sizeof(float ));

   for(i=0;i<dim;i++)
	{ 
	UD[i]=(float *)malloc(dim*sizeof(float));
        LD[i]=(float *)malloc(dim*sizeof(float));
        A[i]=(float *)malloc(dim*sizeof(float));
        C[i]=(float *)malloc(dim*sizeof(float));
        } 
   

   for(i=0;i<p+1;i++) P[i]= -Phi[i];      /*this part a bit dicey in original*/
   for(i=0;i<q+1;i++) T[i]=Theta[i];        /*program,check               */
   n=p+1;
   m=q+1;
   if(lag<0) lag= -1*lag;
   l=lag;
   
   P[0]=T[0]=1;

   if(n==1)
	{
   	for(j=0;j<m;j++)
     		{
		G[j]=T[j];
   		for(i=j+1;i<m;i++)G[j]=G[j]+T[i]*T[i-j];
		G[j]=G[j]*sig;
     		}
   	for(i=m;i<l+1;i++)G[i]=0;
        }

   else
	{
   	if(n>m)for(i=m+1;i<n+1;i++)T[i]=0;
   	if(m>n)for(i=n+1;i<m+1;i++)P[i]=0;

   	for(i=0;i<n+1;i++)
   	for(j=0;j<n+1;j++)
   		{
		UD[i][j]=0;
		LD[i][j]=0;
		}
	

   	for(i=0;i<n+1;i++)
   	for(j=0;j<n-i+1;j++)
		UD[i][j]=UD[i][j]+P[j+i];
	
	
   	for(i=1;i<n+1;i++)
   	for(j=1;j<i+1;j++)
		LD[i][j]=LD[i][j]+P[i-j];

   	for(i=0;i<n+1;i++)
   	for(j=0;j<n+1;j++)
	   	A[i][j]=UD[i][j]+LD[i][j];
		

   	for(i=0;i<n+1;i++)
    		{
		Psi[i]=T[i];
   		for(k=0;k<i;k++)Psi[i]=Psi[i]-Psi[k]*P[i-k];
    		}
  

   	for(j=0;j<n+1;j++)
		{
		Rh[j]=0;
   		for(i=j;i<m+1;i++)Rh[j]=Rh[j]+T[i]*Psi[i-j];
		Rh[j]=Rh[j]*sig;
		}

   	for(i=0;i<n+1;i++)
		{
   		for(j=0;j<n+1;j++)C[i][j]=A[i][j];
		C[i][n+1]=Rh[i];
		}

   	for(i=0;i<n+1;i++)
		{
   		for(j=i+1;j<n+2;j++)C[i][j]=C[i][j]/C[i][i];
		C[i][i]=1;  
   
   		for(k=0;k<i;k++)
		   {
   		   for(j=i+1;j<n+2;j++)C[k][j]=C[k][j]-C[k][i]*C[i][j];
		   C[k][i]=0;
 		   }  


   		for(k=i+1;k<n+1;k++)
		   {
   		   for(j=i+1;j<n+2;j++)C[k][j]=C[k][j]-C[k][i]*C[i][j];
		   C[k][i]=0;
   		   }
		}
 
   	for(i=0;i<n+1;i++)G[i]=C[i][n+1];
   	for(i=n+1;i<l+1;i++)
		{
		G[i]=0;
		for(k=1;k<n+1;k++)G[i]=G[i]-P[k]*G[i-k];
		}

	}



/*   for(i=0;i<dim;i++)
	{ 
	free(UD[i]);
        free(LD[i]);
        free(A[i]);
        free(C[i]);
        } 

   free(P);
   free(T);
   free(G);
   free(UD);
   free(LD);
   free(A);
   free(C);
   free(Psi);
   free(Rh);

*/

return G[lag];
}               /* Model ACF routine ends */












float key_i_j(const int i,const int j,float *phi,int p,
   		float *theta,int q,float sigma)
{
int m,k,r;
float multemp,sum;
m=_max(p,q);

if((i>=1)&&(j>=1)&&(i<=m)&&(j<=m)) return model_acf_for_simul(i-j,phi,p,theta,q,sigma)/(sigma * sigma);
else if((_min(i,j)<= m)&&(m<_max(i,j))&&(_max(i,j) <= 2 * m))
   {  sum=0;
      for(r=1;r<=p;r++) sum+=-phi[r]*model_acf_for_simul(r-abs(i-j),phi,p,theta,q,sigma);
      sum=model_acf_for_simul(i-j,phi,p,theta,q,sigma)-sum;
      sum=sum/(sigma * sigma);
      return sum;
   }
else if(_min(i,j)>m)
   {  sum=0;
      for(r=0;r<=q;r++) {		
                    if((r+abs(i-j))>q) multemp=0;
                    else multemp=theta[r+abs(i-j)];
                    sum=sum+theta[r]*multemp;
                       }
      return sum;
  }
else return(0);
}












/*innovations ******************/
void innovations_arma_simul(float * phi,int p,float * theta,int q,float sigma,
float ** innov,int K)
{
int i,j,k,n;
float sum;
innov[0][0]=key_i_j(1,1,phi,p,theta,q,sigma);
for(n=1;n<=K;n++){
	for(k=0;k<n;k++){
	  sum=0;
   if(k>0){	for(j=0;j<k;j++){
		  sum+=innov[k][k-j]*innov[n][n-j]*innov[j][0];
				}       
           }
                  innov[n][n-k]=(key_i_j(n+1,k+1,phi,p,theta,q,sigma)-sum)/innov[k][0];
			}

       sum=0;
       for(j=0;j<n;j++){
                     sum+=innov[n][n-j]*innov[n][n-j]*innov[j][0]; 
                       }
       innov[n][0]=key_i_j(n+1,n+1,phi,p,theta,q,sigma)-sum;
       		 }

}

/* simulating _max(p,q) arma(p,q); k_armas      */









void simulate_arma(float *P,int p,float*T,int q,float sig,
int k_many,float *k_armas)
{
int i,k,j,m;
float sum,new_normal;
float ** innovations;
float *normal_array;
m=_min(p,k_many);        /* generate only p W's and get p X's first */
if(k==0) return;

switch(p){

case 0:
{
   switch(q){
       case 0:{
         for(i=1;i<=k_many;i++) k_armas[i]=normal(0,sig);
         break;
               }
    default:
       {
        normal_array=(float *)malloc((q+1) * sizeof(float));normal(0,sig);
 	for(i=1;i<=q;i++) normal_array[i]=normal(0,sig);
                     
	for(k=1;k<=k_many;k++)
	{
		new_normal=normal(0,sig);
		sum=new_normal;
		for(i=1;i<=q;i++)sum+=T[i]*normal_array[q-i+1];
		k_armas[k]=sum;

        	for(i=1;i<q;i++) normal_array[i]=normal_array[i+1];
		normal_array[q]=new_normal;
        }
      break;
       }/* Default Case q>0 ends */
   }/* switch q ende */	
break;
}/* Case p=0 ends */

default:
{
innovations=(float **)malloc(p*sizeof(float*));
for(i=0;i<p;i++) innovations[i]=(float *)malloc(sizeof(float) * p);
normal_array=(float *)malloc((q+1)*sizeof(float));

innovations_arma_simul(P,p,T,q,sig,innovations,m-1);
for(i=1;i<=q;i++) normal_array[i]=normal(0,1);

if(k_many<1) return;
k_armas[1]=sqrt(innovations[0][0]) * normal_array[1];
if(k_many==1)return;
	
for(k=2;k<=m;k++){
  	sum=0;  
   	for(j=1;j<k;j++){
   sum+=innovations[k-1][j]*sqrt(innovations[k-1-j][k-j])*normal_array[k-j];
                         }
 		 k_armas[k]=sum+sqrt(innovations[k-1][0])*normal_array[k];
                 }

/* Phase II  */
if(k_many>m) {

 	for(i=q;i>=1;i--) normal_array[i]=sig*normal_array[i];
                         /* this part is a bit tricky.Deepayan suggested
                            so that the two epsilon serieses are same */

	for(k=m+1;k<=k_many;k++)
	{
		new_normal=normal(0,sig);
		sum=new_normal;
		for(i=1;i<=p;i++) sum+=P[i]*k_armas[k-i];
		for(i=1;i<=q;i++) sum+=T[i]*normal_array[q-i+1];
		k_armas[k]=sum;

        	for(i=1;i<q;i++) normal_array[i]=normal_array[i+1];
		normal_array[q]=new_normal;
	}
}/*if ends */

}/* default case (p>0) ends*/
}/* switch ends */

}/* arma_simulation ends*/











void simulate_ts_data()
   {
   int I,p,q,response,size;
   float sig;
   char*string=malloc(255*sizeof(char));


   response=pop_message2("Work with existing model ?",
                        "No","Yes");


   if(response==0)
   	{
   	if(ts_in_use>maxtsdata-2)
	  {
	  pop_message("Sorry, limit exceeded, contact maintenance personnel",2);
	  return;
	  }

      	tseries[ts_in_use]=(TSDATA*)malloc(sizeof(TSDATA));
      	I=ts_in_use;
	initialise_newdataset(I);
      	ts_in_use++;
 
      	tseries[I]->p=1;
     	tseries[I]->q=1;
     	say_prompt("Enter value of p ");wscanw(prompt,"%d",&p);
     	say_prompt("Enter value of q ");wscanw(prompt,"%d",&q);
     	say_prompt("");

     	tseries[I]->p=p;
     	tseries[I]->q=q;

     	tseries[I]->phi=(float*)malloc((p+1)*sizeof(float));tseries[I]->iphi=1;
     	tseries[I]->theta=(float*)malloc((q+1)*sizeof(float));tseries[I]->itheta=1;

     	tseries[I]->phi[0]=1;
     	tseries[I]->theta[0]=1;

  	choose_phi_and_theta(I);

     	say_prompt("Give a name for this data set");
     	sprintf(string," S %d ARMA(%d,%d)",I,p,q);

     	line_editor(prompt,0,29,string,20,200);
     	tseries[I]->X.name=(char*)malloc((2+strlen(string))*sizeof(char));
     	strcpy(tseries[I]->X.name,string);


	say_prompt("No of observations to be simulated");
     	sprintf(string,"200");
     	line_editor(prompt,0,35,string,20,200);
	sscanf(string,"%d",&size);

	say_prompt("sigma_sq");
     	sprintf(string,"1");
     	line_editor(prompt,0,8,string,20,200);
	sscanf(string,"%f",&sig);
     	tseries[I]->sigsq=sig;

      	say_prompt("");
	simulate_by_sitos_routine(I,size,sig);

      	}                         /* end of new data set case */

   else  /* if response==1 */

	{


	I=choose_data_set();
	if(I==-1){free(string);return;}


   	if(tseries[I]->X.malloc_indicator==1)
   		{
   		pop_message("Data already exists here !",1);
   		free(string);
   		return;
   		}

   if(tseries[I]->itheta==1&&tseries[I]->iphi==1)
   	pop_message("phi,theta vectors already chosen.",1);

   else
	{
      	if(tseries[I]->iphi!=1)
         	{
     	   	p=1;
         	say_prompt("Enter value of p ");
   		wscanw(prompt,"%d",&p);
         	tseries[I]->p=p;
         	tseries[I]->phi=(float*)malloc((p+1)*sizeof(float));
   		tseries[I]->iphi=1;
     		tseries[I]->phi[0]=1;
         	}
      	if(tseries[I]->itheta!=1)
     	   	{
         	q=1;
     	   	say_prompt("Enter value of q ");
   		wscanw(prompt,"%d",&q);
         	tseries[I]->q=q;
        	tseries[I]->theta=(float*)malloc((q+1)*sizeof(float));
		tseries[I]->itheta=1;
     		tseries[I]->theta[0]=1;
	      	}
     	say_prompt("");
     	choose_phi_and_theta(I);
	}


	size=200;
	say_prompt("Size of data set ? [200]");wscanw(prompt,"%d",&size);
	sig=1;
	say_prompt("Enter sigma_sq[1]");wscanw(prompt,"%f",&sig);
	say_prompt("");
	tseries[I]->sigsq=sig;
	simulate_by_sitos_routine(I,size,sig);


      	}/* end of existing  data set case */


   free(string);
   pop_message("Simulation Completed",1);
   return;
   }


void theoretical_models()
   {
   int I,p,q,response,lag;
   float sig;
   char*string=malloc(255*sizeof(char));


   response=pop_message2("Work with existing data set (possibly simulated) ?",
                        "No","Yes");


   if(response==0)
   	{
   	
   	if(ts_in_use>maxtsdata-2)
	  {
	  pop_message("Sorry, limit exceeded, contact maintenance personnel",2);
	  return;
	  }

      	tseries[ts_in_use]=(TSDATA*)malloc(sizeof(TSDATA));
      	I=ts_in_use;
	initialise_newdataset(I);
      	ts_in_use++;
 
      	tseries[I]->p=1;
     	tseries[I]->q=1;
     	say_prompt("Enter value of p ");wscanw(prompt,"%d",&p);
     	say_prompt("Enter value of q ");wscanw(prompt,"%d",&q);
     	say_prompt("");

     	tseries[I]->p=p;
     	tseries[I]->q=q;

     	tseries[I]->phi=(float*)malloc((p+1)*sizeof(float));tseries[I]->iphi=1;
     	tseries[I]->theta=(float*)malloc((q+1)*sizeof(float));tseries[I]->itheta=1;

     	tseries[I]->phi[0]=1;
     	tseries[I]->theta[0]=1;

  	choose_phi_and_theta(I);

     	say_prompt("Give a name for this data set");
     	sprintf(string," M %d ARMA(%d,%d)",I,p,q);

     	line_editor(prompt,0,29,string,20,200);
     	tseries[I]->X.name=(char*)malloc((2+strlen(string))*sizeof(char));
     	strcpy(tseries[I]->X.name,string);

	say_prompt("_maximum lag");
     	sprintf(string,"30");
     	line_editor(prompt,0,11,string,20,200);
	sscanf(string,"%d",&lag);

	say_prompt("sigma_sq");
     	sprintf(string,"1");
     	line_editor(prompt,0,8,string,20,200);
	sscanf(string,"%f",&sig);
	tseries[I]->sigsq=sig;

      	say_prompt("");
	calculate_model_acf(I,lag,sig);

      	}                         /* end of new data set case */

   else  /* if response==1 */

	{


	I=choose_data_set();
	if(I==-1){free(string);return;}

   	if(tseries[I]->itheta==1&&tseries[I]->iphi==1)
   	   pop_message("phi,theta vectors already chosen.",1);

      	else
	   { 
	   if(tseries[I]->iphi!=1)
         	{
     	   	p=1;
         	say_prompt("Enter value of p ");
   		wscanw(prompt,"%d",&p);
         	tseries[I]->p=p;
         	tseries[I]->phi=(float*)malloc((p+1)*sizeof(float));
   		tseries[I]->iphi=1;
     		tseries[I]->phi[0]=1;
         	}
      	   if(tseries[I]->itheta!=1)
     	   	{
         	q=1;
     	   	say_prompt("Enter value of q ");
   		wscanw(prompt,"%d",&q);
         	tseries[I]->q=q;
        	tseries[I]->theta=(float*)malloc((q+1)*sizeof(float));
		tseries[I]->itheta=1;
     		tseries[I]->theta[0]=1;
	      	}
     	    say_prompt("");


     	    choose_phi_and_theta(I);
	    }








	if(tseries[I]->gamma.malloc_indicator==1)
	   {
   	   pop_message("model moments already calculated, displaying...",1);
	   
   	   if(0==pop_message2("Plot gamma values ?","Yes","No"))
	     {
   	     say_prompt("plotting autocovariance, wait...");
   	     plot_columndiagram( &(tseries[I]->gamma) );
	     }

   	   if(1==pop_message2("List gamma values ?","No","Yes"))
   	     {
	     if(1==pop_message2("covariances or correlations ?","cov","corr"))
		{
   	  	say_prompt("model autocorrelations");
   	  	look_at_data( &(tseries[I]->rho) );
   	  	say_prompt("");
		}
	     else
		{
   	  	say_prompt("model autocovariances");
   	  	look_at_data( &(tseries[I]->gamma) );
   	  	say_prompt("");
		}
   	     }





   	   if(0==pop_message2("Plot pacf values ?","Yes","No"))
	     {
   	     say_prompt("plotting model pacf, wait...");
   	     plot_columndiagram( &(tseries[I]->pacf) );
	     }


   	   if(1==pop_message2("List pacf values ?","No","Yes"))
   	  	{
   	  	say_prompt("model pacf");
   	  	look_at_data( &(tseries[I]->pacf) );
   	  	say_prompt("");
   	  	}
	   
	   
	   }


   	else
	    {
	    lag=30;
	    say_prompt("maximum lag[30]");wscanw(prompt,"%d",&lag);
	    sig=1;
	    say_prompt("Enter sigma_sq[1]");wscanw(prompt,"%f",&sig);
	    say_prompt("");
	    tseries[I]->sigsq=sig;
	    calculate_model_acf(I,lag,sig);

   	    }


      	}/* end of existing  data set case */


   free(string);
   return;
   }








void calculate_model_acf(int I, int lag, float sig)
   {
   int len,i;
   float l,lo,hi,gam;

   if(tseries[I]->gamma.malloc_indicator==1)
      {
      pop_message("autocovariance already calculated",1);
      return;
      }

   tseries[I]->gamma.malloc_indicator=1;
   tseries[I]->gamma.n=lag+1;
   tseries[I]->gamma.x=(float*)malloc((lag+2)*sizeof(float));

   tseries[I]->rho.malloc_indicator=1;
   tseries[I]->rho.n=lag+1;
   tseries[I]->rho.x=(float*)malloc((lag+2)*sizeof(float));

   len=strlen(tseries[I]->X.name);
   tseries[I]->gamma.name=(char*)malloc((len+13)*sizeof(char));
   sprintf(tseries[I]->gamma.name,"Autocov(%s)",tseries[I]->X.name);

   tseries[I]->rho.name=(char*)malloc((len+13)*sizeof(char));
   sprintf(tseries[I]->rho.name,"Autocorr(%s)",tseries[I]->X.name);


   model_acf(lag,  tseries[I]->phi,   tseries[I]->p, 
                   tseries[I]->theta, tseries[I]->q, sig,
                   tseries[I]->gamma.x );


   gam=tseries[I]->gamma.x[0];
   for(i=0;i<lag+1;i++)tseries[I]->rho.x[i]=tseries[I]->gamma.x[i]/gam;

   compute_minmax(&(tseries[I]->gamma) );
   compute_minmax(&(tseries[I]->rho) );

   lo=fabs(tseries[I]->gamma.grafmax);
   hi=fabs(tseries[I]->gamma.grafmin);
   l=_max(lo,hi);
   tseries[I]->gamma.grafmin= -l;
   tseries[I]->gamma.grafmax=l;

   tseries[I]->rho.grafmin= -l/gam;
   tseries[I]->rho.grafmax=l/gam;

   if(0==pop_message2("Plot gamma values ?","Yes","No"))
	{
   	say_prompt("plotting autocovariance, wait...");
   	plot_columndiagram( &(tseries[I]->gamma) );
	}

   if(1==pop_message2("List gamma values ?","No","Yes"))
   	{
	if(1==pop_message2("covariances or correlations ?","cov","corr"))
		{
   	  	say_prompt("model autocorrelations");
   	  	look_at_data( &(tseries[I]->rho) );
   	  	say_prompt("");
		}
	else
		{
   	  	say_prompt("model autocovariances");
   	  	look_at_data( &(tseries[I]->gamma) );
   	  	say_prompt("");
		}
   	}



   model_pacf(I);

   compute_minmax(&(tseries[I]->pacf) );

   lo=fabs(tseries[I]->pacf.grafmax);
   hi=fabs(tseries[I]->pacf.grafmin);
   l=_max(lo,hi);
   tseries[I]->pacf.grafmin= -l;
   tseries[I]->pacf.grafmax=l;

   if(0==pop_message2("Plot pacf values ?","Yes","No"))
	{
   	say_prompt("plotting model pacf, wait...");
   	plot_columndiagram( &(tseries[I]->pacf) );
	}


   if(1==pop_message2("List pacf values ?","No","Yes"))
   	  {
   	  say_prompt("model pacf");
   	  look_at_data( &(tseries[I]->pacf) );
   	  say_prompt("");
   	  }

   return;

   }










                                    
void model_pacf(int I)
   {
   int n=tseries[I]->gamma.n;
   float *gamma;
   float *pacf;
   char*s=malloc(80*sizeof(char));   

   if(tseries[I]->gamma.malloc_indicator==0)
   	{
   	pop_message("Improper operation attempted",1);
   	return;
   	}


   if(tseries[I]->pacf.malloc_indicator==1)
   	{
   	pop_message("model partial autocorrelation already calculated",1);
   	return;
   	}


   tseries[I]->pacf.name=(char*)malloc((15+strlen(tseries[I]->X.name))*sizeof(char));
   sprintf(s,"_PACF(%s)",tseries[I]->X.name);
   strcpy(tseries[I]->pacf.name,s);



   tseries[I]->pacf.malloc_indicator=1;
   tseries[I]->pacf.n=n;
   tseries[I]->pacf.x=(float*)malloc(n*sizeof(float));  

   gamma=tseries[I]->gamma.x;
   pacf=tseries[I]->pacf.x;


   say_prompt("Calculating model pacf...");
   pacf_by_durbinlevinson(gamma, pacf, n);
   say_prompt("");

   free(s);
   return;
   }







void choose_phi_and_theta(int I)
   {
   int i,k,p,q,m,causal,invertible,isstat;
   float*tem;
   char**s;

   p=tseries[I]->p;
   q=tseries[I]->q;
   m=_max(p,q);

   if(m==0)
	{
	pop_message("White Noise series");
	return;
	}

   s=(char**)malloc((m+1)*sizeof(char*));
   for(k=0;k<m+1;k++)s[k]=(char*)malloc(50*sizeof(char));
   tem=(float*)malloc((p+1)*sizeof(float));


   causal=0;
   invertible=0;


while(causal==0)
   {

   invertible=0;
   if(p>0)
	{
   	for(k=0;k<p+1;k++)sprintf(s[k],"_phi(%d)",k);
   	say_prompt("Choose PHI values, phi(0) should be 1 ");

	while(causal==0)
	   {
   	   choose_vector(s,tseries[I]->phi,p+1);
	   tem[0]=1;
	   for(i=1;i<p+1;i++)tem[i]= -tseries[I]->phi[i];

	   if(minabsroot(&p,tem)<=1 && 
		0==pop_message2("The Polynomial has roots in the unit disc",
		"Continue","Re-choose"))causal=1;
	   else causal=1;
	   }

   	say_prompt("");

	}

   if(q>0)
	{
   	for(k=0;k<q+1;k++)sprintf(s[k],"_theta(%d)",k);
   	say_prompt("Choose THETA values, theta(0) should be 1 ");

	while(invertible==0)
	   {
   	   choose_vector(s,tseries[I]->theta,q+1);
	   if(minabsroot(&q,tseries[I]->theta)<=1 && 
		0==pop_message2("The Polynomial has roots in the unit disc",
		"Continue","Re-choose"))invertible=1;
	   else invertible=1;
	   }

   	say_prompt("");

	}


   isstat=caus_inv(&p,tem,&q,tseries[I]->theta);

 if(isstat==3)
   pop_message("Model causal and invertible, proceeding...",1);
 else
   switch(isstat)
   	{
   	case 0: pop_message("Model non-causal,non-invertible. Choose again",1);
   		causal=0;
   		break;

   	case 1: causal=pop_message2("The model is causal,but non-invertible",
   				"Choose again","Proceed");
   		break;

   	case 2: pop_message("Model non-causal, invertible. Choose again",2);
   		causal=0;
   		break;
   	}



   }


   say_prompt("");

   for(k=0;k<m+1;k++)free(s[k]);
   free(s);
   free(tem);
   return;
   }









void model_acf(int lag, float *Phi,int p,
			float* Theta,int q,float sig,
			float *G)
   {                                    /* gamma values returned in G  */
 
   int i,j,k,l,m,n,dim;
   float *P,*T;
   float **UD,**LD,**A;
   float *Psi,*Rh,**C;
   dim=p+q+4;

   P=(float*)malloc(dim*sizeof(float));
   T=(float*)malloc(dim*sizeof(float));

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
   

   P[0]=Phi[0];
   for(i=1;i<p+1;i++) P[i]= -Phi[i];         /*this part a bit dicey in original*/
   for(i=0;i<q+1;i++) T[i]=Theta[i];        /*program,check               */
   n=p+1;
   m=q+1;
   if(lag<0) lag= -lag;
   l=lag;

   if(P[0]!=1||T[0]!=1)
	{
	say_prompt("first component of theta or phi apparently different from 1");
	pop_message("first components of phi,theta forced to 1",1);
	say_prompt("");
	}

   P[0]=T[0]=1;

   if(n==1)
	{
   	for(j=0;j<m;j++)
     		{
		G[j]=T[j];
   		for(i=j+1;i<m;i++)G[j]=G[j]+T[i]*T[i-j];
		G[j]=G[j]*sig;
     		}
   	for(i=m;i<l+1;i++)G[i]=0;
        }

   else
	{
   	if(n>m)for(i=m+1;i<n+1;i++)T[i]=0;
   	if(m>n)for(i=n+1;i<m+1;i++)P[i]=0;

   	for(i=0;i<n+1;i++)
   	for(j=0;j<n+1;j++)
   		{
		UD[i][j]=0;
		LD[i][j]=0;
		}
	

   	for(i=0;i<n+1;i++)
   	for(j=0;j<n-i+1;j++)
		UD[i][j]=UD[i][j]+P[j+i];
	
	
   	for(i=1;i<n+1;i++)
   	for(j=1;j<i+1;j++)
		LD[i][j]=LD[i][j]+P[i-j];

   	for(i=0;i<n+1;i++)
   	for(j=0;j<n+1;j++)
	   	A[i][j]=UD[i][j]+LD[i][j];
		

   	for(i=0;i<n+1;i++)
    		{
		Psi[i]=T[i];
   		for(k=0;k<i;k++)Psi[i]=Psi[i]-Psi[k]*P[i-k];
    		}
  

   	for(j=0;j<n+1;j++)
		{
		Rh[j]=0;
   		for(i=j;i<m+1;i++)Rh[j]=Rh[j]+T[i]*Psi[i-j];
		Rh[j]=Rh[j]*sig;
		}

   	for(i=0;i<n+1;i++)
		{
   		for(j=0;j<n+1;j++)C[i][j]=A[i][j];
		C[i][n+1]=Rh[i];
		}

   	for(i=0;i<n+1;i++)
		{
   		for(j=i+1;j<n+2;j++)C[i][j]=C[i][j]/C[i][i];
		C[i][i]=1;  
   
   		for(k=0;k<i;k++)
		   {
   		   for(j=i+1;j<n+2;j++)C[k][j]=C[k][j]-C[k][i]*C[i][j];
		   C[k][i]=0;
 		   }  


   		for(k=i+1;k<n+1;k++)
		   {
   		   for(j=i+1;j<n+2;j++)C[k][j]=C[k][j]-C[k][i]*C[i][j];
		   C[k][i]=0;
   		   }
		}
 
   	for(i=0;i<n+1;i++)G[i]=C[i][n+1];
   	for(i=n+1;i<l+1;i++)
		{
		G[i]=0;
		for(k=1;k<n+1;k++)G[i]=G[i]-P[k]*G[i-k];
		}

	}





   for(i=0;i<=dim;i++)
	{ 
	free(UD[i]);
        free(LD[i]);
        free(A[i]);
        free(C[i]);
        } 


   free(P);
   free(T);

   free(UD);
   free(LD);
   free(A);
   free(C);
   free(Psi);
   free(Rh);




return;
}

