
int choose_kernel(void)
   {
   WINDOW *win;
   char **opt;
   int k_num,k;
   int ans,choice;

   if(kernel_option!=INQ)return kernel_option;

   opt=(char**)malloc(7*sizeof(char*));
   for(k=0;k<7;k++)opt[k]=(char*)malloc(50*sizeof(char));

   win=newwin(9,15,7,8);
   wborder(win);


   strcpy(opt[0],"#Uniform");
   strcpy(opt[1],"#Triangular");
   strcpy(opt[2],"#Epanechnikov");
   strcpy(opt[3],"#Quartic");
   strcpy(opt[4],"tri#Weight");
   strcpy(opt[5],"#Cosine");
   strcpy(opt[6],"#Gaussian");

   ans=choose_option(win,opt,7);

   switch(ans)
	{
   	case 'u':case 'U':case 1:k_num=1;break;
   	case 't':case 'T':case 2:k_num=2;break;
   	case 'e':case 'E':case 3:k_num=3;break;
   	case 'q':case 'Q':case 4:k_num=4;break;
   	case 'w':case 'W':case 5:k_num=5;break;
   	case 'c':case 'C':case 6:k_num=6;break;
   	case 'g':case 'G':case 7:k_num=7;break;

	default:k_num=kernel_option;
	}

   delwin(win);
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






void histogram( float *a, char *st_a)
   {
   WINDOW *hh;
   float min_a,max_a,ran_a,l_a,u_a,r_a;
   int ans,luh2,luh1;
   int n_a,cmax,ct;
   int *freq;
   int x,y,x1,y1;
   float xxx,yyy;

   hh=newwin(22,79,1,0);

   l_a=a[no_dat];
   u_a=a[no_dat+1];
   r_a=a[no_dat+2];
   min_a=a[no_dat+3];
   max_a=a[no_dat+4];
   ran_a=a[no_dat+5];

   luh2=0;
   while(luh2==0)
   {
   wclear(hh);
   init_1(hh,"HISTOGRAM",a,st_a);

   n_a=no_dat/10;
   wmove(hh,7,1);wprintw(hh,"Enter no of classes[%d] : ",n_a);
   wrefresh(hh);
   wscanw(hh,"%d",&n_a);
   say_prompt("Wait");
   wrefresh(hh);

   freq=(int *)malloc((n_a+1)*sizeof(int));

   for(x=0;x<n_a+1;x++) 
   	freq[x]=0;


   for(x=0;x<no_dat;x++)
      if(mask[x]==OFF)
	{
	ct=(int)((a[x]-(min_a))*(n_a)/(ran_a));
	freq[ct]++;
	}

   freq[n_a-1]+=freq[n_a];

   cmax=0;

   wclear(prompt);wmove(prompt,0,0);
   for(x=0;x<n_a;x++)
	{
   	wprintw(prompt," %3d",freq[x]);
	if(cmax<freq[x])cmax=freq[x];
	}
   wrefresh(prompt);

   wclscreen();color=1;

   wmove(hh,9,1);
   wprintw(hh,"The max graduation in the freq axis is %d .",cmax);
   wrefresh(hh);
   ans='n';
   if(take_default==DFNO)
	{
	say_prompt("Do you want to change ? [N]");
	ans=getche();
	say_prompt("");
	}

   if((ans=='y')||(ans=='Y'))
	{
	say_prompt("Enter maximum frequency : ");
	wscanw(prompt,"%d",&cmax);
	say_prompt("");
	}

   say_prompt("Wait...");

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


   wdrgraph();


   if(out_file_opt==OFADD)ans='y';
   else if(out_file_opt==OFNOADD)ans='n';
   if(out_file_opt==OFINQ)
   {
   fflush(stdin);
   say_prompt("Append to printable output file ? [N]");
   ans=getche();
   say_prompt("");
   }
   if((ans=='y')||(ans=='Y'))
	{
	fprintf(prtout,"\n\nHISTOGRAM of    %s \n\nfreq = %d",st_a,cmax);
	print(prtout);
	fprintf(prtout,"\n%9.4f",min_a);
	for(i=0;i<ix/8;i++)fprintf(prtout," ");
fprintf(prtout,"%9.4f\n\nmean = %12.5f    var = %12.5f    std.dev = %12.5f  \n\n\n",max_a,a_mean(a),var(a),std_dev(a));
	}



   ans='n';
   luh2=1;
   if(take_default==DFNO)
	{
	say_prompt("Do you want another view ? [N]");
	ans=getche();
	say_prompt("");
	}

   if((ans=='y')||(ans=='Y'))
	{
	free(freq);
	luh2=0;
	}

   } /*end of while luh2*/

   delwin(hh);

   say_prompt("");

   return;
   } 






void kernel(float *a , char *st_a)
   {

   int ans,lke;
   int k,x,xx,bin,k_num;
   float *kern;
   float hh,min_a,max_a,ran_a,h;
   WINDOW *kk;
   float l_a,u_a,r_a;

   l_a=a[no_dat];
   u_a=a[no_dat+1];
   r_a=a[no_dat+2];
   min_a=a[no_dat+3];
   max_a=a[no_dat+4];
   ran_a=a[no_dat+5];

   if(ran_a!=(max_a-min_a))printf("\007error");
   if(r_a!=(u_a-l_a))printf("\007error");

   kk=newwin(22,79,1,0);

   hh=.1;

   kern=(float *)malloc(ix*sizeof(float));

   lke=0;
   while(lke==0)
   {
   color=1;

   wclear(kk);
   init_1(kk,"KERNEL",a,st_a);

   wmove(kk,5,2);
   wprintw(kk,"The default bandwidth is %6.3f of data range ",hh);
   wrefresh(kk);
   ans='n';
   if(take_default==DFNO)
	{
	say_prompt("Do you want to enter your own bandwidth ? [N]");
	fflush(stdin);
	ans=getche();
	say_prompt("");
	}

   if ( (ans=='y') || (ans=='Y'))
	{
   	mvwaddstr(kk,8,2,"Enter bandwidth : ");wrefresh(kk); wscanw(kk,"%f",&hh);
   	}

   h = hh*r_a ;   /*  how to enter choice of bandwidth ?  
                          absolute ? fraction of range ?
                          fraction of r_a or ran_a ?            */

   for(k=0;k<ix;k++) kern[k]=0;


   k_num=choose_kernel();


   if (k_num==7)
   	{

   	for(x=0;x<ix;x++)
   	{
   	for(k=0;k<no_dat;k++)
	   if(mask[k]==OFF)
   		{
   		kern[x]+=fk(k_num,(min_a+ran_a*x/ix-a[k])/h);
   		}
	kern[x]/=(eff_no_dat*h);
   	}

   	}

   else

   	{

   	bin=(int)(ix*h/ran_a);

   	for (k=0;k<no_dat;k++)
	    if(mask[k]==OFF)
   		{
   		xx=(int)( ix * (a[k] - min_a  ) / ran_a );
   		for (x=xx-bin;x<=xx+bin;x++)
           		if ((x>0)&&(x<ix)) 
			{
			kern[x]+=fk(k_num,( min_a + ran_a*x/ix  - a[k]) / h );
			}
      		}

   	for (x=0;x<ix;x++)kern[x]/=(eff_no_dat*h);
	}



   wplot_graph(kern,ix);



   if(out_file_opt==OFADD)ans='y';
   else if(out_file_opt==OFNOADD)ans='n';
   if(out_file_opt==OFINQ)
   	{
	fflush(stdin);
	say_prompt("Append to printable output file ? [N] ");
	ans=getche();
	say_prompt("");
   	}

   if(ans=='y'||ans=='Y')
	{
	fprintf(prtout,"\n\n KERNEL DENSITY ESTIMATE  of  %s \n\n",st_a);
	fprintf(prtout,"\n1");
	print(prtout);
	fprintf(prtout,"\n0");
	fprintf(prtout,"\n%9.4f",min_a);
	for(i=0;i<ix/8;i++)fprintf(prtout," ");
	fprintf(prtout,"%9.4f\n\n",max_a);
	}


   ans='n';
   lke=1;
   if(take_default==DFNO)
   	{
	fflush(stdin);
	say_prompt("Do you want another view [N] ? ");
	ans=getche();
	say_prompt("");
   	}


   if((ans=='y')||(ans=='Y'))
	{
	lke=0;
	}

   }    /*end of while lke==0*/

   delwin(kk);
   return;
   } 



