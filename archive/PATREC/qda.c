

/*

Pattern Recognition Assignment 1

Deepayan Sarkar
Roll CM2

Function of the program: perform Quadratic Discriminant Analysis

Options: a) Given Training set, can calculate and store classification 
parameters in a specified file (in a specific format) and/or classify,
on this basis, a given set of unclassified data.
(should also give misclassification error on training set)
b) Can read pre-calculated parameters from file, and use it to 
classify observations from a given data set.

-t TrainingDatasetFile 
-s StoreParametersHere
-c ClassifyThese
-noprior : to override prior estimated/given and use 1/J prior for each class


uses matrix.h routines to invert matrices
*/



#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "matrix.h"


/*---global variables : for classification, hence to be used frequently----*/
float *m1,*m2,c;
float **mu, ***sigmainverse, ***sigma,*pi,*det;
int n,J,p,initiated,priorflag;
/*---n=size of training data, J=no of classes, p=data dimension------------*/


void training (int argc, char *argv[],FILE *train);
void load_parameters(FILE *store);
void sigma_inverse();
void classify(FILE *data);
void initialise_classification();
float discriminant(int i, int j, float *x);
float qform(float *x, float **A, float *y);
void resubstitution_error(float **data,int *actclass);





main(int argc, char *argv[])
{
  FILE *train,*store,*data;
  int i,j;
  int storeflag=0;

  priorflag=1;

  /*--------------check whether priors to be used-----------------------*/

  for(i=0;i<argc;i++)
    if(strcmp(argv[i],"-noprior")==0)
      priorflag=0;


  if(argc==1){system("cat QDAHELP");exit(0);}
  initiated=0;


  /*----------------------------Train if needed-------------------------*/

  for(i=0;i<argc;i++)
    if(strcmp(argv[i],"-t")==0)
      {
	train=fopen(argv[i+1],"r");
	training (argc,argv,train);
	fclose(train);
	storeflag=1;
      }


  if(storeflag==0)         /*-----otherwise get parameters from file----*/
    for(j=0;j<argc;j++)
      if(strcmp(argv[j],"-s")==0)
	{
	  store=fopen(argv[j+1],"r");
	  load_parameters(store);
	  fclose(store);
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





void training (int argc, char *argv[],FILE *train)
{

  int *class,*num;
  int i,j,k,r,s,pflag;
  float **data;
  FILE *st;
  char *str=malloc(16*sizeof(char));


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



  sigma=(float***)malloc(J*sizeof(float**));

  for(k=0;k<J;k++)
    {
      sigma[k]=(float**)malloc(p*sizeof(float*));
      for(i=0;i<p;i++)
	{
	  sigma[k][i]=(float*)malloc(p*sizeof(float));
	  for(j=0;j<p;j++)sigma[k][i][j]=0;
	}

    }

  data=(float**)malloc(n*sizeof(float*));
  for(i=0;i<n;i++)data[i]=(float*)malloc(p*sizeof(float));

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
	  fscanf(train,"%f",&data[i][j]);
	  mu[class[i]][j]+=data[i][j];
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


  /*---------------construct variance-covariance matrix-------------------*/

  for(i=0;i<n;i++)
    {
      k=class[i];
      for(r=0;r<p;r++)
	for(s=0;s<p;s++)
	  sigma[k][r][s]+=(data[i][r]-mu[k][r])*(data[i][s]-mu[k][s]);
    }



  for(k=0;k<J;k++)  
    for(r=0;r<p;r++)
      for(s=0;s<p;s++)
	sigma[k][r][s]/=(num[k]-1);


  /*---------storing parameters in file if required------------------*/

  for(i=0;i<argc;i++)
    if(strcmp(argv[i],"-s")==0)
      {
	st=fopen(argv[i+1],"w");
	fprintf(st,"%d  %d\n\n",J,p);
	
	for(i=0;i<J;i++)fprintf(st,"\n%f  ", pi[i]);

	fprintf(st,"\n\n");

	for(k=0;k<J;k++)
	  {
	    fprintf(st,"\n\n");
	    for(r=0;r<p;r++)
	      {
		fprintf(st,"\n");
		for(s=0;s<p;s++)fprintf(st,"%f  ",sigma[k][r][s]);
	      }
	  }

	fprintf(st,"\n\n");

	for(i=0;i<J;i++)
	  {
	    fprintf(st,"\n");
	    for(s=0;s<p;s++)fprintf(st,"%f  ",mu[i][s]);
	  }

	fclose(st);
      }
  


  /*---------calculating sigma-inverse------------------------------------*/
  sigma_inverse();


  /*----------calculating resubstitution error----------------------------*/
  initialise_classification();
  resubstitution_error(data,class);


  /*----------finishing off-----------------------------------------------*/
  free(data);
  free(class);
  free(num);

  return;
}






void load_parameters(FILE *store)
{
  int i,j,k;

  /*-----loading values of priors, mean and variance from file------*/

  fscanf(store,"%d%d",&J,&p);

  pi=(float*)malloc(J*sizeof(float));
  for(i=0;i<J;i++)fscanf(store,"%f",&pi[i]);


  /*------------changing priors to uniform if noprior specified-----*/

  if(priorflag==0)
    for(i=0;i<J;i++)
      pi[i]=1.0/J;




  sigma=(float***)malloc(J*sizeof(float**));

  for(k=0;k<J;k++)
    {
      sigma[k]=(float**)malloc(p*sizeof(float*));
      for(i=0;i<p;i++)
	{
	  sigma[k][i]=(float*)malloc(p*sizeof(float));
	  for(j=0;j<p;j++)
	    fscanf(store,"%f",&sigma[k][i][j]);
	}
    }

  mu=(float**)malloc(J*sizeof(float*));
  for(i=0;i<J;i++)
    {
      mu[i]=(float*)malloc(p*sizeof(float));
      for(j=0;j<p;j++)
	fscanf(store,"%f",&mu[i][j]);
    }


  /*---------calculating sigma-inverse------------------------------------*/

  sigma_inverse();
  return;
}




void sigma_inverse()
{
  mat sig, siginv;
  int i,j,k;


  det=(float*)malloc(J*sizeof(float));
  sigmainverse=(float***)malloc(J*sizeof(float**));
  for(k=0;k<J;k++)
    {
      sigmainverse[k]=(float**)malloc(p*sizeof(float*));
      for(i=0;i<p;i++)sigmainverse[k][i]=(float*)malloc(p*sizeof(float));
    }


  init_mat(&sig, p, p);

  for(k=0;k<J;k++)
    {
      for(i=0;i<p;i++)
	for(j=0;j<p;j++)
	  sig.x[i][j]=sigma[k][i][j];


      siginv=inverse(sig);
      det[k]=determinant(sig);

      for(i=0;i<p;i++)
	for(j=0;j<p;j++)
	  sigmainverse[k][i][j]=siginv.x[i][j];

    }

  return;
  
}






void classify(FILE *data)
{
  char*s=malloc(16*sizeof(char));
  float*x=malloc(p*sizeof(float));
  int i,class;
  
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
	  class=0;
	  for(i=0;i<J;i++)
	    if(discriminant(i,class,x)>0)class=i;
	  
	  printf(" %d classified to %d",actualclass,class);

	  total++;
	  if(class==actualclass)correct++;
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
	class=0;
	for(i=0;i<J;i++)
	  if(discriminant(i,class,x)>0)class=i;

	printf(" -> classified to class %d", class);
      }


  printf("\n\n");
  return;
}




void initialise_classification()
{
  if(initiated==1)return;
  initiated=1;
  m1=(float*)malloc(p*sizeof(float));
  m2=(float*)malloc(p*sizeof(float));
  return;
}



float discriminant(int i, int j, float *x) 
{
  int s;
  for(s=0;s<p;s++){
    m1[s]=x[s]-mu[i][s];
    m2[s]=x[s]-mu[j][s];
  }
  c=log((pi[i]/pi[j])*(pi[i]/pi[j])*(det[j]/det[i]));
  return c - qform(m1,sigmainverse[i],m1) + qform(m2,sigmainverse[j],m2);
}




/*--------Function to evaluate quadratic form x'Ay-----------------*/

float qform(float *x, float **A, float *y)
{
  float sum=0;
  int i,j;

  for(i=0;i<p;i++)
    for(j=0;j<p;j++)
      sum+=A[i][j]*x[i]*y[j];

  return sum;
}




void resubstitution_error(float **data, int *actclass)
{
  int i,class,correct,total,actualclass,k;
  float *x=malloc(p*sizeof(float));

  correct=0;
  total=0;

  for(k=0;k<n;k++)
    {
      actualclass=actclass[k];
      for(i=0;i<p;i++)x[i]=data[k][i];
      class=0;

      for(i=0;i<J;i++)if(discriminant(i,class,x)>0)class=i;

      total++;
      if(class==actualclass)correct++;
    }
  
  printf("\n\nresubstitution error is %f\n\n",1-1.0*correct/total);
  
  printf("\n\n");
  return;
}










