/*WINDOW.C*/

#include ctype
#include curses
#include "getche.h"

void wborder(WINDOW *win);
int choose_option(WINDOW *win,char **list,int imax,int *dfault);
int choose_long(char **entry,int no_of_entry,int height,int width);
void scroll_message(char **entry,int no_of_entry,int height,int width);
void choose_vector(char**files,float*val,int num);
int  line_editor( WINDOW *win, int w_y, int w_x, char *string, 
			int max_len, int max_charlen);
void refresh_screen();
void choose_mat();









void choose_mat(char*pr, float**val, int m, int n)
{
WINDOW *wfiles;
int cur_x,start_x;
int cur_y,start_y;
int ii,jj,c,mode;
int no_x,no_y;
char *valstr;

if(m<=0||n<=0)return;
valstr=(char*)malloc(40*sizeof(char*));
wfiles=newwin(12,70,5,10);


wclear(wfiles);wborder(wfiles);
wsetattr(wfiles,_REVERSE);
mvwaddstr(wfiles,0,1,"press CTRL-B when complete, CTRL-A to change dirn");
wclrattr(wfiles,_REVERSE);
wrefresh(wfiles);

no_x=m;
no_y=n;
start_x=0;
cur_x=0;
start_y=0;
cur_y=0;
mode=0;    /* mode=0 for left right field movement, 1 for up dn*/

c= -2;

while(c!=''&&c!=SELECT)
   {
   if(mode==1)
   	{
	if(c=='')mode=0;
   	else if(c==UP)cur_x--;
   	else if(c==PREV)cur_x-=9;
   	else if(c==NEXT)cur_x+=9;
   	else if(c==DN||c==RETURN)cur_x++;

   	if(cur_x<0)cur_x=0;else if(cur_x>=no_x)cur_x=no_x-1;
   	if(no_x<11)start_x=0;
   	else if(cur_x<start_x)start_x=cur_x;
   	else if(cur_x-9>start_x)start_x=cur_x-9;
	}


   else if(mode==0)
   	{
	if(c=='')mode=1;
   	else if(c==UP)cur_y--;
   	else if(c==PREV)cur_y-=9;
   	else if(c==NEXT)cur_y+=9;
   	else if(c==DN||c==RETURN)cur_y++;

   	if(cur_y<0)cur_y=0;else if(cur_y>=no_y)cur_y=no_y-1;
   	if(no_y<11)start_y=0;
   	else if(cur_y<start_y)start_y=cur_y;
   	else if(cur_y-9>start_y)start_y=cur_y-9;
	}


   for(ii=0;ii<10;ii++)
   for(jj=0;jj< 6;jj++)
   	{
	if(start_x+ii<no_x&&start_y+jj<no_y)
		{
		if(start_x+ii==cur_x&&start_y+jj==cur_y)
			{
			wmove(wfiles,ii+1,jj*10+1);
			waddstr(wfiles,"           ");
			}
		else 
			{
			wmove(wfiles,ii+1,jj*10+1);
			wprintw(wfiles,"%g",val[start_x+ii][start_y+jj]);
			}
		}
	}

   wrefresh(wfiles);
   sprintf(valstr,"%g",val[cur_x][cur_y]);
   c=line_editor(wfiles,cur_x-start_x+1, 10*(cur_y-start_y)+1,  valstr,10,30);
   sscanf(valstr,"%f",&val[cur_x][cur_y]);

   wmove(wfiles,  cur_x-start_x+1, 10*(cur_y-start_y)+1  );
   wprintw(wfiles,"%g",val[cur_x][cur_y]);

   }


free(valstr);
delwin(wfiles);
return;
}

















void refresh_screen()
   {
   WINDOW *wh=newwin(24,79,0,0);
   delwin(wh);
   return;
/* opens and then closes window covering whole screen.
   hopefully will re-format screen */
   }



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



int choose_option(WINDOW *menu_1,char **list,int imax, int *dfault)
/*                                dfault=starting no*/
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




   choice1=(*dfault);ans1=0;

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
   	waddstr(menu_1,"                                                                             ");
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


   	if(ans1==UP){choice1--;if(choice1<0)choice1=imax-1;*dfault=choice1;}
   	else if(ans1==DN){choice1++;if(choice1>=imax)choice1=0;*dfault=choice1;}

   	}/*end of for*/

   }








