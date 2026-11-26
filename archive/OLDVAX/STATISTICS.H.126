/*  Currently , this header file is meant for use solely with the
    program stat.c (ie,stat.exe) . However , it has several routines
    that can be used elsewhere, so keep this in mind                  */


#include "[user.bst9507.headers]graphics.h"
#include "[user.bst9507.headers]stat_proc.h"


FILE *prtout;


void bivariate_summary( float**, int, int, char**);
int choose_kernel(void);
float fk(int, float);
void histogram( float *, int, char *);
void kernel(float *, int, char *);
void standardise(float *, int);
void kernel_2( float *, float *, int, char *, char *);
void scatter( float *, float *, int, char *, char *);
void scatter_join( float *, float *, int, char *, char *);
void transform( float *, int, char *);
void kern_regression(float *, float *, int, char *, char *);
void bivariate_histogram( float *, float *, int, char *, char *);
void least_square(float *, float *, int, char *, char *);
/*void ace(float *, float *, int, char *, char *);
void nn(int, float *, float *, float *, float *, int);*/
void kwixort(float *,float *,float *,float *,int ,int);
void loc_lin(float *, float *, int, char *, char *);





int choose_kernel(void)
   {
   int k_num;
   int ans,choice;

   printf("\033[2J\033[H");
   printf("\n\n\nWhich kernel do you want to use ? [ default uniform ]");

   printf("\n\n  \033[7;1mU\033[0;7mniform\033[0m   ");
   printf("\n  \033[1mT\033[0mriangular ");
   printf("\n  \033[1mE\033[0mpanechnikov ");
   printf("\n  \033[1mQ\033[0muartic ");
   printf("\n  tri\033[1mW\033[0meight ");
   printf("\n  \033[1mC\033[0mosine ");
   printf("\n  \033[1mG\033[0maussian ");

   k_num=1;

   choice=0;

llabk:

	ans=getche();
	if (ans==13)ans=choice+1;

	switch(ans)
		{

   case 307:case 308:case 309:case 310:

	if(ans==307){choice--;if(choice<0)choice=6;}
	else {choice++;if(choice>6)choice=0;}

	printf("\033[H");
	printf("\n\n\n");

	if(choice!=0) printf("\n\n  \033[1mU\033[0mniform                   ");
	else {printf("\n\n  \033[7;1mU\033[0;7mniform                \033[0m");}

	if(choice!=1) printf("\n  \033[1mT\033[0mriangular                  ");
	else {printf("\n  \033[7;1mT\033[0;7mriangular               \033[0m");}

	if(choice!=2) printf("\n  \033[1mE\033[0mpanechnikov                ");
	else {printf("\n  \033[7;1mE\033[0;7mpanechnikov             \033[0m");}

	if(choice!=3) printf("\n  \033[1mQ\033[0muartic                      ");
	else {printf("\n  \033[7;1mQ\033[0;7muartic                  \033[0m");}

	if(choice!=4) printf("\n  tri\033[1mW\033[0meight                    ");
	else {printf("\n  \033[7mtri\033[1mW\033[0;7meight           \033[0m");}

	if(choice!=5) printf("\n  \033[1mC\033[0mosine                      ");
	else {printf("\n  \033[7;1mC\033[0;7mosine                   \033[0m");}

	if(choice!=6) printf("\n  \033[1mG\033[0maussian                     ");
	else {printf("\n  \033[7;1mG\033[0;7maussian                 \033[0m");}


	goto llabk;


   	case 'u':case 'U':case 1:k_num=1;break;
   	case 't':case 'T':case 2:k_num=2;break;
   	case 'e':case 'E':case 3:k_num=3;break;
   	case 'q':case 'Q':case 4:k_num=4;break;
   	case 'w':case 'W':case 5:k_num=5;break;
   	case 'c':case 'C':case 6:k_num=6;break;
   	case 'g':case 'G':case 7:k_num=7;break;
	}
   return k_num;
   } 


float fk(int k,float x)
   {
   switch(k)
   	{
   	case 1:if(fabs(x)<1)return .5;
   	case 2:if(fabs(x)<1)return 1-fabs(x);
   	case 3:if(fabs(x)<1)return .75*(1-x*x);
   	case 4:if(fabs(x)<1)return 0.9375*(1-x*x*x*x);
   	case 5:if(fabs(x)<1)return 35./32*(1-x*x)*(1-x*x)*(1-x*x);
   	case 6:if(fabs(x)<1)return .7854*cos(1.5708*x);
   	case 7:return .39894228*exp(-.5*x*x);
   	}
   return 0;
   }






void standardise(float *a, int num)
   {
   float mn,vr;
   int k;
   mn=a_mean(a,num);vr=std_dev(a,num);
   for(k=0;k<num;k++)a[k]=(a[k]-mn)/vr;
   return;
   }

