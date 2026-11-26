/*  BROWSER.C  */



/* try to make this a function which returns a file .
   treat this as an independent program,including appropriate headers,
   and see if this works */

#include curses
#include stdlib
#include string
#include "getche.h"
#include "dir.c"


char* corresponding_dir_file(char *);
char* full_file_name(char *,char *);
char* full_dir_name(char *,char *);
char* mother_dir(char *);
char* result_of_browse(char *);

extern int line_editor(WINDOW*, int, int, char*, int, int);


char* corresponding_dir_file(char *directory_name)
   {
   char *ss,*dir_name;
   int last_dot,bracket,i;

   ss=(char*)malloc(255*sizeof(char));
   dir_name=(char*)malloc(255*sizeof(char));
   strcpy(dir_name,directory_name);
   i=0;

   while(dir_name[i]!=0)
   	{
   	if(dir_name[i]=='.')last_dot=i;
   	else if(dir_name[i]==']')bracket=i;
   	i++;
   	}

   dir_name[last_dot]=']';
   dir_name[bracket]='.';

   sprintf(ss,"%sdir",dir_name);
   return ss;
   }



char* full_file_name(char *dir_name,char *file_name)
   {
   char *ss;

   ss=(char*)malloc(255*sizeof(char));
   sprintf(ss,"%s%s",dir_name,file_name);
   return ss;
   }



char* full_dir_name(char *directory_name,char *name)
   {
   char *ss,*dir_name;
   int bracket,i;

   ss=(char*)malloc(255*sizeof(char));
   dir_name=(char*)malloc(255*sizeof(char));
   strcpy(dir_name,directory_name);
   i=0;

   while(dir_name[i]!=0)
   	{
   	if(dir_name[i]==']')bracket=i;
   	i++;
   	}

   dir_name[bracket]='.';

   sprintf(ss,"%s%s]",dir_name,name);
   return ss;
   }


char* mother_dir(char *directory_name)
   {
   char *ss,*dir_name;
   int last_dot,i;

   ss=(char*)malloc(255*sizeof(char));
   dir_name=(char*)malloc(255*sizeof(char));
   strcpy(dir_name,directory_name);
   i=0;
   last_dot=0;
   while(dir_name[i]!=0)
   	{
   	if(dir_name[i]=='.')last_dot=i;
   	i++;
   	}

   if(last_dot==0)return dir_name;

   dir_name[last_dot]=']';

   for(i=0;i<=last_dot;i++)ss[i]=dir_name[i];
   ss[last_dot+1]=0;
   return ss;
   }