void scroll_message(char **entry,int no_of_entry,int height,int width)
{
WINDOW *went;
int cur_entry,start_entry,c,ii;

/*printf("\033[?4h");*/

if(height>15)height=15;
if(width>60)height=60;
went=newwin(height+2,width+2,10-height/2,35-width/2);

start_entry=0;   /*    entry from which display will start  */
cur_entry=height-3;       /*    entry currently highlighted  */

c=1;

while(c!=RETURN)
     {
      if(no_of_entry>0)
	{
   	if(c==UP)cur_entry--;
	else if(c==DN)cur_entry++;
	else if(c==PREV)cur_entry-=(height-1);
	else if(c==NEXT)cur_entry+=(height-1);

   	if(cur_entry<0)cur_entry=0;else if(cur_entry>=no_of_entry)cur_entry=no_of_entry-1;
	if(no_of_entry<height)start_entry=0;
   	else if(cur_entry<start_entry)start_entry=cur_entry;
	else if(cur_entry-height+1>start_entry)start_entry=cur_entry-height+1;

	wclear(went);
	wborder(went);
	for(ii=0;ii<height;ii++)
	   {
	   if(start_entry+ii<no_of_entry)
		wmove(went,ii+1,1);wprintw(went,"%-80s",entry[start_entry+ii]);
	   }
	wborder(went);
   	wrefresh(went);
   	}

    c=getche();
    }


delwin(went);
return;
}