void bivariate_summary( float **d, int no_dat, int no_var, char**names)
   {
   FILE *out;
   float **covarr;
   char fname[20];
   int ans,k,l;

   printf("\033[2J\033[H\n  BIVARIATE SUMMARY");

   covarr=(float**)malloc(no_var*sizeof(float*));
   for(k=0;k<no_var;k++)covarr[k]=(float*)malloc(no_var*sizeof(float));

   for(k=0;k<no_var;k++)
   for(l=0;l<no_var;l++)
	covarr[k][l]=covar(d[k],d[l],no_dat);


   printf("\n\nEnter output filename < tt for screen > : ");
   scanf("%s",fname);

   out=fopen(fname,"w");

   printf("\n\nYou can see the covariance matrix and/or the correlation matrix");

   printf("\n\nDo you want the covariance matrix ? [N] ");
   fflush(stdin);ans=getche();

   if((ans=='y')||(ans=='Y'))
	{
   	for(k=0;k<no_var;k++)
	   {
	   fprintf(out,"\n");
   	   for(l=0;l<no_var;l++)
		fprintf(out,"  %7.4f",covarr[k][l]);
	   }
	}

   printf("\n\nDo you want the correlation matrix ? [Y] ");
   fflush(stdin);ans=getche();

   if((ans!='n')&&(ans!='N'))
   	{
	fprintf(out,"\n\n\n\n\n");
   	for(k=0;k<no_var;k++)
	   {
	   fprintf(out,"\n");
   	   for(l=0;l<no_var;l++)
		{
   		covarr[k][l]/=(std_dev(d[k],no_dat)*std_dev(d[l],no_dat));
		fprintf(out,"  %7.4f",covarr[k][l]);
		}
	   }

	printf("\n\nAppend to printable output file ? [Y] ");
	fflush(stdin);ans=getche();
	if((ans=='y')||(ans=='Y'))
		{

		fprintf(prtout,"\n\n Data Summarisation ");
		fprintf(prtout,"\n\n Sl       Variable             mean        variance \n");


	   	for(k=0;k<no_var;k++)
		   {
		   fprintf(prtout,"\n %2d  %20s  %12.5f  %12.5f      ",k+1,names[k],a_mean(d[k],no_dat),var(d[k],no_dat));
		   }

	   	for(k=0;k<no_var;k++)fprintf(prtout,"%9d",k+1);

	   	for(k=0;k<no_var;k++)
		   {
		   fprintf(prtout,"\n  %2d  ",k+1);
	   	   for(l=0;l<no_var;l++)
			fprintf(prtout,"  %7.4f",covarr[k][l]);
		   }
		
		}
   	
   	}

   printf("\n\nPress any key to continue.");fflush(stdin);getche();

   return;
   }


void histogram( float *a, int num, char *st_a)
   {
   float min_a,max_a,ran_a;
   int ans;
   int n_a,cmax,ct;
   int *freq;
   int x,y,x1,y1;
   float xxx,yyy;

luh2:

   min_a=max_a=a[1];
   for(x=0;x<num;x++)
   	{
   	if(a[x]<min_a)min_a=a[x];else if(a[x]>max_a)max_a=a[x];
   	}


   printf("\033[2J\033[H\n  HISTOGRAM");

   printf("\n\nVariable : \033[1m%s\033[0m",st_a);

   
   printf("\n\nThe minimum and maximum of the data are : ");
   printf("\n              %12.5f   %12.5f",min_a,max_a);

   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of : "); scanf("%f%f",&min_a,&max_a);
   	}


   ran_a=max_a-min_a;


   printf("\n\nEnter no of classes : "); scanf("%d",&n_a);
   

   freq=(int *)malloc((n_a+1)*sizeof(int));


   for(x=0;x<n_a+1;x++) 
   	freq[x]=0;



   for(x=0;x<num;x++)
	{
	ct=(int)((a[x]-(min_a))*(n_a)/(ran_a));
	freq[ct]++;
	}

   freq[n_a-1]+=freq[n_a];

   cmax=0;
   for(x=0;x<n_a;x++)
	{
   	printf("%3d ",freq[x]);
	if(cmax<freq[x])cmax=freq[x];
	}


   clscreen();color=1;

   putchar(15);


   printf("\n The max graduation in the freq axis is %d .",cmax);
   printf("\n  Do you want to change ? [N] ");fflush(stdin);ans=getche();

   if((ans=='y')||(ans=='Y'))
	{
	printf("\n\nEnter max freq : ");
	scanf("%d",&cmax);
	}

   printf("\nWait...");

   xxx=(ix-20)/n_a;yyy=(iy-20)/cmax;

   for(i=0;i<n_a;i++)
   	{
   	x1=10+i*xxx;
   	y1=10+freq[i]*yyy;
   	line(x1,10,x1+xxx,10);
   	line(x1+xxx,10,x1+xxx,y1);
   	line(x1,y1,x1+xxx,y1);
   	line(x1,10,x1,y1);
   	}


   show_output();


   printf("\n\nAppend to printable output file ? [Y] ");
   fflush(stdin);ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	fprintf(prtout,"\n\nHISTOGRAM of    %s \n\nfreq = %d",st_a,cmax);
	print(prtout);
	fprintf(prtout,"\n%9.4f",min_a);
	for(i=0;i<ix/8;i++)fprintf(prtout," ");
fprintf(prtout,"%9.4f\n\nmean = %12.5f    var = %12.5f    std.dev = %12.5f  \n\n\n",max_a,a_mean(a,num),var(a,num),std_dev(a,num));
	}




   printf("\nDo you want another view ? [N] ");ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	free(freq);
	goto luh2;
	}

   return;
   } 







