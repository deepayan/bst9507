/*TSPACK.C*/
#include "global.h"

main()
   {                                        
                                            
   int i,k,dfault,response=0;
   char*dirn=malloc(255*sizeof(char));
   char*ss=malloc(200*sizeof(char));
   WINDOW *menu;
   FILE *fl;

   initialise_ts_defaults();
   getcwd(dirn,255);

   dfault=0;

   menu=newwin(14,38,3,33);
   while(!(response=='X'&&0==pop_message2("Really Exit TSPACK ?","Yes","No")))
	{
	say_prompt("Choose option");
	response=choose_option(menu,aaa,12,&dfault);
	say_prompt("");
        switch(response)
	    {
            case 'R':read_tsdata_from_file(dirn);
		     if(ts_in_use>0)dfault=4;
		     break;
	    case 'S':simulate_ts_data();break;
	    case 'C':theoretical_models();break;
	    case 'D':difference_or_transform();break;
            case 'P':proceed_with_ts_analysis();break;
            case 'M':modify_ts_setup();break;
            case 'E':refresh_screen();break;
            case 'N':k=choose_data_set();
		     copy_to_newdataset(k);
		     break;

            case 'V':k=choose_data_set();
		     sprintf(ss,"%s",tseries[k]->X.name);
		     say_prompt("_File");
		     line_editor(prompt,0,6,ss,40,70);
		     fl=fopen(ss,"w");
		     for(i=0;i<tseries[k]->X.n;i++)
			fprintf(fl,"%g\n",tseries[k]->X.x[i]);
		     fclose(fl);
		     pop_message("Dataset saved",1);
		     say_prompt("");
		     break;

            case 'K':k=choose_data_set();
		     check_current_status(k);
		     break;

            case 'L':manual();break;
            case 'A':about_authors();break;
	    }
        }

   delwin(menu);
   endwin();
   }