char *result_of_browse(char *pwd)
{
DIR *d;
WINDOW *wfiles,*wdirs,*wcurdir,*message,*wext;
int cur_dir,start_dir, cur_file,start_file;
int count,ii,c1,c2,field,c3,c,len,loop,lens;
int f_t,d_t; /*running count of array size of files,dirs*/
int no_of_files,no_of_dirs;
char **files,**dirs;
char *dummy,*dum;
char *command;
char *extension;
int lenext,indext;
FILE *in,*com;

extension=(char*)malloc(50*sizeof(char*));
dummy=(char*)malloc(80*sizeof(char*));
dum=(char*)malloc(80*sizeof(char*));
files=(char**)malloc(1*sizeof(char*));
dirs=(char**)malloc(1*sizeof(char*));
files[0]=(char*)malloc(1*sizeof(char));
dirs[0]=(char*)malloc(1*sizeof(char));
f_t=d_t=1;

command=(char*)malloc(255*sizeof(char));

wcurdir=newwin(3,79,2,0);
wfiles=newwin(12,39,5,0);
wdirs=newwin(12,40,5,39);
wext=newwin(1,79,17,0);
message=newwin(5,79,18,0);

wmove(message,0,0);
wprintw(message,"\n Press CTRL-F/FIND to name new directory");
wprintw(message,"\n Press CTRL-P/REMOVE to go to mother directory");
wprintw(message,"\n Press CTRL-B/SELECT to specify file extensions");
wborder(message);
wrefresh(message);


wsetattr(wext,_REVERSE);
indext=0;
lenext=0;
sprintf(extension,"DAT");

for(;;)  /* infinite loop, ends by return; */
{

wclear(wfiles);wborder(wfiles);
wsetattr(wfiles,_REVERSE);
mvwaddstr(wfiles,0,1,"_Files:");
wclrattr(wfiles,_REVERSE);
wrefresh(wfiles);

wclear(wdirs);wborder(wdirs);
wsetattr(wdirs,_REVERSE);
mvwaddstr(wdirs,0,1,"_Directories:");
wclrattr(wdirs,_REVERSE);
wrefresh(wdirs);


f_t=d_t=0;
d=opendir(pwd);
while((dummy=readd(d))!=NULL)
   if(strncmp( 1+strrchr(dummy,'.'),"DIR",3)==0)d_t++;
   else if(indext==0)f_t++;
   else if(indext==1 && strncmp(1+strrchr(dummy,'.'),extension,lenext)==0)f_t++;
closedir(d);


free(files);
free(dirs);
files=(char**)malloc(f_t*sizeof(char*));
dirs=(char**)malloc(d_t*sizeof(char*));
for(ii=0;ii<f_t;ii++)files[ii]=(char*)malloc(80*sizeof(char));
for(ii=0;ii<d_t;ii++)dirs[ii]=(char*)malloc(40*sizeof(char));

no_of_files=0;
no_of_dirs=0;




d=opendir(pwd);
while((dummy=readd(d))!=NULL)
   if(strncmp(1+strrchr(dummy,'.'),"DIR",3)==0)
   	{
   	strcpy(dum,1+strrchr(dummy,']'));
	lens=strlen(dum)-strlen(strrchr(dum,'.'));
   	strncpy(dirs[no_of_dirs],dum,lens);
	dirs[no_of_dirs][lens]='\0';
   	no_of_dirs++;
   	}

   else if(indext==0)
   	{
   	sprintf(files[no_of_files],"%s\0",1+strrchr(dummy,']'));
   	no_of_files++;
   	}

   else if(indext==1&&strncmp(1+strrchr(dummy,'.'),extension,lenext)==0)
   	{
   	sprintf(files[no_of_files],"%s\0",1+strrchr(dummy,']'));
   	no_of_files++;
   	}
closedir(d);


for(ii=0;ii<10;ii++)
{
if(ii<no_of_dirs)
	{
	wmove(wdirs,ii+1,1);
	wprintw(wdirs,"%-38s",dirs[ii]);
	}
}


start_file=start_dir=0;   /*    file/dir from which display will start  */
cur_file=cur_dir=0;       /*    file/dir currently highlighted  */
field=0;   /* 0 files 1 dirs  */

wclear(wcurdir);
wmove(wcurdir,1,1);
wprintw(wcurdir,"_CurrentDir: %s",pwd);
wborder(wcurdir);
wrefresh(wcurdir);
wrefresh(wdirs);
c=1;

while(c!=RETURN&&c!=FIND&&c!=REMOVE&&c!=SELECT&&c!=''&&c!=''&&c!='')
   {
   if(c==LEFT||c==RIGHT||c==9)if(field==0)field=1;else field=0;

   if(field==0)
      {
      wrefresh(wdirs);
      if(no_of_files>0)
	{
   	if(c==UP)cur_file--;
	else if(c==DN)cur_file++;
	else if(c==PREV)cur_file-=9;
	else if(c==NEXT)cur_file+=9;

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
			wprintw(wfiles,"%-37s",files[start_file+ii]);
			wclrattr(wfiles,_REVERSE);
			}
		else 
			{
			wmove(wfiles,ii+1,1);
			wprintw(wfiles,"%-37s",files[start_file+ii]);
			}
		}
	   }
   	wrefresh(wfiles);
	wmove(wfiles,cur_file-start_file+1,1);
	wprintw(wfiles,"%-37s",files[cur_file]);
   	}
      }
   else if(field==1)
      {
      wrefresh(wfiles);
      if(no_of_dirs>0)
   	{
   	if(c==UP)cur_dir--;
	else if(c==DN)cur_dir++;
	else if(c==PREV)cur_dir-=9;
	else if(c==NEXT)cur_dir+=9;

   	if(cur_dir<0)cur_dir=0;else if(cur_dir>=no_of_dirs)cur_dir=no_of_dirs-1;
	if(no_of_dirs<11)start_dir=0;
   	else if(cur_dir<start_dir)start_dir=cur_dir;
	else if(cur_dir>start_dir+9)start_dir=cur_dir-9;

	for(ii=0;ii<10;ii++)
	   {
	   if(start_dir+ii<no_of_dirs)
		{
		if(start_dir+ii==cur_dir)
			{
			wmove(wdirs,ii+1,1);
			wsetattr(wdirs,_REVERSE);
			wprintw(wdirs,"%-38s",dirs[start_dir+ii]);
			wclrattr(wdirs,_REVERSE);
			}
		else 
			{
			wmove(wdirs,ii+1,1);
			wprintw(wdirs,"%-38s",dirs[start_dir+ii]);
			}
		}
	   }
   	wrefresh(wdirs);
	wmove(wdirs,cur_dir-start_dir+1,1);
	wprintw(wdirs,"%-38s",dirs[cur_dir]);
   	}
      }

   c=getche();
   }


if(c==RETURN)
   {
   if(field==0)
   	{
   	delwin(wfiles);
   	delwin(wdirs);
	delwin(message);
	delwin(wcurdir);
	delwin(wext);
   	return full_file_name(pwd,files[cur_file]);
   	}
   else if(field==1)strcpy(pwd,full_dir_name(pwd,dirs[cur_dir]));
   }
else if(c==''||c==REMOVE)strcpy(pwd,mother_dir(pwd));
else if(c==''||c==FIND)
   {
   wclear(wcurdir);
   wborder(wcurdir);
   wmove(wcurdir,1,1);
   wsetattr(wcurdir,_REVERSE);
   wprintw(wcurdir,"_NewDirectory:");
   wclrattr(wcurdir,_REVERSE);
   wrefresh(wcurdir);
   line_editor(wcurdir,1,16,pwd,60,250);
   }
else if(c==''||c==SELECT)
   {
   wclear(wext);wmove(wext,0,0);
   wprintw(wext,"_Extension [ leave blank to see all files] :");
   wrefresh(wext);
   line_editor(wext,0,45,extension,20,45);
   lenext=strlen(extension);
   if(strcmp(extension,"*")==0)lenext=0;
   if(lenext==0)indext=0;else indext=1;
   }


}/* end of for loop*/



return;
}