void kernel_2(float *a , float *b, int num, char *st_a, char *st_b)
   {
   int ans;
   int k,x,y,k_num,mm,nn;
   float **kern;
   float min_a,max_a,ran_a,min_b,max_b,ran_b,h,diff_a,diff_b,d;


lke2:

   clscreen();color=1;

   min_a=max_a=a[1];
   min_b=max_b=b[1];
   for(x=0;x<num;x++)
	{
   	if(a[x]<min_a)min_a=a[x];else if(a[x]>max_a)max_a=a[x];
   	if(b[x]<min_b)min_b=b[x];else if(b[x]>max_b)max_b=b[x];
	}


   printf("\033[2J\033[H\n  KERNEL");
   printf("\n\nVariables : \033[1m1.%s\n            2.%s\033[0m",st_a,st_b);



   printf("\033[2J\033[H\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n    Variable 1       %12.5f   %12.5f",min_a,max_a);
   printf("\n    Variable 2       %12.5f   %12.5f\n\n",min_b,max_b);


   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of variable 1 : "); scanf("%f%f",&min_a,&max_a);
   	printf("\nEnter min and max of variable 2 : "); scanf("%f%f",&min_b,&max_b);
   	}


   ran_a=max_a-min_a;
   ran_b=max_b-min_b;

   printf("\nEnter no of grid points in variable 1 : "); scanf("%d",&mm);
   printf("\nEnter no of grid points in variable 2 : "); scanf("%d",&nn);


   kern=(float **)malloc(mm*sizeof(float *));
   for(x=0;x<mm;x++)
   kern[x]=(float *)malloc(nn*sizeof(float));


   h=1/20.;

   printf("\n\nThe default bandwidth is %8.5f of the range ",h);
   printf("\nDo you want to enter your own bandwidth ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
	{
   	printf("\nEnter bandwidth (proportion of range): "); scanf("%f",&h);
   	}


   min_a-=(h*ran_a);
   min_b-=(h*ran_b);
   ran_a+=(2*h*ran_a);
   ran_b+=(2*h*ran_b);

   for(x=0;x<num;x++)
	{
	a[x]=(a[x]-min_a)/ran_a;
	b[x]=(b[x]-min_b)/ran_b;
	}


   for(x=0;x<mm;x++)
   for(y=0;y<nn;y++)
	kern[x][y]=0;

   k_num=choose_kernel();


   for(x=0;x<mm;x++)
   for(y=0;y<nn;y++)
	for(k=0;k<num;k++)
		{
		d=(x*1./mm-a[k])*(x*1./mm-a[k]);
		d+=((y*1./nn-b[k])*(y*1./nn-b[k]));
		d=sqrt(d);
		kern[x][y]+=fk(k_num,d/h);
		}


   plot_graph_2(kern,mm,nn);


   printf("\nDo you want another view [N] ?");ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	free(kern);
	goto lke2;
	}

   return;
   } 









void kernel(float *a ,int num, char *st_a)
   {

   int ans;
   int k,x,xx,hh,k_num;
   float *kern;
   float fran,min_a,max_a,ran_a,jjj,h;


lke:

   clscreen();color=1;

   min_a=max_a=a[1];
   for(x=0;x<num;x++)
   	if(a[x]<min_a)min_a=a[x];else if(a[x]>max_a)max_a=a[x];


   printf("\033[2J\033[H\n  KERNEL");

   printf("\n\nVariable : \033[1m%s\033[0m",st_a);

   
   printf("\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n              %12.5f   %12.5f",min_a,max_a);

   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
	{
   	printf("\nEnter min and max : "); scanf("%f%f",&min_a,&max_a);
   	}

   ran_a=max_a-min_a;

   kern=(float *)malloc(ix*sizeof(float));

   h=ran_a/20.;

   printf("\n\nThe range of the data is %12.5f",ran_a);
   printf("\nDo you want to enter your own bandwidth ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
	{
   	printf("\nEnter bandwidth : "); scanf("%f",&h);
   	}

   fran = ran_a ;

   for(k=0;k<ix;k++) kern[k]=0;


   k_num=choose_kernel();


   if (k_num==7)
   	{

   	for(x=0;x<ix;x++)
   	{
   	for (k=0;k<num;k++)
   		{
   		jjj=fk(k_num,(min_a+fran*x/ix-a[k])/h);
   		kern[x]+=jjj/(num*h);
   		}

   	}

   	}

   else

   	{

   hh=(int)(ix*h/fran);
   for (k=0;k<num;k++)
   	{
   	xx=(int)( ix * (a[k] - min_a  ) / fran );
   	for (x=xx-hh;x<=xx+hh;x++)
           if ((x>0)&&(x<ix)) 
		{
		jjj=fk(k_num,( min_a + fran*x/ix  - a[k]) / h );
		kern[x] += jjj/(num*h);
		}
      	}


  	 }



   plot_graph(kern,ix);



   printf("\nDo you want another view [N] ?");ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	free(kern);
	goto lke;
	}

   return;
   } 










