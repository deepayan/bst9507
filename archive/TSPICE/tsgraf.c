/*TSGRAF.C*/
#include "global.h"


void point(int x,int y);
int get_color(int x,int y);
void line(int x1,int y1,int x2,int y2);
void border(void);
void print(FILE *pro);
void wclscreen(void);
void winitgraph(void);
void re_initgraph(void);
void drgraph_refined_nowait(char *vfile);
void wshow_output(void);
void wdrgraph(char *);
void plot_timeseries(data *D);
void plot_columndiagram(data *D);
void save_as_dgp(char *fln);    /* save as .dgp file  */
void save_as_bmp(char *fln);    /* save as .bmp file  */

char **opt;
int indopt;
/* int term_type; decl in global.h def 0 => VT320, 1=>statmath PC's */






void winitgraph(void) 
{
int i;
max_wd=800;
max_ht=800;
ix=540;
iy=120;
indopt=0;
yy=iy/6;
w_lenx=36;
w_leny=5;
w_begx=0;
w_begy=16;
term_type=0;
sclr_mode=0;
arr=(char **)malloc(max_wd*sizeof(char *));
for(i=0;i<max_wd;i++)
arr[i]=(char *)malloc(max_ht/6*sizeof(char));
for(i=0;i<6;i++) on[i]=1<<(5-i);
wclscreen();
return;
}









void point(int x,int y)
{
if ((x>0)&&(x<=ix)&&(y>0)&&(y<=iy)) 
	{
	y=iy-y-1;

	if (color==0) arr[x-1][y/6+1] &= ~on[5-y%6];
	if (color==1) arr[x-1][y/6+1] |= on[5-y%6];
	if (color==2) arr[x-1][y/6+1] ^= on[5-y%6];
	}
return;
}



int get_color(int x,int y)
{
char cccc;
int col=2; /* 2 means point out of screen */
if ((x>0)&&(x<=ix)&&(y>0)&&(y<=iy)) 
	{
	y=iy-y-1;
	cccc=arr[x-1][y/6+1]&on[5-y%6];
	if(cccc!=0)col=1; else col=0;
	}
return col;
}




void line(int x1,int y1,int x2,int y2)
{
int dx,dy,x,y,x_end,y_end,p,const1,const2,rx1,ry1,rx2,ry2;

dx=x1-x2;
dy=y1-y2;

if((dx*dy)>=0)
   {
   dx=abs(dx);
   dy=abs(dy);

   if(dx>=dy)
      {
      rx1=x1;
      rx2=x2;
      ry1=y1;
      ry2=y2;
      dx=abs(rx1-rx2);
      dy=abs(ry1-ry2);
      p=2*dy-dx;
      const1=2*dy;
      const2=2*(dy-dx);

      if(rx1>rx2)x=rx2,y=ry2,x_end=rx1;
      else x=rx1,y=ry1,x_end=rx2;

      point(x,y);

      while(x<x_end)
         {
         x++;
         if(p<0)p+=const1;
         else y++,p+=const2;

         point(x,y);
         }

      }                          /* end of slope < 1 */

   else

      {
      rx1=y1;
      rx2=y2;
      ry1=x1;
      ry2=x2;
      dx=abs(rx1-rx2);
      dy=abs(ry1-ry2);
      p=2*dy-dx;
      const1=2*dy;
      const2=2*(dy-dx);

      if(rx1>rx2)x=rx2,y=ry2,x_end=rx1;
      else x=rx1,y=ry1,x_end=rx2;

      point(y,x);

      while(x<x_end)
         {
         x++;
         if(p<0)p+=const1;
         else y++,p+=const2;

         point(y,x);
         }

      }                          /* end of slope < 1    */


   }                             /* end of if +ve slope */

else 

   {
   dx=abs(dx);
   dy=abs(dy);

   if(dx>=dy)
      {
      rx1= -x1;
      rx2= -x2;
      ry1=y1;
      ry2=y2;
      dx=abs(rx1-rx2);
      dy=abs(ry1-ry2);
      p=2*dy-dx;
      const1=2*dy;
      const2=2*(dy-dx);

      if(rx1>rx2)x=rx2,y=ry2,x_end=rx1;
      else x=rx1,y=ry1,x_end=rx2;

      point(-x,y);

      while(x<x_end)
         {
         x++;
         if(p<0)p+=const1;
         else y++,p+=const2;

         point(-x,y);
         }

      }                          /* end of slope < 1 */

   else

      {
      rx1=y1;
      rx2=y2;
      ry1= -x1;
      ry2= -x2;
      dx=abs(rx1-rx2);
      dy=abs(ry1-ry2);
      p=2*dy-dx;
      const1=2*dy;
      const2=2*(dy-dx);

      if(rx1>rx2)x=rx2,y=ry2,x_end=rx1;
      else x=rx1,y=ry1,x_end=rx2;

      point(-y,x);

      while(x<x_end)
         {
         x++;
         if(p<0)p+=const1;
         else y++,p+=const2;

         point(-y,x);
         }

      }                          /* end of slope < 1 */


   }  /* end of if +ve slope */

return;
}









