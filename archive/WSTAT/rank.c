#include stdio
#include math


void  kwixort(float **a,int nvar,int base,int first,int last)
   {
   int right,left;
   int index,ct;
   float temp;

   index=1;

   if(first>=last)return;
   left=first+1;right=last;
    
   while(index==1)
   	{
   	while(a[base][left]<=a[base][first]){left++;}
   	while(a[base][right]>a[base][first]){right--;} 
   
   	if(left>right)index=0;
   	else 
   	   {
	   for(ct=0;ct<nvar;ct++)
		{
		temp=a[ct][left];
		a[ct][left]=a[ct][right];
		a[ct][right]=temp;
		}
   	   }
   	}



   for(ct=0;ct<nvar;ct++)
	{
	temp=a[ct][first];
	a[ct][first]=a[ct][right];
	a[ct][right]=temp;
	}


   kwixort(a,nvar,base,first,right-1);
   kwixort(a,nvar,base,left,last);
   return;
   }







main() 
   {

   float **data;
   float **b;

   int i1,j1;

   char fname[20];
   FILE *in,*out;


   printf("\n\nEnter the name of the input file:");scanf("%s",fname);
   in=fopen(fname,"r");

   data=(float **)malloc(5*sizeof(float*));
   b=(float **)malloc(2*sizeof(float*));

   for(i1=0;i1<5;i1++)data[i1]=(float *)malloc(100*sizeof(float));
   for(i1=0;i1<2;i1++)b[i1]=(float *)malloc(100*sizeof(float));


   for(i1=0;i1<100;i1++)
   for(j1=0;j1<5;j1++)
	{
	fscanf(in,"%f",&data[j1][i1]);
	printf("\n%f",data[j1][i1]);
	}

   fclose(in);


   printf("\n\n output File: ");scanf("%s",fname);
   out=fopen(fname,"w");



   printf("\033[2J\033[H");

   for(i1=0;i1<100;i1++)
      {
      b[0][i1]=data[0][i1];
      b[1][i1]=data[2][i1];
      }

   for(i1=0;i1<100;i1++)printf("\n%f",b[0][i1]);

   kwixort(b,2,1,0,99);

   for(i1=0;i1<100;i1++)printf("\n%f    %f",b[0][i1],data[0][i1]);

   for(i1=1;i1<=100;i1++)
	{
	for(j1=0;j1<100;j1++)
		{
		if(b[0][j1]==i1)
		   {
printf("\n %d  %d",i1,j1);
printf("\n%d %f %f %f %d",i1,data[1][i1-1],data[2][i1-1],data[3][i1-1],j1+1);
fprintf(out,"\n%d %f %f %f %d",i1,data[1][i1-1],data[2][i1-1],data[3][i1-1],j1+1);
		   }


		}


	}


   }