int choose_long(char **entry,int no_of_entry,int height,int width)
{
WINDOW *went;
int cur_entry,start_entry,c,ii;

/*printf("\033[?4h");*/

went=newwin(height+2,width+2,11-height/2,39-width/2);

start_entry=0;   /*    entry from which display will start  */
cur_entry=0;       /*    entry currently highlighted  */

c=1;

while(c!=RETURN)
     {
      if(no_of_entry>0)
	{
   	if(c==UP)cur_entry--;
	else if(c==DN)cur_entry++;
	else if(c==PREV)cur_entry-=(height-1);
	else if(c==NEXT)cur_entry+=(height-1);

   	if(cur_entry<0)cur_entry=0;else if(cur_entry>=no_of_entry)cur_entry=no_of_entry-1;
	if(no_of_entry<height)start_entry=0;
   	else if(cur_entry<start_entry)start_entry=cur_entry;
	else if(cur_entry-height+1>start_entry)start_entry=cur_entry-height+1;

	wclear(went);
	wborder(went);
	for(ii=0;ii<height;ii++)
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
/*printf("[?4l");*/
return cur_entry;

}




void pop_message(char *message,int time)
   {
   int i;
   WINDOW *win;
   int len=strlen(message);
   if(len>70) len=70;
   win=newwin(5,len+4,9,(76-len)/2);
   wsetattr(win,_REVERSE);
   wclear(win);	
   mvwaddstr(win,2,2,message); 
   wrefresh(win);
   sleep(time);
   delwin(win);
   }



int pop_message2(char * message,char * oplt,char * oprt){
   int i,key=0,status=0;
   WINDOW *win;
   int len=strlen(message);
   int len_oprt=strlen(oprt);
   if(len>70) len=70;
   win=newwin(5,len+4,9,(76-len)/2);
   wsetattr(win,_REVERSE);
   wclear(win);	
   mvwaddstr(win,1,2,message); 

while(key!=RETURN)
    {
      if(key==RIGHT) status=1;
      if(key==LEFT) status=0;
if (status==0) {
                mvwaddstr(win,3,len-1-len_oprt,oprt);
                wclrattr(win,_REVERSE);
                mvwaddstr(win,3,2,oplt);
                wsetattr(win,_REVERSE);
               }
if (status==1) {mvwaddstr(win,3,2,oplt);
                wclrattr(win,_REVERSE);
                mvwaddstr(win,3,len-1-len_oprt,oprt);
                wsetattr(win,_REVERSE);
                }
wrefresh(win);      
key=getche();
}/* end of while */

delwin(win);
return(status);
}














void choose_vector(char**files,float*val,int num)
{
WINDOW *wfiles;
int cur_file,start_file;
int ii,c;
int no_of_files;
char *valstr;

if(num<=0)return;
valstr=(char*)malloc(40*sizeof(char*));
wfiles=newwin(12,60,5,10);


wclear(wfiles);wborder(wfiles);
wsetattr(wfiles,_REVERSE);
mvwaddstr(wfiles,0,1,"_Enter Values: press CTRL-B when complete");
wclrattr(wfiles,_REVERSE);
wrefresh(wfiles);

no_of_files=num;
start_file=0;   /*    file/dir from which display will start  */
cur_file=0;       /*    file/dir currently highlighted  */

c=100;

while(c!=''&&c!=SELECT)
   {

   if(c==UP)cur_file--;
   else if(c==PREV)cur_file-=9;
   else if(c==NEXT)cur_file+=9;
   else if(c==DN||c==RETURN)cur_file++;

   if(cur_file<0)cur_file=0;else if(cur_file>=no_of_files)cur_file=no_of_files-1;
   if(no_of_files<11)start_file=0;
   else if(cur_file<start_file)start_file=cur_file;
   else if(cur_file-9>start_file)start_file=cur_file-9;

   for(ii=0;ii<10;ii++)
   	{
	if(start_file+ii<no_of_files)
		{
		if(start_file+ii==cur_file)
			{
			wmove(wfiles,ii+1,1);
			wsetattr(wfiles,_REVERSE);
			wprintw(wfiles,"%-30s",files[start_file+ii]);
			wclrattr(wfiles,_REVERSE);
			waddstr(wfiles," =          ");
			}
		else 
			{
			wmove(wfiles,ii+1,1);
			wprintw(wfiles,"%-30s = %g",
				files[start_file+ii],val[start_file+ii]);
			}
		}
	}
   wrefresh(wfiles);
   sprintf(valstr,"%g",val[cur_file]);
   c=line_editor(wfiles,cur_file-start_file+1,34,valstr,10,30);
   sscanf(valstr,"%f",&val[cur_file]);

   wmove(wfiles,cur_file-start_file+1,1);

   wprintw(wfiles,"%-30s = %g",files[cur_file],val[cur_file]);

   }


free(valstr);
delwin(wfiles);
return;
}







int  line_editor( WINDOW *win, int w_y, int w_x, char *string, int max_len, int max_charlen)
   {
   int keypress,status;
   int cursor=strlen(string);
   int eff_len=max_len-3;
   int len,ind;
   int i, string_pos;
   
if(max_len+w_x>win->_max_x)return 0;

   status=0;

   while(status==0)
   	{
   	for(i=0;i<max_len;i++)mvwaddch(win,w_y,w_x+i,' ');

     if(cursor<max_charlen-4)
   	if(cursor>=eff_len)
   		{
   		mvwaddch(win,w_y,w_x,'{');
   		string_pos=cursor-eff_len+1;
   		
   		for(i=1;i<eff_len;i++)
   		   mvwaddch(win,w_y,w_x+i,string[string_pos+i]);

   		if(string[string_pos+i]!='\0')
   		   {
   		   mvwaddch(win,w_y,w_x+i,string[string_pos+i]);
   		   if(string[string_pos+i+1]!='\0')mvwaddch(win,w_y,w_x+max_len-2,'}');
   		   }

   		wmove(win,w_y,w_x+i-1);

   		}


   	else
   		{
   		ind=0;
   		len=strlen(string);
   		if(len>eff_len+1) {len=eff_len+1,ind=1;}

   		for(i=0;i<len;i++)mvwaddch(win,w_y,w_x+i,string[i]);
   		if(ind==1)
		   {
		   mvwaddch(win,w_y,w_x+max_len-2,'}');
		   }
   		wmove(win,w_y,w_x+cursor);
   		}

   	wrefresh(win);



   	len=strlen(string);
	fflush(stdin);
   	keypress=getche();
	if(keypress!=LT&&keypress!=RT&&keypress!=F12)
	   if(keypress>260||keypress<32||keypress==RETURN||keypress==ENTER)
		status=1;

   	switch(keypress)
   	   {
	   case F12:cursor=0;break;
   	   case LT:cursor--;if(cursor<0)cursor=0;break;
   	   case RT:cursor++;if(cursor>len)cursor=len;break;
   	   case DEL:if(cursor>0)
			{
			cursor--;
			for(i=cursor;i<len;i++)string[i]=string[i+1];
			string[len-1]='\0';
			break;
			}
   	   default: 
	   if(len>max_charlen-4)break;
   	   if((keypress>31&&keypress<127)||(keypress>160&&keypress<256))
   	      {
   	      string[len+1]='\0';
   	      for(i=len;i>cursor;i--)string[i]=string[i-1];
   	      string[cursor]=keypress;
	      cursor++;
   	      }
   	   break;
   	   }

	}


/*status=1*/

   return keypress;

   }