void scatter(float *a ,float *b,int num, char *st_a, char *st_b)
   {
   int k,x,y;
   int ans;
   float min_a,min_b,max_a,max_b,ran_a,ran_b;

   min_a=max_a=a[1];
   min_b=max_b=b[1];
   for(k=0;k<num;k++)
		{
		if ( a[k] < min_a ) min_a=a[k]; else if ( a[k] > max_a ) max_a=a[k];
		if ( b[k] < min_b ) min_b=b[k]; else if ( b[k] > max_b ) max_b=b[k];
		}

   printf("\033[2J\033[H\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n    Variable 1       %12.5f   %12.5f",min_a,max_a);
   printf("\n    Variable 2       %12.5f   %12.5f\n\n",min_b,max_b);


   printf("\n\n    Variable 1  :  %s ",st_a);
   printf("\n    Variable 2  :  %s \n",st_b);


   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of variable 1 : "); scanf("%f%f",&min_a,&max_a);
   	printf("\nEnter min and max of variable 2 : "); scanf("%f%f",&min_b,&max_b);
   	}


   ran_a=max_a-min_a;
   ran_b=max_b-min_b;

   clscreen();color=1;

   printf("\nWait...");

   for (k=0;k<num;k++)
	{
	x=(a[k]-min_a)/ran_a*ix;
	y=(b[k]-min_b)/ran_b*iy;
	point(x,y);
	point(x-1,y-1);
	point(x-1,y);
	point(x,y-1);
	}


   show_output();

   printf("\n\nAppend to printable output file ? [Y] ");
   fflush(stdin);ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	fprintf(prtout,"\n\n SCATTER PLOT of  x : %s   & y : %s\n\n",st_a,st_b);
	fprintf(prtout,"\n%9.4f",max_b);
	print(prtout);
	fprintf(prtout,"\n%9.4f",min_b);
	fprintf(prtout,"\n%9.4f",min_a);
	for(i=0;i<ix/8;i++)fprintf(prtout," ");
	fprintf(prtout,"%9.4f\n\n",max_a);
	fprintf(prtout,"\n Correlation coefficient r = %9.4f\n\n",corr(a,b,num));
	}


   return;
   }








void kern_regression(float *a ,float *b,int num, char *st_a, char *st_b)
   {
					/* regress b on a */
   int k,x,y,ooy;
   int ans;
   float min_a,min_b,max_a,max_b,ran_a,ran_b;
   int xx,hh,k_num;
   float *kern_n,*kern_d;
   float h,fran,jjj;



   clscreen();color=1;


   printf("\033[2J\033[H\n  KERNEL REGRESSION");

   printf("\n\nVariables : \033[1m1.%s\n            2.%s\033[0m",st_a,st_b);

   min_a=max_a=a[1];
   min_b=max_b=b[1];
   for(k=0;k<num;k++)
		{
		if ( a[k] < min_a ) min_a=a[k]; else if ( a[k] > max_a ) max_a=a[k];
		if ( b[k] < min_b ) min_b=b[k]; else if ( b[k] > max_b ) max_b=b[k];
		}

   printf("\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n    Variable 1       %12.5f   %12.5f",min_a,max_a);
   printf("\n    Variable 2       %12.5f   %12.5f\n\n",min_b,max_b);


   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of variable 1 : "); scanf("%f%f",&min_a,&max_a);
   	printf("\nEnter min and max of variable 2 : "); scanf("%f%f",&min_b,&max_b);
   	}

   ran_a=max_a-min_a;
   ran_b=max_b-min_b;


   kern_n=(float *)malloc(ix*sizeof(float));
   kern_d=(float *)malloc(ix*sizeof(float));

   h=ran_a/20.;

   printf("\n\nThe range of the independent variable is %12.5f",ran_a);
   printf("\nThe default bandwidth is .05 of range .");
   printf("\nDo you want to enter your own bandwidth ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
	{
   	printf("\nEnter bandwidth : "); scanf("%f",&h);
   	}

   h*=ran_a;
   fran = ran_a ;

   for(k=0;k<ix;k++) kern_n[k]=kern_d[k]=0;


   k_num=choose_kernel();

color=1;


   printf("\nDo you want scatter also ? [N]");ans=getche();

   printf("\nWait...");

   if ((ans=='y')||(ans=='Y'))
   {
   for (k=0;k<num;k++)
	{
	x=(a[k]-min_a)/fran*ix;
	y=(b[k]-min_b)/ran_b*iy;
	point(x,y);
	}
   }





   hh=(int)(ix*h/fran);
   for (k=0;k<num;k++)
   	{
   	xx=(int)( ix * (a[k] - min_a  ) / fran );
   	for (x=xx-hh;x<=xx+hh;x++)
           if ((x>0)&&(x<ix)) 
		{
		jjj=fk(k_num,fabs(  (fran*x/ix + min_a - a[k]) / h  ) );
		kern_d[x] += jjj;
		kern_n[x] += (jjj*b[k]);
		}
      	}

color=1;

   ooy=( kern_n[0] - min_b)/ran_b*iy;


   for(k=1;k<ix;k++) 
	if(kern_d[k]>0)
	{
	kern_n[k]/=kern_d[k];
	y=( kern_n[k] - min_b)/ran_b*iy;
	   if(kern_d[k-1]>0)line(k-1,ooy,k,y);
	   else point(k,y);
	ooy=y;
	}


   show_output();

   return;
   }







