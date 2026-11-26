

/*

Pattern Recognition Assignment 2

Deepayan Sarkar
Roll CM2

Function of the program: perform classification based on 
                         Gaussian kernel density estimates

Command line input:

-t TrainingDatasetFile 
-c ClassifyThese
-noprior : to override prior estimated/given and use 1/J prior for each class


*/



#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>


/*---global variables : for classification, hence to be used frequently----*/
float **h,*f;
float **sigma,*pi,**mu;
int n,J,p,initiated,priorflag;
/*---n=size of training data, J=no of classes, p=data dimension------------*/


int *class,*num;
float **tdata;

void training (FILE *train);
void load_parameters(FILE *store);
void sigma_inverse();
void classify(FILE *data);
void initialise_classification();
float gaussian(float u);
int classify_by_gauss_kernel(float *x);
void resubstitution_error(float **data,int *actclass);



main(int argc, char *argv[])
{
  FILE *train,*store,*data;
  int i,j;
  int traincheck=0;

  priorflag=1;

  /*--------------check whether priors to be used-----------------------*/

  for(i=0;i<argc;i++)
    if(strcmp(argv[i],"-noprior")==0)
      priorflag=0;


  if(argc==1){system("cat KERNELHELP");exit(0);}
  initiated=0;


  /*----------------------Get data from training file------------------*/

  for(i=0;i<argc;i++)
    if(strcmp(argv[i],"-t")==0)
      {
	train=fopen(argv[i+1],"r");
	training(train);
	fclose(train);
	traincheck=1;
      }

  if (traincheck==0){
    printf("\nError: No training file specified\n");
    return;
  }


  /*--------------------classify unclassified observations--------------*/

  for(i=0;i<argc;i++)
    if(strcmp(argv[i],"-c")==0)
      {
	data=fopen(argv[i+1],"r");
	initialise_classification();
	classify(data);
      }

  return;
}


/*---------------------end of main----------------------------*/





void training (FILE *train)
{
  char *str=malloc(16*sizeof(char));
  int i,j,k,r,s,pflag;

  /*----------read J,n,p and initialise matrices----------------------*/

  fscanf(train, "%d%d%d", &J, &n, &p);


  class=(int*)malloc(n*sizeof(int));
  num=(int*)malloc(J*sizeof(int));
  for(i=0;i<J;i++)num[i]=0;

  pi=(float*)malloc(J*sizeof(float));
  for(i=0;i<J;i++)pi[i]=0;

  mu=(float**)malloc(J*sizeof(float*));
  for(i=0;i<J;i++)
    {
      mu[i]=(float*)malloc(p*sizeof(float));
      for(j=0;j<p;j++)mu[i][j]=0;
    }


  sigma=(float**)malloc(J*sizeof(float*));
  for(k=0;k<J;k++){
    sigma[k]=(float*)malloc(p*sizeof(float));
    for(r=0;r<p;r++)sigma[k][r]=0;
  }

  /* these will store the coordinatewise variances of each class */

  tdata=(float**)malloc(n*sizeof(float*));
  for(i=0;i<n;i++)tdata[i]=(float*)malloc(p*sizeof(float));

  /*----------------read priors if available-----------------------------*/

  pflag=0;
  fscanf(train,"%s",str);

  if(strcmp(str,"prior")==0)
    {
      pflag=1;
      for(i=0;i<J;i++)fscanf(train,"%f",&pi[i]);
      fscanf(train,"%s",str);
    }


  /*----------------construct mean vectors--------------------------------*/


  if(strcmp(str,"data")!=0)
    {
      printf("\n\nImproper training dataset file format - Exiting...\n");
      exit(0);
    }

  for(i=0;i<n;i++)
    {
      fscanf(train,"%d",&class[i]);
      num[class[i]]++;
      for(j=0;j<p;j++)
	{
	  fscanf(train,"%f",&tdata[i][j]);
	  mu[class[i]][j]+=tdata[i][j];
	}
    }


  for(i=0;i<J;i++)
    for(j=0;j<p;j++)
      mu[i][j]/=num[i];

  if(pflag==0)
    for(i=0;i<J;i++)
      pi[i]=1.0*num[i]/n;



  /*------------changing priors to uniform if noprior specified----------*/

  if(priorflag==0)
    for(i=0;i<J;i++)
      pi[i]=1.0/J;



  /*--------------------------calculate variances-------------------*/

  for(i=0;i<n;i++)
    {
      k=class[i];
      for(r=0;r<p;r++)       
	sigma[k][r]+=(tdata[i][r]-mu[k][r])*(tdata[i][r]-mu[k][r]);
    }



  for(k=0;k<J;k++)  
    for(r=0;r<p;r++)
      sigma[k][r]/=(num[k]-1);


  /*----------calculating resubstitution error----------------------------*/
  initialise_classification();
  resubstitution_error(tdata,class);

  return;
}







