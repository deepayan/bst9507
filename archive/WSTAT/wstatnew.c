
     /* example-start menu itemfactory.c */

/*------a GTK menu example is being modified to upgrade wstat-------*/



#include <gtk/gtk.h>
#include <strings.h>
#include <stdio.h>

#define max_var 50



float **data;
char **var_names;
int no_dat;
int no_var;
int eff_no_dat;   /*   no of unmasked data  */
char *mask;














/* Obligatory basic callback */
static void print_hello( GtkWidget *w,
			 gpointer   data )
{
  g_message ("Hello, World!\n");
}




void get_new_file()
{
  int jij,x,y,i1,j1,k,l,ans,ans1,ans2,choice,choice1,c,id1,id2;
  float temp;
  FILE *in;

  char *fname=(char*)malloc(255*sizeof(char));
  char *infile=(char*)malloc(255*sizeof(char));

  g_message("\n\nEnter filename:");
  scanf("%s",infile);
  in=fopen(infile,"r");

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
   for(i1=0;i1<no_dat;i1++)mask[i1]=0;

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
   c=0;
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
   getchar();


   rewind(in);

   data=(float **)malloc(max_var*sizeof(float *));
   for(i1=0;i1<no_var;i1++)
   data[i1]=(float *)malloc((no_dat+6)*sizeof(float));

   var_names=(char **)malloc(max_var*sizeof(char *));
   for(i1=0;i1<no_var;i1++)
   var_names[i1]=(char *)malloc(20*sizeof(char));

   mask=(char*)malloc(no_dat*sizeof(char *));
   for(i1=0;i1<no_dat;i1++)mask[i1]=0;


   for(j1=0;j1<no_var;j1++)
   	sprintf(var_names[j1],"variable_%d",j1+1);


   for(i1=0;i1<no_dat;i1++)
   for(j1=0;j1<no_var;j1++)
	fscanf(in,"%f",&data[j1][i1]);

   fclose(in);


   }  /* normal data files  (col=no_var  row=no_dat)    */



   eff_no_dat=no_dat;
   //   for(j1=0;j1<no_var;j1++)minmax(data[j1]);



}







static GtkItemFactoryEntry menu_items[] = {
  { "/_File",         NULL,         NULL, 0, "<Branch>" },
  { "/File/_New",     "<control>N", get_new_file , 0, NULL },
  { "/File/e_Xit",     NULL, gtk_main_quit , 0, NULL },
  { "/_Options",      NULL, NULL ,  0, "<Branch>" }, 
  { "/Options/_Univariate",  NULL, NULL ,  0, "<Branch>" }, 
  { "/Options/Univariate/_Kernel",  NULL, NULL ,  0, NULL },
  { "/Options/Univariate/_Histogram",  NULL, NULL ,  0, NULL },
  { "/Options/_Bivariate",  NULL, NULL ,  0, "<Branch>" },
  { "/Options/Bivariate/_Kernel",  NULL, NULL ,  0, NULL },
  { "/Options/Bivariate/Scatter Plot",  NULL, NULL ,  0, NULL },
  { "/Options/Bivariate/Ordinary _Least Square",  NULL, NULL ,  0, NULL },
  { "/Options/Bivariate/_Histogram",  NULL, NULL ,  0, NULL },
  { "/Options/Bivariate/Kernel _Regression",  NULL, NULL ,  0, NULL },
  { "/Options/Bivariate/Locally L_inear Smoothing",  NULL, NULL ,  0, NULL },
  { "/Options/univariate _Summary",  NULL, NULL ,  0, NULL },
  { "/Options/bi_Variate summary",  NULL, NULL ,  0, NULL },
  { "/Options/all _Histograms",  NULL, NULL ,  0, NULL },
  { "/Options/all scatter _Plots",  NULL, NULL ,  0, NULL },
  { "/Options/Regr_Ession",  NULL, NULL ,  0, NULL },
  { "/Options/New _variables",  NULL, NULL ,  0, NULL },
  { "/Options/setup _Options",  NULL, NULL ,  0, NULL },
  { "/Options/set _Range",  NULL, NULL ,  0, NULL },
  { "/Options/Case Dele_tion",  NULL, NULL ,  0, NULL },
  { "/Options/save current _Data set",  NULL, NULL ,  0, NULL },
};




void get_main_menu( GtkWidget  *window,
		    GtkWidget **menubar )
{
  GtkItemFactory *item_factory;
  GtkAccelGroup *accel_group;
  gint nmenu_items = sizeof (menu_items) / sizeof (menu_items[0]);
  
  accel_group = gtk_accel_group_new ();
  
  item_factory = gtk_item_factory_new (GTK_TYPE_MENU_BAR, "<main>", 
				       accel_group);
  gtk_item_factory_create_items (item_factory, nmenu_items, menu_items, NULL);
  gtk_window_add_accel_group (GTK_WINDOW (window), accel_group);

  if (menubar)
    *menubar = gtk_item_factory_get_widget (item_factory, "<main>");
}



int main( int argc,char *argv[] )
{
  GtkWidget *window;
  GtkWidget *main_vbox;
  GtkWidget *menubar;
  
  gtk_init (&argc, &argv);
  window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
  gtk_signal_connect (GTK_OBJECT (window), "destroy", 
		      GTK_SIGNAL_FUNC (gtk_main_quit), 
		      "WM destroy");
  gtk_window_set_title (GTK_WINDOW(window), "Wstat");
  gtk_widget_set_usize (GTK_WIDGET(window), 300, 200);
  main_vbox = gtk_vbox_new (FALSE, 1);
  gtk_container_border_width (GTK_CONTAINER (main_vbox), 1);
  gtk_container_add (GTK_CONTAINER (window), main_vbox);
  gtk_widget_show (main_vbox);
  get_main_menu (window, &menubar);
  gtk_box_pack_start (GTK_BOX (main_vbox), menubar, FALSE, TRUE, 0);
  gtk_widget_show (menubar);
  gtk_widget_show (window);
  gtk_main ();
  
  return(0);
}