void transform ( float *a, int num ,char *name)
   {
   int ans,choice;
   int ict,x;
   float lambda,min_a,max_a;

lab:


   min_a=max_a=a[1];
   for(x=0;x<num;x++)
	{
   	if(a[x]<min_a)min_a=a[x];else if(a[x]>max_a)max_a=a[x];
	}


   printf("\033[2J\033[3;1HThe data ranges from  %f  to  %f [ range : %f ].",min_a,max_a,max_a-min_a);


   printf("\n\nTo transform \033[1m%s\033[0m values,",name);
   printf("\nyou have the following choices : ");


   printf("\n\n  \033[1mL\033[0mog");
   printf("\n  \033[1mB\033[0mox-cox [ with parameter \033(0|\033(B 0] ");
   printf("\n  \033[1mS\033[0mcale  ");
   printf("\n  \033[1mO\033[0mrigin ");
   printf("\n  \033[7me\033[1mX\033[0;7mit\033[0m");

   choice=4;

llabt:

	ans=getche();
	if (ans==13)ans=choice+1;

	switch(ans)
		{

   case 307:case 308:

		if(ans==307){choice--;if(choice<0)choice=4;}
		else {choice++;if(choice>4)choice=0;}

		printf("\033[3;1H");
		printf("\n\n\n");

		if(choice!=0) printf("\n\n  \033[1mL\033[0mog");
		else {printf("\n\n  \033[7;1mL\033[0;7mog\033[0m"); }

		if(choice!=1)    printf("\n  \033[1mB\033[0mox-cox [ with parameter \033(0|\033(B 0] ");
		else  {  printf("\n  \033[7;1mB\033[0;7mox-cox [ with parameter \033(0|\033(B 0]\033[0m ");}

		if(choice!=2) printf("\n  \033[1mS\033[0mcale  ");
		else {printf("\n  \033[7;1mS\033[0;7mcale \033[0m");}

		if(choice!=3) printf("\n  \033[1mO\033[0mrigin ");
		else {printf("\n  \033[7;1mO\033[0;7mrigin \033[0m");}

		if(choice!=4) printf("\n  e\033[1mX\033[0mit");
		else {printf("\n  \033[7me\033[1mX\033[0;7mit\033[0m");}

		goto llabt;



	case 'x':case 'X':case 5:
   		return;
   	case 'l':case 'L':case 1:
   		for (ict=0;ict<num;ict++) a[ict]=log(a[ict]);
		printf("\n\nDone...");
		sleep(0);
   		break;
   	case 'b':case 'B':case 2:
   		printf("\n\n  Enter lambda :");scanf("%f",&lambda);
   		if (lambda==0){printf("\nPlease use log transformation");goto lab;}
   		for (ict=0;ict<num;ict++) a[ict] = ( pow(a[ict],lambda)-1)/lambda;
		printf("\n\nDone...");
		sleep(0);
   		break;
   	case 's':case 'S':case 3:
   		printf("\n\n  Enter multiplying factor :");scanf("%f",&lambda);
   		for (ict=0;ict<num;ict++) a[ict]*=lambda;
		printf("\n\nDone...");
		sleep(0);
   		break;
   	case 'o':case 'O':case 4:
   		printf("\n\n  How much to add ? ");scanf("%f",&lambda);
   		for (ict=0;ict<num;ict++) a[ict]+= lambda;
		printf("\n\nDone...");
		sleep(0);
   		break;
		}


   goto lab;

   }
   			




void bivariate_histogram( float *a, float *b, int num, char *st_a, char *st_b)
   {
   float min_a,min_b,max_a,max_b,ran_a,ran_b,cr,sr,ce,se,angle_rot,angle_elev;
   int ans;
   int n_a,n_b,cmax,ct1,ct2;
   int **freq;
   int x,y,xx,yyy;
   float scale,diff,factor;
   int  adx,ady;

lbh2:

   min_a=max_a=a[1];
   min_b=max_b=b[1];
   for(x=0;x<num;x++)
   	{
   	if(a[x]<min_a)min_a=a[x];else if(a[x]>max_a)max_a=a[x];
   	if(b[x]<min_b)min_b=b[x];else if(b[x]>max_b)max_b=b[x];
   	}


   printf("\033[2J\033[H\n  BIVARIATE HISTOGRAM");

   printf("\n\nVariables : \033[1m1.%s\n            2.%s\033[0m",st_a,st_b);

   
   printf("\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n    Variable 1       %12.5f   %12.5f",min_a,max_a);
   printf("\n    Variable 2       %12.5f   %12.5f\n\n",min_b,max_b);

   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of variable 1 : "); scanf("%f%f",&min_a,&max_a);
   	printf("\nEnter min and max of variable 2 : "); scanf("%f%f",&min_b,&max_b);
   	}


   ran_a=max_a-min_a;
   ran_b=max_b-min_b;


   printf("\n\nEnter no of classes for variable 1 : "); scanf("%d",&n_a);
   printf("\nEnter no of classes for variable 2 : "); scanf("%d",&n_b);
   

   freq=(int **)malloc((n_a+1)*sizeof(int *));
   for(x=0;x<(n_a+1);x++)
    freq[x]=(int *)malloc((n_b+1)*sizeof(int));


   for(x=0;x<n_a+1;x++) 
   for(y=0;y<n_b+1;y++) 
   	freq[x][y]=0;



   for(x=0;x<num;x++)
	{
	ct1=(int)((a[x]-(min_a))*(n_a)/(ran_a));
	ct2=(int)((b[x]-(min_b))*(n_b)/(ran_b));
	freq[ct1][ct2]++;
	}

   for(x=0;x<n_a;x++) freq[x][n_b-1]+=freq[x][n_b];
   for(x=0;x<n_b;x++) freq[n_a-1][x]+=freq[n_a][x];


   freq[n_a-1][n_b-1]+=freq[n_a][n_b];

   for(x=0;x<n_a;x++)
   	{
   	printf("\n");
   	for (y=0;y<n_b;y++) printf("%3d ",freq[x][y]);
   	}