void classify(FILE *data)
{
  char*s=malloc(16*sizeof(char));
  float*x=malloc(p*sizeof(float));
  int i,eclass;
  
  fscanf(data,"%s",s);
  if(strcmp(s,"known")==0)
    {
      int correct=0;
      int total=0;
      int actualclass;

      while(!feof(data))
	{
	  fscanf(data,"%d%f",&actualclass,&x[0]);
	  printf("\n (%f",x[0]);
	  for(i=1;i<p;i++)
	    {
	      fscanf(data,"%f",&x[i]);
	      printf(",%f",x[i]);
	    }
	  printf(")");
	  eclass=classify_by_gauss_kernel(x);
	  
	  printf(" %d classified to %d",actualclass,eclass);

	  total++;
	  if(eclass==actualclass)correct++;
	}

      printf("\n\n%f proportion were correctly classified (error=%f)\n\n",
	     1.0*correct/total,1-1.0*correct/total);
    }

  else if(strcmp(s,"unknown")==0)
    while(!feof(data))
      {
	fscanf(data,"%f",&x[0]);
	printf("\n(%f",x[0]);
	for(i=1;i<p;i++)
	  {
	    fscanf(data,"%f",&x[i]);
	    printf(",%f",x[i]);
	  }
	printf(")");
	eclass=classify_by_gauss_kernel(x);

	printf(" -> classified to class %d", eclass);
      }


  printf("\n\n");
  return;
}




void initialise_classification()
{
  int j,d;
  if(initiated==1)return;
  initiated=1;
  h=(float**)malloc(J*sizeof(float*));
  for(j=0;j<J;j++)
    {
      h[j]=(float*)malloc(p*sizeof(float));
      for(d=0;d<p;d++)
	h[j][d]=pow(4.0/(p+2),1.0/(p+4))*sqrt(sigma[j][d])/pow(1.0*num[j],1.0/(p+4));
    }

  f=(float*)malloc(J*sizeof(float));
  return;
}






int classify_by_gauss_kernel(float *x)
{
  int i,j,d;
  float tem,sum;

  for(j=0;j<J;j++)f[j]=0;


  for(i=0;i<n;i++)
    {
      j=class[i];
      sum=0;
      for(d=0;d<p;d++)
	{
	  tem=(x[d]-tdata[i][d])/h[j][d];
	  sum+=tem*tem;
	} 

      f[j]+=exp(-.5*sum);
    }


  for(j=0;j<J;j++)
    {
      f[j]/=10000*num[j];
      for(d=0;d<p;d++)f[j]/=h[j][d];
    }

 
  tem=0;
  for(j=0;j<J;j++)
    if(tem< pi[j]*f[j])
      {
	tem=pi[j]*f[j];
	i=j;
      }


  return i;

}









void resubstitution_error(float **data,int *actclass)
{
  int i,eclass;
  
  int correct=0;
  int total=0;
  int actualclass;

  for(i=0;i<n;i++)
    {
      if(actclass[i]==classify_by_gauss_kernel(data[i]))correct++;
      total++;
    }

  printf("\n\nresubstitution error = %f\n\n",1-1.0*correct/total);

  printf("\n\n");
  return;
}










































