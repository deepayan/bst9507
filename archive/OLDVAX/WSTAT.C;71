#include curses
 
FILE *prtout;

WINDOW *prompt;

float **data;
char **var_names;
int no_dat;
int no_var;
int eff_no_dat;   /*   no of unmasked data  */
char *mask;

char *dir_name;
extern char* result_of_browse(char*);

#include "[user.bst9507.headers]wstat.h"



main() 
   {

   int jij,x,y,i1,j1,k,l,ans,ans1,ans2,choice,choice1,c,id1,id2;
   char *fname,*infile;
   char **b1,**b2,**b3;
   float temp;
   FILE *in,*out;
   WINDOW *head,*menu_1,*menu_2;

   initialise_defaults();

   color=1;

   fname=(char*)malloc(255*sizeof(char));
   infile=(char*)malloc(255*sizeof(char));
   dir_name=(char*)malloc(255*sizeof(char));

   printf("[2J[H");

   getcwd(dir_name,255);

   strcpy(infile,result_of_browse(dir_name));
   printf("[2J");
   in=fopen(infile,"r");

   printf("\n\n  You can specify a single file which may be used as an");  
   printf("\n  output file for all routines . This file may be directly");
   printf("\n  printed in a LA210 ( but not necessarily in a terminal).");
   printf("\n  In each routine , you will have the choice of appending ");
   printf("\n  the result of that routine to this file . You are required");
   printf("\n  to name this file now . You will have to give a name even");
   printf("\n  if you do not want any such file .");

   printf("\n\n File: ");scanf("%s",fname);
   prtout=fopen(fname,"w");

   if(prtout==NULL)printf("\nCould not open output file");

/* USING  AN 'INTELLIGENT' PROCEDURE, DEPENDENT ON FILE FORMAT .
   CHECK APPLICABILITY*/

   id1=fgetc(in);
   id2=fgetc(in);

if((id1=='D')&&(id2=='S'))
   {
   fscanf(in,"%d",&no_var);
   fscanf(in,"%d",&no_dat);

   printf("\n%d   %d",no_var,no_dat);

   while((c=fgetc(in))<=40){printf("\nCHAR :%d %c",c,c);}

   rewind(in);fgetc(in);fgetc(in);

   data=(float **)malloc(max_var*sizeof(float *));
   for(i1=0;i1<no_var;i1++)
   data[i1]=(float *)malloc((no_dat+6)*sizeof(float));

   var_names=(char **)malloc(max_var*sizeof(char *));
   for(i1=0;i1<no_var;i1++)
   var_names[i1]=(char *)malloc(20*sizeof(char));

   mask=(char*)malloc(no_dat*sizeof(char *));
   for(i1=0;i1<no_dat;i1++)mask[i1]=OFF;

   fscanf(in,"%d",&no_var);
   fscanf(in,"%d",&no_dat);

   for(j1=0;j1<no_var;j1++)
   	if(c>64) fscanf(in,"%s",var_names[j1]);
   	else sprintf(var_names[j1],"variable_%d",j1+1);


   for(i1=0;i1<no_dat;i1++)
   for(j1=0;j1<no_var;j1++)
	fscanf(in,"%f",&data[j1][i1]);

   fclose(in);

   }  /*  files in DS format read */
else
   {
   c= 0;
   while(!feof(in)){fscanf(in,"%f",&temp);c++;}
   rewind(in);

   printf("\nThe first few lines of the data file :\n\n");

   for(j1=0;j1<10;j1++)
   	{
   	fgets(fname,255,in);
   	puts(fname);
   	}

   printf("\n\n\nEnter no of variables : ");
   scanf("%d",&no_var);

   printf("\nNo of data points : %f",c*1./no_var);
   no_dat=c/no_var;
   printf("\n\nPress any key to proceed...");
   getche();


   rewind(in);

   data=(float **)malloc(max_var*sizeof(float *));
   for(i1=0;i1<no_var;i1++)
   data[i1]=(float *)malloc((no_dat+6)*sizeof(float));

   var_names=(char **)malloc(max_var*sizeof(char *));
   for(i1=0;i1<no_var;i1++)
   var_names[i1]=(char *)malloc(20*sizeof(char));

   mask=(char*)malloc(no_dat*sizeof(char *));
   for(i1=0;i1<no_dat;i1++)mask[i1]=OFF;


   for(j1=0;j1<no_var;j1++)
   	sprintf(var_names[j1],"variable_%d",j1+1);


   for(i1=0;i1<no_dat;i1++)
   for(j1=0;j1<no_var;j1++)
	fscanf(in,"%f",&data[j1][i1]);

   fclose(in);


   }  /* normal data files  (col=no_var  row=no_dat)    */



   eff_no_dat=no_dat;


   for(j1=0;j1<no_var;j1++)minmax(data[j1]);

   printf("[2J");

   initscr();

   winitgraph();

   head=newwin(1,79,0,0);
   prompt=newwin(1,79,23,0);

   wsetattr(head,_REVERSE);
   wsetattr(prompt,_REVERSE);

   menu_1=newwin(15,31,2,1);

   b1=(char**)malloc(13*sizeof(char*));
   b2=(char**)malloc(3*sizeof(char*));
   b3=(char**)malloc(8*sizeof(char*));



   for(k=0;k<13;k++)b1[k]=(char*)malloc(50*sizeof(char));
   for(k=0;k<3;k++) b2[k]=(char*)malloc(50*sizeof(char));
   for(k=0;k<8;k++)b3[k]=(char*)malloc(50*sizeof(char));


   strcpy(b1[0],"#Univariate");
   strcpy(b1[1],"#Bivariate");
   strcpy(b1[2],"univariate #Summary");
   strcpy(b1[3],"bi#Variate summary");
   strcpy(b1[4],"all #Histograms");
   strcpy(b1[5],"all scatter #Plots");
   strcpy(b1[6],"Regr#Ession");
   strcpy(b1[7],"#New variables");
   strcpy(b1[8],"setup #Options");
   strcpy(b1[9],"set #Range");
   strcpy(b1[10],"#Case Deletion");
   strcpy(b1[11],"save current #Data set");
   strcpy(b1[12],"e#Xit");

   strcpy(b2[0],"#Kernel");
   strcpy(b2[1],"#Histogram");
   strcpy(b2[2],"e#Xit");

   strcpy(b3[0],"k#Ernel (bivariate)");
   strcpy(b3[1],"#Scatter Plot");
   strcpy(b3[2],"Scatter Plot-#Joined");
   strcpy(b3[3],"Ordinary #Least square");
   strcpy(b3[4],"#Bivariate histogram");
   strcpy(b3[5],"Kernel #Regression");
   strcpy(b3[6],"Locally l#Inear smoothing");
   strcpy(b3[7],"e#Xit");


   ans1=0;

while((ans1!='x')&&(ans1!='X'))
   {

   wclear(head);wmove(head,0,0);
   wprintw(head,"_file:%-30s   _variables:%3d   _dataPoints:%3d",1+strrchr(infile,']'),no_var,eff_no_dat);
   wrefresh(head);

   say_prompt("Use   ARROW    keys to choose,   RETURN    to select. ");
   ans1=choose_option(menu_1,b1,13);
   say_prompt("");

   switch(ans1)
	{
	case 'u':case 'U':case 1:

	say_prompt("Use   ARROW  keys to choose variable,   RETURN    to select.");
	i1=choose_long(var_names,no_var,28);
	say_prompt("");

	menu_2=newwin(5,23,2,33);

	ans=0;
	while((ans!='x')&&(ans!='X'))
	{
	say_prompt("");
	ans=choose_option(menu_2,b2,3);
	switch(ans)
                {
                case 'k':case 'K':case 1: kernel(data[i1],var_names[i1]); break;
                case 'h':case 'H':case 2: histogram(data[i1],var_names[i1]); break;
                }
	}
	delwin(menu_2);
	break;


	case 'b':case 'B':case 2:

	say_prompt("Use   ARROW  keys to choose variable X,   RETURN    to select.");
	i1=choose_long(var_names,no_var,28);
	say_prompt("");

	say_prompt("Use   ARROW  keys to choose variable Y,   RETURN    to select.");
	j1=choose_long(var_names,no_var,28);
	say_prompt("");

	menu_2=newwin(10,35,2,33);
	ans=0;
	
	while((ans!='x')&&(ans!='X'))
	{
	say_prompt("Use   ARROW  keys to choose ,   RETURN    to select.");
	ans=choose_option(menu_2,b3,8);
	say_prompt("");

	switch(ans)
                {
		case 'e':case 'E':case 1:
                kernel_2(data[i1],data[j1],var_names[i1],var_names[j1]);
                break;
		case 's':case 'S':case 2:
                scatter(data[i1],data[j1],var_names[i1],var_names[j1]);
                break;
		case 'j':case 'J':case 3:
                scatter_join(data[i1],data[j1],var_names[i1],var_names[j1]);
                break;
		case 'l':case 'L':case 4:
                least_square(data[i1],data[j1],var_names[i1],var_names[j1]);
                break;
		case 'b':case 'B':case 5:
                bivariate_histogram(data[i1],data[j1],var_names[i1],var_names[j1]);
                break;
		case 'r':case 'R':case 6:
                kern_regression(data[i1],data[j1],var_names[i1],var_names[j1]);
                break;
		case 'i':case 'I':case 7:
                loc_lin(data[i1],data[j1],var_names[i1],var_names[j1]);
                break;

                }

	}

   	delwin(menu_2);
	break;


   case 's':case 'S':case 3:

   	menu_2=newwin(22,79,1,0);
   	wborder(menu_2);
   	mvwaddstr(menu_2,1,1,"UNIVARIATE SUMMARISATION");

	mvwaddstr(menu_2,3,1,"Variable               Name        Mean           Variance         s.d.");
   	for(j1=0;j1<no_var;j1++)
   	{
wmove(menu_2,j1+5,1);
wprintw(menu_2,"  %2d    %18s    %12.5f    %12.5f    %12.5f",j1,var_names[j1],a_mean(data[j1]),var(data[j1]),std_dev(data[j1]));
   	}
	wborder(menu_2);wrefresh(menu_2);




	if(out_file_opt==OFADD)choice='y';
	else if(out_file_opt==OFNOADD)choice='n';
	if(out_file_opt==OFINQ)
	{
   	say_prompt("Append to printable output file ? [N]");
	choice=getche();
	say_prompt("");
	}

   	if(choice=='y'||choice=='Y')
   	{
	fprintf(prtout,"\nVariable               Name        Mean           Variance         s.d.");
   	for(j1=0;j1<no_var;j1++)
fprintf(prtout,"\n  %2d    %18s    %12.5f    %12.5f    %12.5f",j1,var_names[j1],a_mean(data[j1]),var(data[j1]),std_dev(data[j1]));
   	}

   	say_prompt("Store in some other file ? [N]");
   	choice=getche();
	say_prompt("");

   	if((choice=='y')||(choice=='Y'))
   	{
	wclear(prompt);wmove(prompt,0,0);
   	wprintw(prompt,"_File: ");
	wrefresh(prompt);
	wscanw(prompt,"%s",fname);
	out=fopen(fname,"w");
	fprintf(out,"\nVariable               Name        Mean           Variance         s.d.");
   	for(j1=0;j1<no_var;j1++)
fprintf(out,"\n  %2d    %18s    %12.5f    %12.5f    %12.5f",j1,var_names[j1],a_mean(data[j1]),var(data[j1]),std_dev(data[j1]));
	fclose(out);
   	}

	say_prompt("");

	delwin(menu_2);
	break;


   case 'v':case 'V':case 4:bivariate_summary(data,var_names);break;

   case 'h':case 'H':case 5:
	for(k=0;k<no_var;k++)
		{
   		wclear(prompt);wmove(prompt,0,0);
   		wprintw(prompt,"Draw histogram of var %2d : %20s ? [Y]",k,var_names[k]);
   		wrefresh(prompt);
   		ans2=getche();
  
		if((ans2!='n')&&(ans2!='N'))histogram(data[k],var_names[k]);
		}

	say_prompt("");

	break;


   case 'p':case 'P':case 6:
	for(k=0;k<no_var-1;k++)
	for(l=k+1;l<no_var;l++)
		{
   		wclear(prompt);wmove(prompt,0,0);
   		wprintw(prompt,"Draw scatter of %s (%2d) and %s (%2d) ? [Y]",var_names[k],k,var_names[l],l);
   		wrefresh(prompt);

   		ans2=getche();  

		if((ans2!='n')&&(ans2!='N'))scatter(data[k],data[l],var_names[k],var_names[l]);
		say_prompt("");
		}

	say_prompt("");

	break;




   case 'e':case 'E':case 7:
	lm_analysis();
   	break;



   case 'n':case 'N':case 8:
	new_variables();
   	break;

   case 'o':case 'O':case 9:

	modify_setup();
   	break;

   case 'r':case 'R':case 10:
	set_range();
   	break;


   case 'c':case 'C':case 11:
	set_mask();
   	break;


   case 'd':case 'D':case 12:

	save_data_set();
   	break;



   }


}


fclose(prtout);printf("[?25h");


}