lbh1:

   clscreen();color=1;

   putchar(15);
   printf("\n\nEnter the angle of rotation in ° (clockwise) : ");scanf("%f",&angle_rot);   
   printf("\nEnter the angle of elevation in °  : ");scanf("%f",&angle_elev);   
   printf("\n\nDo you want perspective projection [N] ? ");ans=getche();
 

   angle_rot *= .0174533;
   angle_elev *= .0174533;

   cr=cos(angle_rot);
   sr=sin(angle_rot);

   ce=cos(angle_elev);
   se=sin(angle_elev);

   if((ans!='y')&&(ans!='Y'))ce=1;

   diff=(iy-20)/(n_b*cr+n_a*sr);

   adx=10;
   ady=n_a*diff*sr*se+10;


   cmax=0;
   ct1=ct2=0; 

   for (y=0;y<n_b;y++)
   for (x=0;x<n_a;x++)
      if(freq[x][y]>0)
   	if ((yProj(x,y,0,cr,sr,1,se)+freq[x][y])>cmax)
   		{
   		cmax=yProj(x,y,0,cr,sr,1,se)+freq[x][y];
   		ct1=x;
   		ct2=y;
   		}

   printf("\nMax freq : %d",freq[ct1][ct2]);

   scale=(iy-40-ady-yProj(ct1,ct2,0,cr,sr,1,se))/freq[ct1][ct2];

   printf("\nDo you want to reduce height [N] ?");
   ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	printf("\nBy how much ? ");scanf("%f",&factor);
	scale*=factor;
	}

   printf("\nWait...");

   for (y=0;y<n_b;y++)
   for (x=0;x<n_a;x++)
   	{
 	xx=diff*x;
   	yyy=diff*(n_b-y);
 	column(xx,yyy,scale*freq[x][y],diff,adx,ady,cr,sr,ce,se);
   	}


   show_output();


   printf("\nView from another point ? [N] ");ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	goto lbh1;
	}

   printf("\nDo you want another view ? [N] ");ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	free(freq);
	goto lbh2;
	}

   return;
   } 





void least_square(float *a, float *b, int num, char *st_a, char *st_b)
   {
   int k,x,y;
   int ans;
   float min_a,min_b,max_a,max_b,ran_a,ran_b;
   float alpha,beta,corab;

   min_a=max_a=a[1];
   min_b=max_b=b[1];
   for(k=0;k<num;k++)
		{
		if ( a[k] < min_a ) min_a=a[k]; else if ( a[k] > max_a ) max_a=a[k];
		if ( b[k] < min_b ) min_b=b[k]; else if ( b[k] > max_b ) max_b=b[k];
		}

   printf("\033[2J\033[H\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n    Variable 1       %12.5f   %12.5f",min_a,max_a);
   printf("\n    Variable 2       %12.5f   %12.5f\n\n",min_b,max_b);


   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of variable 1 : "); scanf("%f%f",&min_a,&max_a);
   	printf("\nEnter min and max of variable 2 : "); scanf("%f%f",&min_b,&max_b);
   	}


   ran_a=max_a-min_a;
   ran_b=max_b-min_b;


   clscreen();color=1;

   printf("\nDo you want scatter also ? [N]");ans=getche();

   printf("\nWait...");

   if ((ans=='y')||(ans=='Y'))
   {
   for (k=0;k<num;k++)
	{
	x=(a[k]-min_a)/ran_a*ix;
	y=(b[k]-min_b)/ran_b*iy;
	point(x,y);
	}
   }


   beta=covar(a,b,num)/var(a,num);
   alpha=a_mean(b,num)-beta*a_mean(a,num);

   x=iy/ran_b*(alpha-min_b+beta*min_a);
   y=iy/ran_b*(alpha-min_b+beta*(ran_a+min_a));

   line(0,x,ix,y);


   printf("\n\nIndependent Variable : \033[1m%s\033[0m",st_a);
   printf("\n                  Mean : %f",a_mean(a,num));
   printf("\n              Variance : %f",var(a,num));

   printf("\n\n  Dependent Variable : \033[1m%s\033[0m",st_b);
   printf("\n                  Mean : %f",a_mean(b,num));
   printf("\n              Variance : %f",var(b,num));

   printf("\n\n          Covariance : %f",covar(a,b,num));
   printf("\n\n     Estimated \033[1malpha\033[0m : %f",alpha);
   printf("\n       Estimated \033[1mbeta\033[0m  : %f",beta);

   corab=corr(a,b,num);

   printf("\n\n        Correlation : \033[1m%f\033[0m",corab);
   printf("\n\nCorrelation squared : \033[1m%f\033[0m",corab*corab);

   printf("\n\nPress anything to continue...");
   getche();

   show_output();

   printf("\n\nAppend to printable output file ? [Y] ");
   fflush(stdin);ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	fprintf(prtout,"\n\n OLS REGRESSION of  y : %s   on   x : %s\n\n",st_b,st_a);
	fprintf(prtout,"\n%9.4f",max_b);
	print(prtout);
	fprintf(prtout,"\n%9.4f",min_b);
	fprintf(prtout,"\n%9.4f",min_a);
	for(i=0;i<ix/8;i++)fprintf(prtout," ");
	fprintf(prtout,"%9.4f\n\n",max_a);
	fprintf(prtout,"\n\nIndependent Variable : \033[1m%s\033[0m",st_a);
	fprintf(prtout,"\n                  Mean : %f",a_mean(a,num));
	fprintf(prtout,"\n              Variance : %f",var(a,num));

	fprintf(prtout,"\n\n  Dependent Variable : \033[1m%s\033[0m",st_b);
	fprintf(prtout,"\n                  Mean : %f",a_mean(b,num));
	fprintf(prtout,"\n              Variance : %f",var(b,num));

	fprintf(prtout,"\n\n          Covariance : %f",covar(a,b,num));
	fprintf(prtout,"\n\n     Estimated \033[1malpha\033[0m : %f",alpha);
	fprintf(prtout,"\n       Estimated \033[1mbeta\033[0m  : %f",beta);

	fprintf(prtout,"\n\n        Correlation : \033[1m%f\033[0m",corab);
	fprintf(prtout,"\n\nCorrelation squared : \033[1m%f\033[0m",corab*corab);
	}


   return;
   }
   




