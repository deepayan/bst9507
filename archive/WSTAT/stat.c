
#include "statistics.h"

main() 
   {

   float **data;
   char **var_names;
   int no_dat;
   int no_var;

   int x,y,i1,j1,k,l,ans,ans1,ans2,choice,choice1,c;
   char fname[20],name_a[20],name_b[20];
   float *a,*b;
   FILE *in,*out;



   initgraph();


   color=1;

   printf("\033[2J\033[H");
   printf("\nEnter no of variables : ");scanf("%d",&no_var);
   printf("\nEnter no of data : ");scanf("%d",&no_dat);
   printf("\n\nEnter the name of the input file:");scanf("%s",fname);
   in=fopen(fname,"r");

   printf("\n\n  You can specify a single file which may be used as an");  
   printf("\n  output file for all routines . This file may be directly");
   printf("\n  printed in a LA210 ( but not necessarily in a terminal).");
   printf("\n  In each routine , you will have the choice of appending ");
   printf("\n  the result of that routine to this file . You are required");
   printf("\n  to name this file now . You will have to give a name even");
   printf("\n  if you do not want any such file .Note that this does not ");
   printf("\n  involve any loss in generality ");

   printf("\n\n File: ");scanf("%s",fname);
   prtout=fopen(fname,"w");

   data=(float**)malloc(no_var*sizeof(float*));
   for(i1=0;i1<no_var;i1++)
   data[i1]=(float *)malloc(no_dat*sizeof(float));


   var_names=(char **)malloc(no_var*sizeof(char *));
   for(i1=0;i1<no_var;i1++)
   var_names[i1]=(char *)malloc(20*sizeof(char));

   a=(float *)malloc(no_dat*sizeof(float));
   b=(float *)malloc(no_dat*sizeof(float));

   fscanf(in,"%d",&no_var);
   fscanf(in,"%d",&no_dat);

   if(c>64)
   	{
   	for(j1=0;j1<no_var;j1++) fscanf(in,"%s",var_names[j1]);
   	}
   else for(j1=0;j1<no_var;j1++)
   	{
   	printf("Enter name of variable %d : ",j1);
	scanf("%s",var_names[j1]);
   	}


   for(i1=0;i1<no_dat;i1++)
   for(j1=0;j1<no_var;j1++)
	fscanf(in,"%f",&data[j1][i1]);

   fclose(in);





l1:



   clscreen();
   color=1;

   choice1=0;

   printf("\033[2J\033[H");

   printf("\n\n\n\n  ENTER YOUR CHOICE : ");
   printf("\n\n    ›7;1mU›0;7mnivariate›0m          ");
   printf("\n    ›1mB›0mivariate           ");
   printf("\n    Univariate ›1mS\033[0mummary         ");
   printf("\n    bi›1mV›0mariate summary       ");
   printf("\n    all ›1mH›0mistograms          ");
   printf("\n    all Scatter ›1mP›0mlots        ");
   printf("\n    e›1mX›0mit                ");

ll1:

   ans1=getche();
   if (ans1==13)ans1=choice1+1;

   switch(ans1)
	{
   case 307:case 308:

	if(ans1==307){choice1--;if(choice1<0)choice1=6;}
	else {choice1++;if(choice1>6)choice1=0;}

	printf("\033[H");
	printf("\n\n\n\n");

	if(choice1!=0)printf("\n\n    ›1mU›0mnivariate                  ");
	else {printf("\n\n    ›7;1mU›0;7mnivariate              ›0m");}

	if(choice1!=1)printf("\n    ›1mB›0mivariate                     ");
	else {printf("\n    ›7;1mB›0;7mivariate                 ›0m");}

	if(choice1!=2)printf("\n    Univariate ›1mS›0mummary            ");
	else {printf("\n    ›7mUnivariate ›1mS›0;7mummary   ›0m");}

	if(choice1!=3)printf("\n    bi›1mV›0mariate summary             ");
	else {printf("\n    ›7mbi›1mV›0;7mariate summary    ›0m");}

	if(choice1!=4)printf("\n    all ›1mH›0mistograms                ");
	else {printf("\n    ›7mall ›1mH›0;7mistograms       ›0m");}

	if(choice1!=5)printf("\n    all Scatter ›1mP›0mlots             ");
	else {printf("\n    ›7mall Scatter ›1mP›0;7mlots    ›0m");}

	if(choice1!=6)printf("\n    e›1mX›0mit                          ");
	else {printf("\n    ›7me›1mX›0;7mit                 ›0m");}

	goto ll1;


   case 'u':case 'U':case 1:

	printf("\033[2J\033[4;1H");
	printf("\n\n\n\nYou have %d variables",no_var);
   	for(j1=0;j1<no_var;j1++)
                   printf("\n  Variable %2d : %s",j1,var_names[j1]);

   	
	printf("\n\n  Which will be your variable ?");scanf("%d",&i1);
	for(x=0;x<no_dat;x++)
                {
                a[x]=data[i1][x];
                }

   	strcpy(name_a,var_names[i1]);
	transform(a,no_dat,name_a);

labu:
  	printf("\033[2J\033[H");

   	printf("\n\n\n\n  ENTER YOUR CHOICE : ");
   	printf("\n\n    \033[7;1mK\033[0;7mernel (Univariate)\033[0m	");
   	printf("\n    \033[1mH\033[0mistogram                ");
   	printf("\n    e\033[1mX\033[0mit                ");


	choice=0;

llabu:

	ans=getche();
	if (ans==13)ans=choice+1;

	switch(ans)
                {

                   case 307:case 308:

                if(ans==307){choice--;if(choice<0)choice=1;}
                else {choice++;if(choice>2)choice=0;}

                printf("\033[H");
                printf("\n\n\n\n");

                if(choice!=0)printf("\n\n    \033[1mK\033[0mernel (Univariate)                ");
                else {printf("\n\n    \033[7;1mK\033[0;7mernel (Univariate)           \033[0m");}

                if(choice!=1)printf("\n    \033[1mH\033[0mistogram                            ");
                else {printf("\n    \033[7;1mH\033[0;7mistogram                       \033[0m");}

                if(choice!=2)printf("\n    e\033[1mX\033[0mit                         ");
                else {printf("\n    \033[7me\033[1mX\033[0;7mit                       \033[0m");}

                goto llabu;

                case 'k':case 'K':case 1:kernel(a,no_dat,name_a);break;
                case 'h':case 'H':case 2:histogram(a,no_dat,name_a);break;
                }
	if ((ans!='x')&&(ans!='X')&&(ans!=2))goto labu;

	break;



   case 'b':case 'B':case 2:


	printf("›2J›4;1H");
	printf("\n\n\n\nYou have %d variables",no_var);
   	for(j1=0;j1<no_var;j1++)
                   printf("\n  Variable %2d : %s",j1,var_names[j1]);

	printf("\n\n  Which will be your first  variable ?");scanf("%d",&i1);
	printf("\n  Which will be your second variable ?");scanf("%d",&j1);
	for(x=0;x<no_dat;x++)
                {
                a[x]=data[i1][x];
                b[x]=data[j1][x];
                }

   	strcpy(name_a,var_names[i1]);
   	strcpy(name_b,var_names[j1]);
	transform(a,no_dat,name_a);
	transform(b,no_dat,name_b);


labb:

	printf("\033[2J\033[H");

   	printf("\n\n\n\n  ENTER YOUR CHOICE : ");
   	printf("\n\n    ›7mk›1mE›0;7mrnel (Bivariate)             ›0m");
   	printf("\n    ›1mS›0mcatter Plot");
   	printf("\n    Scatter Plot-›1mJ›0moined");
   	printf("\n    Ordinary ›1mL›0meast Square Regression");
   	printf("\n    ›1mB›0mivariate Histogram");
   	printf("\n    Kernel ›1mR›0megression");
/*   	printf("\n    ›1mA›0mCE");                                 */
   	printf("\n    Locally l›1mI›0mnear Smoothing");
   	printf("\n    su›1mM›0mmary");
   	printf("\n    e›1mX›0mit");



	choice=0;

llabb:

	ans=getche();
	if (ans==13)ans=choice+1;

	switch(ans)
                {

   case 307:case 308:

                if(ans==307){choice--;if(choice<0)choice=7;}
                else {choice++;if(choice>7)choice=0;}

                printf("\033[H");
                printf("\n\n\n\n");

                if(choice!=0) printf("\n\n    k›1mE›0mrnel (Bivariate)                        ");
                else {printf("\n\n    ›7mk›1mE›0;7mrnel (Bivariate)                 ›0m");}

                if(choice!=1)printf("\n    ›1mS›0mcatter Plot                           ");
                else {printf("\n    ›7;1mS›0;7mcatter Plot                              ›0m");}

                if(choice!=2)printf("\n    Scatter Plot-›1mJ›0moined                           ");
                else {printf("\n    ›7mScatter Plot-›1mJ›0;7moined                  ›0m");}

                if(choice!=3)printf("\n    Ordinary ›1mL›0meast Square Regression        ");
                else {printf("\n    ›7mOrdinary ›1mL›0;7meast Square Regression     ›0m");}

                if(choice!=4)printf("\n    ›1mB›0mivariate Histogram                       ");
                else {printf("\n    ›7;1mB›0;7mivariate Histogram                       ›0m");}

                if(choice!=5)printf("\n    Kernel ›1mR›0megression                          ");
                else {printf("\n    ›7mKernel ›1mR›0;7megression                    ›0m");}

/*                if(choice!=6)printf("\n    ›1mA›0mCE");
                else {printf("\n    ›7;1mA›0;7mCE›0m");}*/

                if(choice!=6)printf("\n    Locally l›1mI›0mnear Smoothing                ");
                else {printf("\n    ›7mLocally l›1mI›0;7mnear Smoothing             ›0m");}

                if(choice!=7)printf("\n    e›1mX›0mit                                	");
                else {printf("\n    ›7me›1mX›0;7mit                               	›0m");}


                goto llabb;

	case 'e':case 'E':case 1:
                kernel_2(a,b,no_dat,name_a,name_b);
                break;
	case 's':case 'S':case 2:
                scatter(a,b,no_dat,name_a,name_b);
                break;
	case 'j':case 'J':case 3:
                scatter_join(a,b,no_dat,name_a,name_b);
                break;
	case 'l':case 'L':case 4:
                least_square(a,b,no_dat,name_a,name_b);
                break;
	case 'b':case 'B':case 5:
                bivariate_histogram(a,b,no_dat,name_a,name_b);
                break;
	case 'r':case 'R':case 6:
                kern_regression(a,b,no_dat,name_a,name_b);
                break;
/*	case 'a':case 'A':case 7:
                ace(a,b,no_dat,name_a,name_b);
                break;                                 */
	case 'i':case 'I':case 7:
                loc_lin(a,b,no_dat,name_a,name_b);
                break;

                }
	if ((ans!='x')&&(ans!='X')&&(ans!=8))goto labb;


	break;



   case 's':case 'S':case 3:

	printf("›2J›4;1H");
	printf("\nUNIVARIATE SUMMARISATION");
	printf("\n\nEnter the filename < tt for terminal > : ");
	scanf("%s",fname);
	out=fopen(fname,"w");

	fprintf(out,"\nVariable               Name        Mean           Variance         s.d.");
   	for(j1=0;j1<no_var;j1++)
fprintf(out,"\n  %2d    %18s    %12.5f    %12.5f    %12.5f",j1,var_names[j1],a_mean(data[j1],no_dat),var(data[j1],no_dat),std_dev(data[j1],no_dat));

	fclose(out);
	break;


   case 'v':case 'V':case 4:bivariate_summary(data,no_dat,no_var,var_names);break;

   case 'h':case 'H':case 5:
	for(k=0;k<no_var;k++)
		{
		printf("\nDraw histogram of var %2d : %s ? [Y] ",k,var_names[k]);ans2=getche();  
		if((ans2!='n')&&(ans2!='N'))histogram(data[k],no_dat,var_names[k]);
		}
	break;


   case 'p':case 'P':case 6:
	for(k=0;k<no_var-1;k++)
	for(l=k+1;l<no_var;l++)
		{
		printf("\nDraw scatter of    %s (%2d)   and?     %s (%2d) [Y] ",var_names[k],k,var_names[l],l);ans2=getche();  
		if((ans2!='n')&&(ans2!='N'))scatter(data[k],data[l],no_dat,var_names[k],var_names[l]);
		}
	break;

   case 'x':case 'X':case 7:fclose(prtout);return;
   }


   goto l1;
}


