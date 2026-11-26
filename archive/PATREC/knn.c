
/*

Pattern Recognition Assignment 2

Deepayan Sarkar
Roll CM2

Function of the program: perform classification based on 
                         nearest neighbours

Command line input:

-t TrainingDatasetFile 
-c ClassifyThese

user is prompted for choice of k

*/




#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>


/*---global variables : for classification, hence to be used frequently----*/

int n,J,p,K,initiated;
float *dist;
int *selected,*nnfrom;

/*---n=size of training data, J=no of classes, p=data dimension, k=k-------*/


int *class,*num;
float **tdata;


void get_training_data (FILE *train);
void classify(FILE *data);
void initialise_classification();
int classify_by_nearest_neighbour(float *x);
float urand();



float urand(){
  return 1.0*rand()/RAND_MAX;
}



main(int argc, char *argv[])
{
  FILE *train,*store,*data;
  int i,j;
  int traincheck=0;

  srand(time(NULL));

  if(argc==1){system("cat KNNHELP");exit(0);}
  initiated=0;

  /*-----------------------------------------input k-----------------*/

  printf("\n\nHow many neighbours(k): ");
  scanf("%d",&K);

  /*----------------------Get data from training file------------------*/

  for(i=0;i<argc;i++)
    if(strcmp(argv[i],"-t")==0)
      {
	train=fopen(argv[i+1],"r");
	get_training_data (train);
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





void get_training_data (FILE *train)
{
  char *str=malloc(16*sizeof(char));
  int i,j,k,r,s,pflag;
  float pi;

  /*----------read J,n,p,k and initialise matrices----------------------*/


  fscanf(train, "%d%d%d", &J, &n, &p);


  class=(int*)malloc(n*sizeof(int));
  num=(int*)malloc(J*sizeof(int));
  for(i=0;i<J;i++)num[i]=0;

  tdata=(float**)malloc(n*sizeof(float*));
  for(i=0;i<n;i++)tdata[i]=(float*)malloc(p*sizeof(float));

  /*-------------read priors if available,never to be used-----------------*/

  fscanf(train,"%s",str);
  if(strcmp(str,"prior")==0)
    {
      for(i=0;i<J;i++)fscanf(train,"%f",&pi);
      fscanf(train,"%s",str);
    }

  /*--------------------read training data-------------------------------*/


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
	}
    }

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
	  eclass=classify_by_nearest_neighbour(x);
	  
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
	eclass=classify_by_nearest_neighbour(x);

	printf(" -> classified to class %d", eclass);
      }

  printf("\n\n");
  return;
}




void initialise_classification()
{
  if(initiated==1)return;
  initiated=1;
  dist=(float*)malloc(n*sizeof(float));
  selected=(int*)malloc(n*sizeof(int));
  nnfrom=(int*)malloc(J*sizeof(int));
  return;
}





int classify_by_nearest_neighbour(float *x)
{
  int i,j,nextnn,maxrep,chosenclass,nummax,num_rand;
  float ndist;

  /*----------------------------calculate distances from x-----------*/

  for(i=0;i<n;i++)
    {
      dist[i]=0;
      for(j=0;j<p;j++)dist[i]+=(tdata[i][j]-x[j])*(tdata[i][j]-x[j]);
    }

  /*-----------------------find the k nearest neighbours------------*/

  for(i=0;i<n;i++)selected[i]=0;
  for(j=0;j<J;j++)nnfrom[j]=0;

  for(i=0;i<K;i++)
    {
      nextnn=0;
      ndist=1.0e+20;

      for(j=0;j<n;j++)
	if(selected[j]==0)
	  if(dist[j]<ndist)
	    {
	      ndist=dist[j];
	      nextnn=j;
	    }

      selected[nextnn]=1;
      nnfrom[class[nextnn]]++;
    }

  /*--------class j has nnfrom[j] among K NN-s. to find the one-------
    ----------with maximum frequency, randomize if non-unique---------*/


  nummax=0;
  maxrep=0;
  for(j=0;j<J;j++)
    if(maxrep<nnfrom[j])
      {
	maxrep=nnfrom[j];
	nummax=0;
	chosenclass=j;
      }
    else if(maxrep==nnfrom[j])nummax++;

  nummax++;

  if(nummax==1)return chosenclass;   /*--------if unique maximum-----*/

  num_rand=(int)(1+urand()*nummax);      /*--------otherwise...----------*/

  for(i=0,j=0;i<num_rand;i++)
    {
      while(nnfrom[j]!=maxrep)j++;
      j++;
    }

  return j-1;

}