void border(void)
{
line(1,1,ix-1,1);
line(ix-1,iy-1,ix-1,1);
line(ix-1,iy-1,1,iy-1);
line(1,1,1,iy-1);
return;
}






void print(FILE *pro)
{
int ans,c;
int nor,iii,jjj,i;

fprintf(pro,"\n \033P9q-!%do",ix+4);

for (jjj=1;jjj<=yy;jjj++) 
   {
   fprintf(pro,"-\n~~");
   for (iii=0;iii<ix;iii+=(nor-1)) 
	{
	nor=1;i=iii;
	for(c=arr[i][jjj];((arr[i][jjj]==c)&&(i+1<ix));i++){nor++;}

	if (nor>2) fprintf(pro,"!%d%c",nor-1,63+c);
	else fprintf(pro,"%c",63+c);

	if(nor==1)nor=2;
	}
   fprintf(pro,"~~");
   }

fprintf(pro,"-!%dB\033\\",ix+4);

} 





void wclscreen(void) 
{
int i,j;

/*
if(1==pop_message2("Do you want to clear screen ?","Yes","No") )return;;
*/

color=0;
for(i=0;i<=ix;i++)
for(j=0;j<=iy;j++)
  point(i,j);

return;
}





void re_initgraph(void)
{
WINDOW *grp;

grp=newwin(7,60,15,3);

wborder(grp);
wsetattr(grp,_REVERSE);
mvwaddstr(grp,1,1,"Enter pixel sizes (should be tiled by 15x12 boxes) ");
wrefresh(grp);
wclrattr(grp,_REVERSE);
wmove(grp,2,5);wprintw(grp,"x [<%4d]:",max_wd);wrefresh(grp);wscanw(grp,"%d",&ix);
wmove(grp,3,5);wprintw(grp,"y [<%4d]:",max_ht);wrefresh(grp);wscanw(grp,"%d",&iy);
delwin(grp);
yy=iy/6;

wclscreen();

return;
}





void drgraph_refined_nowait(char *vfile)
{
FILE *view;
char c_defn[96][32];
int sx,sy,ii,nx,ny,ci,jk,i;
int **flag;

flag=(int **)malloc((ix/15)*sizeof(int *));
for(i=0;i<(ix/15);i++)
 flag[i]=(int *)malloc((yy/2)*sizeof(int));


ci=0;

nx=ix/15;
ny=yy/2;


view=fopen(vfile,"w");

fprintf(view,"›2J›H");


	fprintf(view,"1;1;1;15;0;2;12;0{ @"); 

	for(sy=0;sy<ny;sy++)
 	for(sx=0;sx<nx;sx++)
	{

	   for(ii=0;ii<15;ii++)
		{
		c_defn[ci][ii]=63+arr[sx*15+ii][2*sy+1];
		c_defn[ci][ii+16]=63+arr[sx*15+ii][2*sy+2];
		}
		c_defn[ci][15]='/';
		c_defn[ci][31]='\0';


	   if (strcmp(c_defn[ci],"???????????????/???????????????")==0)
		{
		flag[sx][sy]=32;
	   	}
	   else
		{
		for( jk=0 ;  strcmp(c_defn[jk],c_defn[ci]) != 0  ; jk++) {;}
		flag[sx][sy]=_min(255,jk+161);

		if (flag[sx][sy]==255)flag[sx][sy]='?';

		if(jk==ci)
		   {
		   if (ci<95)fprintf(view,"\n%s;",c_defn[ci++]);
		   }

		}
	}

	fprintf(view,"œ");
	fprintf(view,"\033+ @\033|\033(0");

	fprintf(view,"\033[2J\033[H\033#6l");
	for(sx=0;sx<ix/15;sx++)fprintf(view,"q");
	fprintf(view,"k");

	for(sy=0;sy<ny;sy++)
	{
	fprintf(view,"\n\033#6x");
	for(sx=0;sx<nx;sx++) fprintf(view,"%c",flag[sx][sy]);
	fprintf(view,"x");
	}

	fprintf(view,"\n\033#6m");
	for(sx=0;sx<ix/15;sx++)fprintf(view,"q");
	fprintf(view,"j\n\033(B");
	fclose(view);



return;
}