/*


void ace(float *aa, float *bb, int num, char *st_a, char *st_b)
   {
   float *g,*f,*a,*b;
   int ans,ans1,e,k;
   float cor;


   a=(float*)malloc(num*sizeof(float));
   b=(float*)malloc(num*sizeof(float));
   g=(float*)malloc(num*sizeof(float));
   f=(float*)malloc(num*sizeof(float));

   for (e=0;e<num;e++)
   	{
   	a[e]=aa[e];
   	b[e]=bb[e];
   	g[e]=a[e];
   	f[e]=b[e];
   	}




   printf("\n\033[2J\033[3;1HNearest Neighbour ACE");
   printf("\n\n How many neighbours ?");scanf("%d",&k);
   ans1='n';
   while((ans1!='y')&&(ans1!='Y'))
   {

   nn(k,a,b,g,f,num);

   cor=corr(f,g,num);

   printf("\n\nCorrelation between transformed values : %f",cor);
   printf("\n\nWant to view results ? [Y] ");ans=getche();
   if((ans!='n')&&(ans!='N'))
   	{
	clscreen();color=1;
   	scatter(g,f,num,st_a,st_b);
	clscreen();color=1;
   	scatter(a,g,num,st_a,"_transformed");
	clscreen();color=1;
   	scatter(b,f,num,st_b,"_transformed");
   	}


   nn(k,b,a,f,g,num);

   cor=corr(f,g,num);

   printf("\n\nCorrelation between transformed values : %f",cor);
   printf("\n\nWant to view results ? [Y] ");ans=getche();
   if((ans!='n')&&(ans!='N'))
   	{
	clscreen();color=1;
   	scatter(g,f,num,st_a,st_b);
	clscreen();color=1;
   	scatter(a,g,num,st_a,"_transformed");
	clscreen();color=1;
   	scatter(b,f,num,st_b,"_transformed");
   	}

   printf("\n\nWant to Stop ? [N] ");ans1=getche();
   }


   return;
   }










void nn(int k,float *a,float *b,float *x,float *y,int num)
   {
   float *t;
   int e,kk,f;

   k/=2;

   t=(float *)malloc(num*sizeof(float));

   kwixort(a,b,x,y,0,num-1);

   for(e=0;e<num;e++)
   	{
   	kk=k;
   	if(e<k)kk=e;
   	else if(num-1-e<k)kk=num-1-e;

   	for(f=e-kk;f<=e+kk;f++)t[e]+=x[f];
   	t[e]/=(2*kk+1);
   	}


   for(e=0;e<num;e++)x[e]=t[e];

   standardise(x,num);
   standardise(y,num);
   return;
   }


*/



void  kwixort(float *a,float *b,float *x,float *y,int first,int last)
   {
   int right,left;
   int index;
   float temp;

   index=1;

   if(first>=last)return;
   left=first+1;right=last;
    
   while(index==1)
   	{
   	while(y[left]<=y[first]){left++;}
   	while(y[right]>y[first]){right--;} 
   
   	if(left>right)index=0;
   	else 
   	   {
   	   temp=y[left];y[left]=y[right];y[right]=temp;
   	   temp=x[left];x[left]=x[right];x[right]=temp;
   	   temp=a[left];a[left]=a[right];a[right]=temp;
   	   temp=b[left];b[left]=b[right];b[right]=temp;
   	   }
   	}


   temp=y[first];y[first]=y[right];y[right]=temp;
   temp=x[first];x[first]=x[right];x[right]=temp;
   temp=a[first];a[first]=a[right];a[right]=temp;
   temp=b[first];b[first]=b[right];b[right]=temp;


   kwixort(a,b,x,y,first,right-1);
   kwixort(a,b,x,y,left,last);
   return;
   }




