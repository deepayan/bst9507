
void set_range(void)
   {
   char **list;
   int k,ans;
   WINDOW *rr;

   list=(char**)malloc((no_var+1)*sizeof(char*));
   for(k=0;k<no_var;k++)
   	{
   	list[k+1]=(char*)malloc(80*sizeof(char));
   	sprintf(list[k+1],"%-15s %8g %8g %8g %8g",var_names[k],data[k][no_dat],data[k][no_dat+1],data[k][no_dat+3],data[k][no_dat+4]);
   	}

   list[0]=(char*)malloc(80*sizeof(char));
   sprintf(list[0],"EXIT");

   while( (ans=choose_long(list,no_var+1,55))  !=  0)
   	{
   	ans--;
   	rr=newwin(5,70,18,2);
	wmove(rr,1,0);
	waddstr(rr,"  minimum     : ");
	wprintw(rr,"%8g",data[ans][no_dat]);
	waddstr(rr,"  maximum     : ");
	wprintw(rr,"%8g",data[ans][no_dat+1]);

	wmove(rr,2,0);
	waddstr(rr," current lower bound : ");
	wsetattr(rr,_BOLD);
	wprintw(rr,"%8g",data[ans][no_dat+3]);
	wclrattr(rr,_BOLD);

	waddstr(rr,"  current upper bound : ");
	wsetattr(rr,_BOLD);
	wprintw(rr,"%8g",data[ans][no_dat+4]);
	wclrattr(rr,_BOLD);

   	mvwaddstr(rr,3,0,"Enter new bounds : ");
	wrefresh(rr);
   	wscanw(rr,"%f%f",&data[ans][no_dat+3],&data[ans][no_dat+4]);
   	data[ans][no_dat+5]=data[ans][no_dat+4]-data[ans][no_dat+3];
   	delwin(rr);

   	k=ans;
	sprintf(list[k+1],"%-15s %8g %8g %8g %8g",var_names[k],data[k][no_dat],data[k][no_dat+1],data[k][no_dat+3],data[k][no_dat+4]);
   	}

   }