void wshow_output(void)
   {
   int ans,k;
   char *vfile;
   FILE *out;
   WINDOW *qq;
   int def=1;

   say_prompt("Do you want to save this particular picture separately ? [N]");
   ans=getche();
   say_prompt("");
   if(ans!='y'&&ans!='Y')return;

   vfile=(char*)malloc(20*sizeof(char));

if(indopt==0)
   {
   indopt=1;
   opt=(char**)malloc(5*sizeof(char*));
   for(k=0;k<5;k++)opt[k]=(char*)malloc(60*sizeof(char));

   strcpy(opt[0],"e#Xit");
   strcpy(opt[1],"store in #Printable file");
   strcpy(opt[2],"store in sc#Reen typable file");
   strcpy(opt[3],"Save as .#DGP file");
   strcpy(opt[4],"Save as .#BMP file");
   }


   ans=0;
   qq=newwin(7,33,16,38);

   while((ans!='x')&&(ans!='X'))
   {
   ans=choose_option(qq,opt,5,&def);

   switch(ans)
   	{
   	case 'p':case 'P':

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		out=fopen(vfile,"w");
		print(out);
		fclose(out);
		break;

   	case 'r':case 'R': 

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		drgraph_refined_nowait(vfile);
		fflush(stdin);
		break;

   	case 'd':case 'D': 

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		save_as_dgp(vfile);
		break;

   	case 'b':case 'B': 

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		save_as_bmp(vfile);
		break;

   	}

   }

   free(vfile);
   delwin(qq);
   return;

   }