void loc_lin(float *a, float *b, int num, char *st_a, char *st_b)
   {
					/* regress b on a */
   int k,x,y,ooy;
   int ans;
   float min_a,min_b,max_a,max_b,ran_a,ran_b;
   int k_num;
   float *kern_r;
   float h,fran,jjj,sk,skx,skxx,sky,skxy,k_k,temp;



   clscreen();color=1;


   printf("\033[2J\033[H\n  LOCALLY LINEAR KERNEL REGRESSION");

   printf("\n\nVariables : \033[1m1.%s\n            2.%s\033[0m",st_a,st_b);


   min_a=max_a=a[1];
   min_b=max_b=b[1];
   for(k=0;k<num;k++)
		{
		if ( a[k] < min_a ) min_a=a[k]; else if ( a[k] > max_a ) max_a=a[k];
		if ( b[k] < min_b ) min_b=b[k]; else if ( b[k] > max_b ) max_b=b[k];
		}

   printf("\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n    Variable 1       %12.5f   %12.5f",min_a,max_a);
   printf("\n    Variable 2       %12.5f   %12.5f\n\n",min_b,max_b);


   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of variable 1 : "); scanf("%f%f",&min_a,&max_a);
   	printf("\nEnter min and max of variable 2 : "); scanf("%f%f",&min_b,&max_b);
   	}

   ran_a=max_a-min_a;
   ran_b=max_b-min_b;


   kern_r=(float *)malloc(ix*sizeof(float));

   h=ran_a*.05;

   printf("\n\nThe range of the independent variable is %12.5f",ran_a);
   printf("\nThe default bandwidth is .05 of range .");
   printf("\nDo you want to enter your own bandwidth ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
	{
   	printf("\nEnter bandwidth proportion : "); scanf("%f",&h);
   	}

   h*=ran_a;
   fran = ran_a ;

   for(k=0;k<ix;k++) kern_r[k]=0;


   k_num=choose_kernel();

color=1;


   printf("\n\nDo you want scatter also ? [N]");ans=getche();

   printf("\n\nWait...");

   if ((ans=='y')||(ans=='Y'))
   {
   for (k=0;k<num;k++)
	{
	x=(a[k]-min_a)/fran*ix;
	y=(b[k]-min_b)/ran_b*iy;
	point(x,y);
	}
   }

   for (x=0;x<ix;x++)kern_r[x]=0;


   for (x=0;x<ix;x++)
   	{
   	jjj = min_a + x * fran / ix ;

	temp=sk=skx=skxx=sky=skxy=0;
	for(k=0;k<num;k++)
    	if ( fabs( (a[k]-jjj)/h ) < 1.0 )
   		{
   		k_k=fk(k_num,fabs( (a[k]-jjj)/h ));
   		sk+=k_k;
   		skx+=k_k*a[k];
   		skxx+=k_k*a[k]*a[k];
   		sky+=k_k*b[k];
   		skxy+=k_k*a[k]*b[k];
   		}

	temp=( (skx-jjj*sk)*skx - sk*(skxx-jjj*skx) );

	if(fabs(temp)<0.000001) kern_r[x]=0; else kern_r[x]= ( (skx-jjj*sk)*skxy - sky*(skxx-jjj*skx) ) / temp ;
   	}


color=1;

   ooy=( kern_r[0] - min_b) / ran_b * iy;

   for(k=1;k<ix;k++)
	if(kern_r[k]!=0)
	{
	y = ( kern_r[k] - min_b)/ran_b*iy;
	   if(kern_r[k-1]!=0)line(k-1,ooy,k,y);
	   else point(k,y);
	ooy=y;
	}

   show_output();

   return;
   }





   

void scatter_join(float *a ,float *b,int num, char *st_a, char *st_b)
   {
   int k,x,y,oox,ooy;
   int ans;
   float min_a,min_b,max_a,max_b,ran_a,ran_b;
   float *u1,*u2,*u3,*u4;


   u1=(float*)malloc(num*sizeof(float));
   u2=(float*)malloc(num*sizeof(float));
   u3=(float*)malloc(num*sizeof(float));
   u4=(float*)malloc(num*sizeof(float));

   for(k=0;k<num;k++)
	{
	u1[k]=a[k];
	u2[k]=u3[k]=u4[k]=b[k];
	}


   min_a=max_a=a[1];
   min_b=max_b=b[1];
   for(k=0;k<num;k++)
		{
		if ( a[k] < min_a ) min_a=a[k]; else if ( a[k] > max_a ) max_a=a[k];
		if ( b[k] < min_b ) min_b=b[k]; else if ( b[k] > max_b ) max_b=b[k];
		}

   printf("\033[2J\033[H\n\nThe minimum and maximum of the data are as follows : ");
   printf("\n    Variable 1       %12.5f   %12.5f",min_a,max_a);
   printf("\n    Variable 2       %12.5f   %12.5f\n\n",min_b,max_b);


   printf("\n\n    Variable 1  :  %s ",st_a);
   printf("\n    Variable 2  :  %s \n",st_b);


   printf("\nDo you want to enter your own limits ? [N]");


   ans=getche();
   if ( (ans=='y') || (ans=='Y'))
   	{
   	printf("\nEnter min and max of variable 1 : "); scanf("%f%f",&min_a,&max_a);
   	printf("\nEnter min and max of variable 2 : "); scanf("%f%f",&min_b,&max_b);
   	}


   clscreen();

   color=1;

   ran_a=max_a-min_a;
   ran_b=max_b-min_b;

   printf("\nWait...");

   kwixort(u2,u3,u4,u1,0,num-1);


   oox=( u1[0] - min_a) / ran_a * ix;
   ooy=( u2[0] - min_b) / ran_b * iy;

   for(k=1;k<num;k++)
	{
	x= ( u1[k] - min_a) / ran_a * ix;
	y= ( u2[k] - min_b) / ran_b * iy;
	   line(oox,ooy,x,y);
	ooy=y;
	oox=x;
	}


   show_output();


   printf("\n\nAppend to printable output file ? [Y] ");
   fflush(stdin);ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	fprintf(prtout,"\n\n Variable on y_axis  : %s  ",st_b);
	fprintf(prtout,"\n%9.4f",max_b);
	print(prtout);
	fprintf(prtout,"\n%9.4f",min_b);
	fprintf(prtout,"\n%9.4f",min_a);
	for(i=0;i<ix/8-8;i++)fprintf(prtout," ");
	fprintf(prtout,"  %9.4f\n\n",max_a);
	fprintf(prtout,"\n\n Variable on x_axis  : %s  ",st_a);
	}



   return;
   }


