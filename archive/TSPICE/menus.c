/*MENUS.C*/
#include "global.h"


void init_menus();
void manual();
void about_authors();

void init_menus()
   {
   int k;

   aaa=(char**)malloc(12*sizeof(char*));
   for(k=0;k<12;k++)aaa[k]=(char*)malloc(40*sizeof(char));

   strcpy(aaa[0],"#Read data from Data File");
   strcpy(aaa[1],"#Simulation of ARMA models");
   strcpy(aaa[2],"#Compute ARMA model moments");
   strcpy(aaa[3],"#Difference/Transform");
   strcpy(aaa[4],"#Proceed with Analysis");
   strcpy(aaa[5],"#Modify Setup parameters");
   strcpy(aaa[6],"copy dataset into #New dataset");
   strcpy(aaa[7],"sa#Ve a dataset in a file");
   strcpy(aaa[8],"chec#K current status of a dataset");
   strcpy(aaa[9],"manua#L");
   strcpy(aaa[10],"#About the authors");
   strcpy(aaa[11],"e#Xit");

   bbb=(char**)malloc(10*sizeof(char*));
   for(k=0;k<10;k++)bbb[k]=(char*)malloc(30*sizeof(char*));

   strcpy(bbb[0],"#Time series plot");
   strcpy(bbb[1],"#ACF/PACF estimation");
   strcpy(bbb[2],"#Unit root tests");
   strcpy(bbb[3],"#Preliminary estimation");
   strcpy(bbb[4],"#MLE estimation");
   strcpy(bbb[5],"#Default sequence");
   strcpy(bbb[6],"e#Xit");

   ddd=(char**)malloc(3*sizeof(char*));
   for(k=0;k<3;k++)ddd[k]=(char*)malloc(40*sizeof(char));

   strcpy(ddd[0],"#Copy existing dataset to new dataset");
   strcpy(ddd[1],"#Difference/transform existing data");
   strcpy(ddd[2],"e#Xit");

   fff=(char**)malloc(7*sizeof(char*));
   for(k=0;k<7;k++)fff[k]=(char*)malloc(40*sizeof(char));

   strcpy(fff[0],"#Difference the series");
   strcpy(fff[1],"#Seasonal difference");
   strcpy(fff[2],"#Box-Cox transformation");
   strcpy(fff[3],"#Other transformations");
   strcpy(fff[4],"#Plot current series");
   strcpy(fff[5],"s#Tore current data");
   strcpy(fff[6],"e#Xit(without storing)");


   uuu=(char**)malloc(5*sizeof(char*));
   for(k=0;k<5;k++) uuu[k]=(char *)malloc(sizeof(char)*20);

   strcpy(uuu[0],"Case #1");
   strcpy(uuu[1],"Case #2");
   strcpy(uuu[2],"Case #3");
   strcpy(uuu[3],"Case #4");
   strcpy(uuu[4],"e#Xit");

 }









void manual()
   {
   char**list;
   int k,m;
   FILE *man=fopen("manual.txt","r");

   if(man==NULL)
   	{
   	pop_message("Manual not available");
   	return;
   	}

   m=200;   /*max lines in manual.txt */

   list=(char**)malloc(m*sizeof(char*));
   for(k=0;k<m;k++)
   	{
   	list[k]=(char*)malloc(70*sizeof(char));
   	fgets(list[k],68,man);
   	}

   scroll_message(list,m,16,70);
   for(k=0;k<m;k++)free(list[k]);
   free(list);
   return;
   }


void about_authors()
   {
   char**list;
   int k,m;
   FILE *auth=fopen("authors.txt","r");

   if(auth==NULL)
   	{
   	pop_message("Nothing much to say really,at least not yet. ");
   	return;
   	}

   m=100;

   list=(char**)malloc(m*sizeof(char*));
   for(k=0;k<m;k++)
   	{
   	list[k]=(char*)malloc(70*sizeof(char));
   	fgets(list[k],68,auth);
   	}

   scroll_message(list,m,16,70);
   for(k=0;k<m;k++)free(list[k]);
   free(list);
   return;
   }