void wdrgraph(char *heading)
{
char **warr;
int wix,wiy,wyy;
WINDOW *graf_win;
char **c_defn;
int sx,sy,ii,nx,ny,ci,jk,x,y;
int **flag;
FILE*pr;

if(term_type==1) /* this might work for stat-math PC's, exptal */
   {
   move(3,3);
   pr=fopen("tt","w");
   print(pr);
   say_prompt("Press any key to continue...");
   refresh_screen();
   wshow_output();
   }

wix=15*w_lenx;
wiy=12*w_leny;
wyy=wiy/6;

warr=(char **)malloc(wix*sizeof(char *));
for(jk=0;jk<wix;jk++)warr[jk]=(char *)malloc(wyy*sizeof(char));

c_defn=(char **)malloc(96*sizeof(char *));
for(jk=0;jk<96;jk++)c_defn[jk]=(char *)malloc(33*sizeof(char));

for(sx=0;sx<wix;sx++)
for(sy=0;sy<wyy;sy++)
   {
   warr[sx][sy]=0;
   }


for(sx=0;sx<ix;sx++)
for(sy=0;sy<iy;sy++)
   {
   if(get_color(sx,sy)==1)
	{
	x=sx*wix/ix;
	y=sy*wiy/iy;
	y=wiy-y-1;

	if(x>0)warr[x-1][y/6+1] |= on[5-y%6];
	}
   }



if((wix>ix)||(wiy>iy))
{
for(x=0;x<wix;x++)
for(y=0;y<wiy;y++)
   {
   sx=x*ix/wix;
   sy=y*iy/wiy;

   if(get_color(sx,sy)==1)
	{
	sy=wiy-y-1;

	warr[x-1][sy/6+1] |= on[5-sy%6];
	}
   }
}






nx=wix/15;
ny=wyy/2;

flag=(int **)malloc(nx*sizeof(int *));
for(ci=0;ci<nx;ci++)
 {
 flag[ci]=(int *)malloc(ny*sizeof(int));
 for(ii=0;ii<ny;ii++)flag[ci][ii]=32;
 }

ci=0;

move(1,0);
refresh();

	printf("1;1;1;15;0;2;12;0{ @");

	for(sy=0;sy<ny;sy++)
 	for(sx=0;sx<nx;sx++)
	{

	   for(ii=0;ii<15;ii++)
		{
		c_defn[ci][ii]=63+warr[sx*15+ii][2*sy+1];
		c_defn[ci][ii+16]=63+warr[sx*15+ii][2*sy+2];
		}
		c_defn[ci][15]='/';
		c_defn[ci][31]='\0';



	   if (strcmp(c_defn[ci],"???????????????/???????????????")==0)
		{
		flag[sx][sy]=32;
	   	}
	   else
		{
		for( jk=0 ;  strcmp(c_defn[jk],c_defn[ci]) != 0  ; jk++) {;}
		flag[sx][sy]=_min(255,jk+161);

		if (flag[sx][sy]==255)flag[sx][sy]='?';

		if(jk==ci)
		   {
		   if(ci<93){printf("\n%s;",c_defn[ci]);ci++;}
		   }

		}
	}



	printf("œ");
	printf("+ @|");

graf_win=newwin(w_leny+2,w_lenx+2,w_begy,w_begx);

	wclear(graf_win);
	wrefresh(graf_win);
	wsetattr(graf_win,_BOLD);
	wmove(graf_win,0,0);
	wrefresh(graf_win);


	for(sy=0;sy<ny;sy++)
	for(sx=0;sx<nx;sx++)
	   if(flag[sx][sy]!=32)
		mvwaddch(graf_win,sy+1,sx+1,flag[sx][sy]);

	wborder(graf_win);


/*	wprintw(graf_win,"\033(0l");

	for(sx=0;sx<nx;sx++)wprintw(graf_win,"q");
	wprintw(graf_win,"k");

	for(sy=0;sy<ny;sy++)
	{
	wprintw(graf_win,"\nx");
	for(sx=0;sx<nx;sx++) waddch(graf_win,flag[sx][sy]);
	wprintw(graf_win,"x");
	}

	wprintw(graf_win,"\nm");
	for(sx=0;sx<nx;sx++)wprintw(graf_win,"q");
	wprintw(graf_win,"j\033(B");
*/




	wrefresh(graf_win);
	mvwaddstr(graf_win,w_leny+1,2,heading);
	wrefresh(graf_win);


/*say_prompt("Press any key to continue...");
getche();
*/

wshow_output();

/*
for(ci=0;ci<nx;ci++)free(flag[ci]);
free(flag);

for(ci=0;ci<96;ci++)free(c_defn[ci]);
free(c_defn);

for(jk=0;jk<wix;jk++)free(warr[jk]);
free(warr);
*/

delwin(graf_win);
return;
}








void plot_timeseries(data *D)  /* joins consecutive pts, puts line at 0 */
   {
   float minm,maxm,range;
   int ox,oy,nx,ny,num_points;
   int i;
   float *a;

   if(D->malloc_indicator!=1)return;

   wclscreen();
   minm=D->grafmin;
   maxm=D->grafmax;
   num_points=D->n;
   range=maxm-minm;


   if(range==0)
	{
	pop_message("uninteresting picture, not drawing...",1);
	return;
	}

   a=D->x;

   color=1;

   ox=2;
   oy=2+(int)((a[0]-minm)/range*(iy-12));

   for(i=1;i<num_points;i++)
   	{
   	nx=2+(int)(1.0*i/num_points*(ix-4));
   	ny=2+(int)((a[i]-minm)/range*(iy-12));
   	line(ox,oy,nx,ny);
   	ox=nx;oy=ny;
   	}

   oy=2+(int)((-minm)/range*(iy-12));
   line(2,oy,ix-2,oy);

   wdrgraph(D->name);
   return;

   }






void plot_columndiagram(data *D)   /* plots vertical lines around 0 */
   {
   float minm,maxm,range;
   int oy,nx,ny,num_points;
   int ans,i;
   float *a;

   if(D->malloc_indicator!=1)return;

   wclscreen();
   minm=D->grafmin;
   maxm=D->grafmax;
   num_points=D->n;
   range=maxm-minm;

   if(range==0)
	{
	pop_message("uninteresting picture, not drawing...",1);
	return;
	}

   a=D->x;

   color=1;

   oy=2+(int)((-minm)/range*(iy-12));
   for(i=0;i<num_points;i++)
   	{
   	nx=2+(int)(1.0*i/num_points*ix);
   	ny=2+(int)((a[i]-minm)/range*(iy-12));
   	line(nx,oy,nx,ny);
   	}

   wdrgraph(D->name);
   return;

   }




