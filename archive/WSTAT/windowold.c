#include ctype

#include curses
#ifndef WINDOW_LOADED
#define WINDOW_LOADED  1

#include "getche.h"


void wborder(WINDOW *win)
   {
   wprintw(win,"\033(0");
   box(win,'x','q');
   mvwaddch(win,0,0,'l');
   mvwaddch(win,0,win->_max_x-1,'k');
   mvwaddch(win,win->_max_y-1,0,'m');
   mvwaddch(win,win->_max_y-1,win->_max_x-1,'j');
   wprintw(win,"\033(B");
   return;
   }

int choose_option(WINDOW *menu_1,char **list,int imax)
   {
   char **beg,*m,**end;
   int choice1,ans1,k,c,d;
   char*s=malloc(80*sizeof(char));

   beg=(char**)malloc(imax*sizeof(char*));
   m=(char*)malloc(imax*sizeof(char));
   end=(char**)malloc(imax*sizeof(char*));

   for(k=0;k<imax;k++)
	{
	beg[k]=(char*)malloc(25*sizeof(char));
	end[k]=(char*)malloc(25*sizeof(char));
	}


   for(k=0;k<imax;k++)
	{
	c=0;

	while(list[k][c]!='#') 
		{
		beg[k][c]=list[k][c];
		c++;
		}

	beg[k][c]=0;
	m[k]=list[k][c+1];
	d=0;

	while(list[k][d]!=0)
		{
		end[k][d]=list[k][c+d+2];d++;
		}

	end[k][c+d+2]=0;

	}




   choice1=0;ans1=0;

   for(;;)
   	{
   	wclear(menu_1);

   	for(k=0;k<imax;k++)
   	{
   	wmove(menu_1,k+1,1);
   	if(choice1==k)wsetattr(menu_1,_REVERSE);
   	waddstr(menu_1,beg[k]);
   	wsetattr(menu_1,_BOLD);
   	waddch(menu_1,m[k]);
   	wclrattr(menu_1,_BOLD);
   	waddstr(menu_1,end[k]);
   	waddstr(menu_1,"                                                      ");
   	if(choice1==k)wclrattr(menu_1,_REVERSE);
   	}

   	wborder(menu_1);
   	wrefresh(menu_1);

   	ans1=getche();

   	if (ans1==RETURN)return m[choice1];

   	for(k=0;k<imax;k++)
	    if(ans1<256)
		if(toupper(ans1)==toupper(m[k])) 
		   return m[k];


   	if(ans1==UP){choice1--;if(choice1<0)choice1=imax-1;}
   	else if(ans1==DN){choice1++;if(choice1>=imax)choice1=0;}

   	}/*end of for*/

   }



int choose_long(char **entry,int no_of_entry,int width)
{
WINDOW *went;
int cur_entry,start_entry,c,ii;

printf("[?4h");

went=newwin(12,width+2,5,70-width);

start_entry=0;   /*    entry/dir from which display will start  */
cur_entry=0;       /*    entry/dir currently highlighted  */

c=1;

while(c!=RETURN)
     {
      if(no_of_entry>0)
	{
   	if(c==UP)cur_entry--;
	else if(c==DN)cur_entry++;
	else if(c==PREV)cur_entry-=9;
	else if(c==NEXT)cur_entry+=9;

   	if(cur_entry<0)cur_entry=0;else if(cur_entry>=no_of_entry)cur_entry=no_of_entry-1;
	if(no_of_entry<11)start_entry=0;
   	else if(cur_entry<start_entry)start_entry=cur_entry;
	else if(cur_entry-9>start_entry)start_entry=cur_entry-9;

	wclear(went);
	wborder(went);
	for(ii=0;ii<10;ii++)
	   {
	   if(start_entry+ii<no_of_entry)
		{
		if(start_entry+ii==cur_entry)
			{
			wmove(went,ii+1,1);
			wsetattr(went,_REVERSE);
			wprintw(went,"%-80s",entry[start_entry+ii]);
			wclrattr(went,_REVERSE);
			}
		else 
			{
			wmove(went,ii+1,1);wprintw(went,"%-80s",entry[start_entry+ii]);
			}
		}
	   }
	wborder(went);
   	wrefresh(went);
	wmove(went,cur_entry-start_entry+1,1);     /* note : not being refreshed */
	wprintw(went,"%-28s",entry[cur_entry]);
   	}

    c=getche();
    }


delwin(went);
printf("[?4l");
return cur_entry;

}


#endif