void save_as_dgp(char *fln)    /* save as .dgp file  */
   {
   FILE *sv;
   int i,c,ans,iii,jjj,nor;

   sv=fopen(fln,"w");
   if(sv!=NULL)
	{
	say_prompt("");
	wprintw(prompt,"allocated %s",fln);
	wrefresh(prompt);
	}

fprintf(sv,"%d  %d  %d\n",ix,iy,yy);

ans=0; /*works as a counter*/

for (jjj=1;jjj<=yy;jjj++)
for (iii=0;iii<ix;iii+=(nor-1))
	{
	nor=1;i=iii;
	for(c=arr[i][jjj];((arr[i][jjj]==c)&&(i+1<ix));i++){nor++;}
	if (nor>2)
		{
		fprintf(sv,"!%c%c%c",((nor-1)&127)+128,((nor-1)>>7)+128,63+c);
		ans+=4;
		}
	else
		{
		fprintf(sv,"%c",63+c);
		ans++;
		}
	if(ans>100)
		{
		fprintf(sv,"\n");
		ans=0;
		}
	if(nor==1)nor=2;
	}


   fclose(sv);

   return;
   }







void save_as_bmp(char *fln)    /* save as .bmp file  */
{
int nnt;
int type,fsize,res1,res2,offset,hsize,width,height,planes,bit_count,compression,image_size,xppm,yppm,color_used,color_imp;
int *green;
int c,k,x,y;
char fname[20];
int ii,jj,jjj,kk;
FILE *out;
double d;

green=(int*)malloc(16*sizeof(int));

height=iy;
width=((ix/32)+1)*32;
image_size=height*width/8;
planes=1;
bit_count=1;
hsize=40;
compression=0;
xppm=2925;
yppm=2925;
color_used=2;
color_imp=2;
offset=14+hsize+4*color_used;
fsize=14+hsize+4*color_used+image_size;

out=fopen(fln,"wb");

fputc('B',out);
fputc('M',out);

fputc(fsize,out);
fputc(fsize>>8,out);
fputc(fsize>>16,out);
fputc(fsize>>32,out);

fputc(0,out);
fputc(0,out);

fputc(0,out);
fputc(0,out);

fputc(offset,out);  
fputc(offset>>8,out);
fputc(offset>>16,out);
fputc(offset>>32,out);

fputc(hsize,out);  
fputc(hsize>>8,out);
fputc(hsize>>16,out);
fputc(hsize>>32,out);

fputc(width,out);
fputc(width>>8,out);
fputc(width>>16,out);
fputc(width>>32,out);

fputc(height,out);  
fputc(height>>8,out);
fputc(height>>16,out);
fputc(height>>32,out);

fputc(planes,out);
fputc(planes>>8,out);

fputc(bit_count,out);
fputc(bit_count>>8,out);

fputc(compression,out);
fputc(compression>>8,out);
fputc(compression>>16,out);
fputc(compression>>32,out);

fputc(image_size,out);
fputc(image_size>>8,out);
fputc(image_size>>16,out);
fputc(image_size>>32,out);

fputc(xppm,out);
fputc(xppm>>8,out);
fputc(xppm>>16,out);
fputc(xppm>>32,out);

fputc(yppm,out);
fputc(yppm>>8,out);
fputc(yppm>>16,out);
fputc(yppm>>32,out);

fputc(color_used,out);
fputc(color_used>>8,out);
fputc(color_used>>16,out);
fputc(color_used>>32,out);

fputc(color_imp,out);
fputc(color_imp>>8,out);
fputc(color_imp>>16,out);
fputc(color_imp>>32,out);


fputc(0,out);fputc(0,out);fputc(0,out);fputc(0,out);
fputc(255,out);fputc(255,out);fputc(255,out);fputc(0,out);



for(y=0;y<height;y++)
for(x=0;x<width;x+=8)
   {
   c=0;
   if(get_color(x,y)==1)c=128;
   if(get_color(x+1,y)==1)c|=64;
   if(get_color(x+2,y)==1)c|=32;
   if(get_color(x+3,y)==1)c|=16;
   if(get_color(x+4,y)==1)c|=8;
   if(get_color(x+5,y)==1)c|=4;
   if(get_color(x+6,y)==1)c|=2;
   if(get_color(x+7,y)==1)c|=1;

   fputc(c,out);
   }


return;

}





