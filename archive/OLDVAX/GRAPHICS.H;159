


#include string
#include math
#include stdlib
#define max(a,b) ((a>b)?a:b)
#define min(a,b) ((a<b)?a:b)

#include "[user.bst9507.headers]getche.h"
#include "[user.bst9507.headers]window.h"

#define CLALW 1
#define CLINQ 0
#ifndef DFNO
#define DFNO 0
#define DFYES 1
#endif

char **arr;
char on[6];
int color;
int w_lenx,w_leny,w_begx,w_begy;
FILE *out;
char File1[10],File2[10],d[1];
int i,j,ix,iy,yy;
int max_wd,max_ht;

int sclr_mode,default_mode;


void point( int, int);
int get_color( int, int);
void line( int, int, int, int);
void load( int, int, int, int);
void triangle( int, int, int, int, int, int);
void border( void);
void scrprint( void);
void getfile( void);
void print( FILE*);
void clscreen( void); 
void wclscreen( void); 
void initgraph( void);
void abs_clscreen( void); 
void winitgraph( void);
void re_initgraph( void);
void drgraph( void);
void wdrgraph(void);
void drgraph_refined(char *);
void drgraph_refined_nowait(char *);
void plot_graph( float *, int);
void wplot_graph( float *, int);
void column( int, int, int, float, int, int, float, float, float, float);
int  xProj( int, int, int, float, float, float, float);
int  yProj( int, int, int, float, float, float, float);
void plot_graph_2( float **, int , int );
void wplot_graph_2( WINDOW*, float **, int , int );
void show_output(void);
void wshow_output(void);
void save_pix(char *fln);    /* save as .dgp file  */
void save_as_bmp(char *fln);    /* save as .bmp file  */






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
char ccc;
int col=2; /* 2 means point out of screen */
if ((x>0)&&(x<=ix)&&(y>0)&&(y<=iy)) 
	{
	y=iy-y-1;
	ccc=arr[x-1][y/6+1]&on[5-y%6];
	if(ccc!=0)col=1; else col=0;
	}
return col;
}


/* replaced by  bresenham's algorithm


void line(int x1,int y1,int x2,int y2)
{
int isgny,isgnx,isgnk,x,y,k1,k2,i;


if ((x1==x2)&&(y1==y2)) 
	{
	point(x1,y1);
	return;
	}


if (x1==x2) 
	{
	isgny=(y2-y1)/abs(y2-y1);
	for(i=y1;i!=y2;i=i+isgny) point(x1,i);
	}
   else {
	isgnx=(x2-x1)/abs(x2-x1);
	for (x=x1;x!=x2;x=x+isgnx) 
		{
		k1=(int)((y1-y2)*x/(x1-x2))+((x1*y2-x2*y1)/(x1-x2));
		k2=(int)((y1-y2)*(x+1)/(x1-x2))+((x1*y2-x2*y1)/(x1-x2));

		if (k1==k2)  point(x,k1);
		else {
	           isgnk=(k2-k1)/abs(k2-k1);
	           for (y=k1;y!=k2;y=y+isgnk) point(x,y);
		      }

		}

	}

return;
}
*/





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









void triangle(int x1,int y1,int x2,int y2,int x3,int y3)
{
int x,y,a,b,xMax,yMax,xMin,yMin;

line(x1,y1,x2,y2);
line(x1,y1,x3,y3);
line(x3,y3,x2,y2);


xMin=min(x1,min(x2,x3));
xMax=max(x1,max(x2,x3));
yMin=min(y1,min(y2,y3));
yMax=max(y1,max(y2,y3));

for (y=yMin;y<=yMax;y++)
for (x=xMin;x<=xMax;x++)

if ((x>1)&&(x<ix)&&(y>1)&&(y<iy)) 
	{
	a=abs(x*(y2-y3)+x2*(y3-y)+x3*(y-y2)) ;
	a=a+abs(x1*(y-y3)+x*(y3-y1)+x3*(y1-y)) ;
	a=a+abs(x1*(y2-y)+x2*(y-y1)+x*(y1-y2)) ;

	b=abs(x1*(y2-y3)+x2*(y3-y1)+x3*(y1-y2)) ;
	if (a==b) point(x,y);
	}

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









void load( int x, int y, int row, int col)
{
int ii;
FILE *vout;
char ouname[30];

printf("\nfile[give 'tt' to print to screen]: ");
scanf("%s",ouname);

vout=fopen(ouname,"w");

fprintf(vout,"1;1;1;15;1;2;12;0{ @\n");

for(i=y;i<y+20;i+=2) 
   for(j=0;j<9;j++) 
	{
	   for(ii=x+15*j;ii<x+15*(j+1);ii++)  fprintf(vout,"%c",63+arr[ii][i+1]);
	   fprintf(vout,"/");
	   for(ii=x+15*j;ii<x+15*(j+1);ii++)  fprintf(vout,"%c",63+arr[ii][i+2]);
	   fprintf(vout,";\n");
	}

fprintf(vout,"œ");

fprintf(vout,"+ @|[H");


   for(i=0;i<row;i++) fprintf(vout,"\n");
	for (i=0;i<90;i++)
	{
	if (i%9==0)
		{ 
		fprintf(vout,"\n");
		for(j=0;j<col;j++) fprintf(vout," ");
		fprintf(vout,"#6");
		}
	fprintf(vout,"%c",161+i);
	}



putchar(15);
return;
}




/*   no storage option version 



void load( int x, int y, int row, int col)
{
int ii;

printf("1;1;1;15;1;2;12;0{ @\n");

for(i=y;i<y+20;i+=2) 
   for(j=0;j<9;j++) 
	{
	   for(ii=x+15*j;ii<x+15*(j+1);ii++)  printf("%c",63+arr[ii][i+1]);
	   printf("/");
	   for(ii=x+15*j;ii<x+15*(j+1);ii++)  printf("%c",63+arr[ii][i+2]);
	   printf(";\n");
	}

printf("œ");

printf("+ @|[H");


   for(i=0;i<row;i++) printf("\n");
	for (i=0;i<90;i++)
	{
	if (i%9==0)
		{ 
		printf("\n");
		for(j=0;j<col;j++) printf(" ");
		printf("#6");
		}
	printf("%c",161+i);
	}



putchar(15);
return;
}


*/



void scrprint(void)
{
int aa,bb;
int ans;
start:
printf("\033[2J\033H\n\n\n");
printf(" The whole screen is %d x %d ",ix,iy);
printf("\nEnter the coordinates : ");
scanf("%d%d",&aa,&bb);

if(aa<0)aa=0;
if(bb<0)bb=0;
if(aa>ix-135)aa=ix-135;
if(bb>iy-120)bb=iy-120;

load(aa,bb/6,1,1);
printf("\n Do you want to see another portion ? [Y]");
fflush(stdin);
ans=getche();
if ((ans!='n')&&(ans!='N')) goto start;
return;
}





void getfile(void)
   {
   int ans;
   char text[132];

   printf("\nEnter the name of the first printer/output file \n::");
   scanf("%s",File1);

   out=fopen(File1,"w");
   if(out!=NULL) 
   		{
   		printf("\nallocated %s",File1);
   		goto b;
   		}

   printf("Enter the name of the second printer/output file \n::");
   scanf("%s",File2);


a:
   out=fopen(File1,"w");
   if(out==NULL) 
   	{
   	out=fopen(File2,"w"); 
   	if(out==NULL) goto a; else printf("\nallocated %s",File2);
	}
   else 
   	printf("\nallocated %s",File1);

b:

   printf("\n\nIf you want any text at the beginning , enter it here . ");
   printf("\nPress F20 after entering the last line . \n\n");

   ans=getche();

   while (ans!=F20)
   	{
	printf("%c",ans);
	fprintf(out,"\n%c",ans);
	gets(text);
   	fputs(text,out);
   	ans=getche();
   	}

}




void print(FILE *pro)
{
int ans,c;
int nor,iii,jjj;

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

fclose(out);

} 





void clscreen(void) 
{
int ans;

printf("\n\nDo you want to clear screen ? [Y]");ans=getche();
if((ans=='n')||(ans=='N'))return;
color=0;
for(i=0;i<=ix;i++)
for(j=0;j<=iy;j++)
  point(i,j);

return;
}



void wclscreen(void) 
{
int ans;
WINDOW *pw;

ans=='y';
if(sclr_mode==CLINQ)
{
pw=newwin(1,79,23,0);wclear(pw);wmove(pw,0,0);
wprintw(pw,"Do you want to clear screen ? [Y]");
wrefresh(pw);
ans=getche();
delwin(pw);
}
if((ans=='n')||(ans=='N'))return;
color=0;
for(i=0;i<=ix;i++)
for(j=0;j<=iy;j++)
  point(i,j);

return;
}





void initgraph(void) 
{
printf("\n\n Enter pixel sizes (should be tiled by 15x12 boxes) :");
printf("\n      x :");scanf("%d",&ix);
printf("\n      y :");scanf("%d",&iy);
yy=iy/6;

max_wd=ix;
max_ht=iy;

arr=(char **)malloc(ix*sizeof(char *));
for(i=0;i<ix;i++)
arr[i]=(char *)malloc(yy*sizeof(char));


for(i=0;i<6;i++) on[i]=1<<(5-i);

sclr_mode=CLALW;
clscreen();

return;
}



void abs_initgraph(int x,int y) 
{
max_wd=ix=x;
max_ht=iy=y;

yy=iy/6;

arr=(char **)malloc(ix*sizeof(char *));
for(i=0;i<ix;i++)
arr[i]=(char *)malloc(yy*sizeof(char));

for(i=0;i<6;i++) on[i]=1<<(5-i);

sclr_mode=CLALW;
abs_clscreen();

return;
}





void abs_clscreen(void) 
{
color=0;
for(i=0;i<=ix;i++)
for(j=0;j<=iy;j++)
  point(i,j);
return;
}





void winitgraph(void) 
{
max_wd=800;
max_ht=800;
ix=180;
iy=180;
yy=iy/6;
w_lenx=20;
w_leny=10;
w_begx=55;
w_begy=10;
sclr_mode=CLALW;

arr=(char **)malloc(max_wd*sizeof(char *));
for(i=0;i<max_wd;i++)
arr[i]=(char *)malloc(max_ht/6*sizeof(char));


for(i=0;i<6;i++) on[i]=1<<(5-i);

abs_clscreen();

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








void drgraph(void)
{
char wor[32];
int sx,sy,ii;
int **flag;

flag=(int **)malloc((ix/15)*sizeof(int *));
for(i=0;i<(ix/15);i++)
 flag[i]=(int *)malloc((yy/2)*sizeof(int));


i=161;

	printf("1;1;1;15;0;2;12;0{ @"); 

	for(sy=0;sy<yy/2;sy++)
 	for(sx=0;sx<ix/15;sx++)
	{
	   for(ii=0;ii<15;ii++)  {
		wor[ii]=63+arr[sx*15+ii][2*sy+1];
		wor[ii+16]=63+arr[sx*15+ii][2*sy+2];
		}
		wor[15]='/';
	wor[31]='\0';


	   if (strcmp(wor,"???????????????/???????????????")==0)
		{
		flag[sx][sy]=0;
	   	}
	   else
		{
		flag[sx][sy]=5;
		printf("%s;",wor);
		}
	}

	printf("œ");
	printf("+ @|(0");

	printf("\n#6l");
	for(sx=0;sx<ix/15;sx++)printf("q");
	printf("k");

	for(sy=0;sy<yy/2;sy++)
	{
	printf("\n#6x");
	for(sx=0;sx<ix/15;sx++)
	  {
	  if (flag[sx][sy]==0) printf(" ");
	  else {
	     printf("%c",i);
	     i++;
	   }
	}
	printf("x");
	}

	printf("\n#6m");
	for(sx=0;sx<ix/15;sx++)printf("q");
	printf("j");
	printf("\n");
	printf("(B");

printf("Press any key to continue...");
getche();

putchar(15);
return;
}







void drgraph_refined_nowait(char *vfile)
{
FILE *view;
char c_defn[96][32];
int sx,sy,ii,nx,ny,ci,jk;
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
		flag[sx][sy]=min(255,jk+161);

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




void drgraph_refined(char *vfile)
{
drgraph_refined_nowait(vfile);

printf("›24H›7mPress any key to continue.                                                     ›0m");
getche();
printf("›24H›7m                                                                               ›0m");
putchar(15);
return;
}





void wdrgraph(void)
{
char **warr;
int wix,wiy,wyy;
WINDOW *graf_win;
char c_defn[96][32];
int sx,sy,ii,nx,ny,ci,jk,x,y;
int **flag;


wix=15*w_lenx;
wiy=12*w_leny;
wyy=wiy/6;

warr=(char **)malloc(wix*sizeof(char *));
for(jk=0;jk<wix;jk++)
warr[jk]=(char *)malloc(wyy*sizeof(char));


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





graf_win=newwin(w_leny+2,w_lenx+2,w_begy,w_begx);


nx=wix/15;
ny=wyy/2;

flag=(int **)malloc(nx*sizeof(int *));
for(ci=0;ci<nx;ci++)
 flag[ci]=(int *)malloc(ny*sizeof(int));

ci=0;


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
		flag[sx][sy]=min(255,jk+161);

		if (flag[sx][sy]==255)flag[sx][sy]='?';

		if(jk==ci)
		   {
		   if (ci<95)printf("\n%s;",c_defn[ci++]);
		   }

		}
	}



	printf("œ");
	printf("+ @|");

	wclear(graf_win);
	wmove(graf_win,0,0);
	wprintw(graf_win,"\033(0l");
	for(sx=0;sx<nx;sx++)wprintw(graf_win,"q");
	wprintw(graf_win,"k");

	for(sy=0;sy<ny;sy++)
	{
	wprintw(graf_win,"\nx");
	for(sx=0;sx<nx;sx++) wprintw(graf_win,"%c",flag[sx][sy]);
	wprintw(graf_win,"x");
	}

	wprintw(graf_win,"\nm");
	for(sx=0;sx<nx;sx++)wprintw(graf_win,"q");
	wprintw(graf_win,"j\n(B");
	wrefresh(graf_win);

printf("›24H›7m                                                                               ›0m");

wshow_output();

delwin(graf_win);
putchar(15);
return;
}



/*


void wdrgraph(void)
{WINDOW *gscr;char c_defn[96][32];int sx,sy,ii,nx,ny,ci,jk;int **flag;nx=ix/15;ny=yy/2;flag=(int **)malloc(nx*sizeof(int *));
for(i=0;i<nx;i++)flag[i]=(int *)malloc(ny*sizeof(int));gscr=newwin(y_m,x_m,22-y_m,77-x_m);ci=0;printf("1;1;1;15;0;2;12;0{ @");
for(sy=0;sy<ny;sy++)for(sx=0;sx<nx;sx++){for(ii=0;ii<15;ii++){c_defn[ci][ii]=63+arr[sx*15+ii][2*sy+1];c_defn[ci][ii+16]=63+arr[sx*15+ii][2*sy+2];}
c_defn[ci][15]='/';c_defn[ci][31]='\0';if (strcmp(c_defn[ci],"???????????????/???????????????")==0){flag[sx][sy]=32;}
else{for( jk=0 ;  strcmp(c_defn[jk],c_defn[ci]) != 0  ; jk++) {;}flag[sx][sy]=min(255,jk+161);if (flag[sx][sy]==255)flag[sx][sy]='?';
if(jk==ci){if (ci<95)printf("\n%s;",c_defn[ci++]);}}}printf("œ");printf("+ @|");wprintw(gscr,"(0");mvwaddch(gscr,0,0,'l');
for(sx=0;sx<nx;sx++)wprintw(gscr,"q");wprintw(gscr,"k");for(sy=0;sy<ny;sy++){wprintw(gscr,"\nx");
for(sx=0;sx<nx;sx++) wprintw(gscr,"%c",flag[sx][sy]);wprintw(gscr,"x");}wprintw(gscr,"\nm");
for(sx=0;sx<nx;sx++)wprintw(gscr,"q");wprintw(gscr,"j\n(B");wrefresh(gscr);
printf("›24H›7m                                                                               ›0m");
wshow_output();delwin(gscr);putchar(15);return;}


*/




void plot_graph(float *a,int num_points)
   {
   float minm,maxm,range;
   int ox,oy,nx,ny;
   int ans;

   clscreen();
   minm=maxm=a[1];

   for(i=0;i<num_points;i++)
   	{
   	if(a[i]<minm)minm=a[i];
   	else if(a[i]>maxm)maxm=a[i];
   	}

   range=maxm-minm;

   color=1;

   ox=oy=2;
   for(i=0;i<num_points;i++)
   	{
   	nx=2+(int)(1.0*i/num_points*ix);
   	ny=2+(int)((a[i]-minm)/range*(iy-12));
   	line(ox,oy,nx,ny);
   	ox=nx;oy=ny;
   	}

   printf("\033[2J\033[H\nRange of y : %f   %f",minm,maxm);


   show_output();

   return;

   }







void wplot_graph(float *a,int num_points)
   {
   float minm,maxm,range;
   int ox,oy,nx,ny;
   int ans,ct;

   wclscreen();
   minm=maxm=a[1];

   for(ct=0;ct<num_points;ct++)
   	{
   	if(a[ct]<minm)minm=a[ct];
   	else if(a[ct]>maxm)maxm=a[ct];
   	}

   range=maxm-minm;
   if(range==0)range=1;            /*ERROR*/

   color=1;

   ox=oy=2;
   for(ct=0;ct<num_points;ct++)
   	{
   	nx=2+(int)(1.0*ct*ix/num_points);
   	ny=2+(int)((a[ct]-minm)*(iy-12)/range);
   	line(ox,oy,nx,ny);
   	ox=nx;oy=ny;
   	}

   wdrgraph();

   return;

   }








void column(int x,int y,int z,float diff,int adx,int ady,float cr,float sr,float ce,float se)
   {
   int x1,y1,x2,y2,x3,y3,x4,y4,x5,y5,x6,y6,x7,y7,x8,y8;
   float xr=ix*1.0/iy;

   x4=adx+xProj(x,y,0,cr,sr,ce,se);		y4=ady+yProj(x,y,0,cr,sr,ce,se);
   x3=adx+xProj(x+diff,y,0,cr,sr,ce,se);	y3=ady+yProj(x+diff,y,0,cr,sr,ce,se);
   x2=adx+xProj(x+diff,y-diff,0,cr,sr,ce,se);	y2=ady+yProj(x+diff,y-diff,0,cr,sr,ce,se);
   x1=adx+xProj(x,y-diff,0,cr,sr,ce,se);	y1=ady+yProj(x,y-diff,0,cr,sr,ce,se);
   x8=adx+xProj(x,y,z,cr,sr,ce,se);		y8=ady+yProj(x,y,z,cr,sr,ce,se);
   x7=adx+xProj(x+diff,y,z,cr,sr,ce,se);	y7=ady+yProj(x+diff,y,z,cr,sr,ce,se);
   x6=adx+xProj(x+diff,y-diff,z,cr,sr,ce,se);	y6=ady+yProj(x+diff,y-diff,z,cr,sr,ce,se);
   x5=adx+xProj(x,y-diff,z,cr,sr,ce,se);	y5=ady+yProj(x,y-diff,z,cr,sr,ce,se);

   x1*=xr;x2*=xr;x3*=xr;x4*=xr;x5*=xr;x6*=xr;x7*=xr;x8*=xr;

   color=0;
   triangle(x1,y1,x2,y2,x6,y6);
   triangle(x5,y5,x6,y6,x1,y1);
   color=1;
   line(x1,y1,x2,y2);
   line(x2,y2,x6,y6);
   line(x6,y6,x5,y5);
   line(x5,y5,x1,y1);

   color=0;
   triangle(x2,y2,x3,y3,x6,y6);
   triangle(x3,y3,x6,y6,x7,y7);
   color=1;
   line(x2,y2,x3,y3);
   line(x3,y3,x7,y7);
   line(x7,y7,x6,y6);
   line(x6,y6,x2,y2);

   color=0;
   triangle(x5,y5,x6,y6,x7,y7);
   triangle(x5,y5,x7,y7,x8,y8);
   color=1;
   line(x5,y5,x6,y6);
   line(x6,y6,x7,y7);
   line(x7,y7,x8,y8);
   line(x8,y8,x5,y5);

   return;
   }







int xProj(int x,int y,int z,float c_rot,float s_rot,float c_elev,float s_elev)
   {
   return (int)(x*c_rot+y*s_rot);
   }


int yProj(int x,int y,int z,float c_rot,float s_rot,float c_elev,float s_elev)
   {
   return (int)((-x*s_rot+y*c_rot)*s_elev + z*c_elev);
   }












void plot_graph_2( float **z, int n1, int n2)
   {
   float cr,sr,ce,se,angle_rot,angle_elev;
   int ans;
   int cmax,ct1,ct2;
   int x,y,xx,yyy,x5,y5,x6,y6,x7,y7,x8,y8;
   float scale,diff,factor;
   int  adx,ady;


lpg2:

   clscreen();

   putchar(15);
   printf("\n\nEnter the angle of rotation in degrees ( 0 - 90 ) : ");scanf("%f",&angle_rot);   
   printf("\nEnter the angle of elevation in degrees : ");scanf("%f",&angle_elev);   
   printf("\n\nDo you want perspective projection [Y] ? ");ans=getche();
 

   angle_rot *= .0174533;
   angle_elev *= .0174533;

   cr=cos(angle_rot);
   sr=sin(angle_rot);

   ce=cos(angle_elev);
   se=sin(angle_elev);

   if((ans=='N')||(ans=='n'))ce=1;

   diff=(iy-20)/(n2*cr+n1*sr);

   adx=10;
   ady=n1*diff*sr*se+10;


   cmax=0;
   ct1=ct2=0; 

   for (y=0;y<n1;y++)
   for (x=0;x<n2;x++)
      if(z[x][y]>0)
   	if (yProj(x,y,z[x][y],cr,sr,1,se)>cmax)
   		{
   		cmax=yProj(x,y,z[x][y],cr,sr,1,se);
   		ct1=x;
   		ct2=y;
   		}
/*
   scale=(iy-40-ady)/yProj(ct1,ct2,z[ct1][ct2],cr,sr,1,se);
*/

   scale=((ix-20)*cr)/yProj(ct1,ct2,z[ct1][ct2],cr,sr,1,se);

   printf("\nDo you want to reduce height [N] ?");
   ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	printf("\nBy how much ? ");scanf("%f",&factor);
	scale*=factor;
	}

   printf("\nWait...");



   for (y=n2-1;y>0;y--)
   for (x=0;x<n1-1;x++)
   	{
x8=adx+xProj(x*diff,y*diff,scale*z[x][y],cr,sr,ce,se);		y8=ady+yProj(x*diff,y*diff,scale*z[x][y],cr,sr,ce,se);
x7=adx+xProj(x*diff+diff,y*diff,scale*z[x+1][y],cr,sr,ce,se);		y7=ady+yProj(x*diff+diff,y*diff,scale*z[x+1][y],cr,sr,ce,se);
x6=adx+xProj(x*diff+diff,y*diff-diff,scale*z[x+1][y-1],cr,sr,ce,se);	y6=ady+yProj(x*diff+diff,y*diff-diff,scale*z[x+1][y-1],cr,sr,ce,se);
x5=adx+xProj(x*diff,y*diff-diff,scale*z[x][y-1],cr,sr,ce,se);		y5=ady+yProj(x*diff,y*diff-diff,scale*z[x][y-1],cr,sr,ce,se);

	color=0;
	triangle(x8,y8,x7,y7,x6,y6);
	triangle(x8,y8,x6,y6,x5,y5);
	color=1;
	line(x8,y8,x7,y7);
	line(x7,y7,x6,y6);
	line(x6,y6,x5,y5);
	line(x5,y5,x8,y8);

   	}



   show_output();


   printf("\nView from another point ? [N] ");ans=getche();
   if((ans=='y')||(ans=='Y'))
	{
	goto lpg2;
	}


   return;
   } 







void wplot_graph_2( WINDOW *gg, float **z, int n1, int n2)
   {
   float cr,sr,ce,se,angle_rot,angle_elev;
   int ans;
   int cmax,ct1,ct2;
   int x,y,xx,yyy,x5,y5,x6,y6,x7,y7,x8,y8;
   float scale,diff,factor;
   int  adx,ady;

lpg2:

   wclscreen();color=1;

   fflush(stdin);
   wclear(gg);wborder(gg);

   angle_rot=angle_elev=45;
   ans='y';

   if(default_mode==DFNO)
   {
   mvwaddstr(gg,2,2,"Enter the angle of rotation in deg( 0 - 90 )[45] : ");
   wrefresh(gg);wscanw(gg,"%f",&angle_rot);   
   mvwaddstr(gg,3,2,"Enter the angle of elevation in deg[45] : ");
   wrefresh(gg);wscanw(gg,"%f",&angle_elev);
   mvwaddstr(gg,4,2,"Do you want perspective projection [Y] ? ");
   wrefresh(gg);
   fflush(stdin);ans=getche();
   }

   angle_rot *= .0174533;
   angle_elev *= .0174533;

   cr=cos(angle_rot);
   sr=sin(angle_rot);

   ce=cos(angle_elev);
   se=sin(angle_elev);

   if((ans=='N')||(ans=='n'))ce=1;

   diff=(iy-20)/(n1*cr+n2*sr);

   adx=10;
   ady=n2*diff*sr*se+10;


   cmax=0;
   ct1=ct2=0; 

   for (y=0;y<n2;y++)
   for (x=0;x<n1;x++)
      if(z[x][y]>0)
   	if (yProj(x,y,z[x][y],cr,sr,1,se)>cmax)
   		{
   		cmax=yProj(x,y,z[x][y],cr,sr,1,se);
   		ct1=x;
   		ct2=y;
   		}
/*
   scale=(iy-40-ady)/yProj(ct1,ct2,z[ct1][ct2],cr,sr,1,se);
*/

   scale=((ix-20)*cr)/yProj(ct1,ct2,z[ct1][ct2],cr,sr,1,se);

   ans='n';

   if(default_mode==DFNO)
   {
   mvwaddstr(gg,5,2,"Do you want to reduce height [N] ?");wrefresh(gg);
   fflush(stdin);ans=getche();
   }
   if((ans=='y')||(ans=='Y'))
	{
   	factor=.5;
	mvwaddstr(gg,6,2,"By how much ?[.5] ");wrefresh(gg);wscanw(gg,"%f",&factor);
	scale*=factor;
	}

   wclear(gg);wborder(gg);
   mvwaddstr(gg,2,2,"Wait...");
   wrefresh(gg);


   for (y=n2-1;y>0;y--)
   for (x=0;x<n1-1;x++)
   	{
x8=adx+xProj(x*diff,y*diff,scale*z[x][y],cr,sr,ce,se);		y8=ady+yProj(x*diff,y*diff,scale*z[x][y],cr,sr,ce,se);
x7=adx+xProj(x*diff+diff,y*diff,scale*z[x+1][y],cr,sr,ce,se);		y7=ady+yProj(x*diff+diff,y*diff,scale*z[x+1][y],cr,sr,ce,se);
x6=adx+xProj(x*diff+diff,y*diff-diff,scale*z[x+1][y-1],cr,sr,ce,se);	y6=ady+yProj(x*diff+diff,y*diff-diff,scale*z[x+1][y-1],cr,sr,ce,se);
x5=adx+xProj(x*diff,y*diff-diff,scale*z[x][y-1],cr,sr,ce,se);		y5=ady+yProj(x*diff,y*diff-diff,scale*z[x][y-1],cr,sr,ce,se);

	color=0;
	triangle(x8,y8,x7,y7,x6,y6);
	triangle(x8,y8,x6,y6,x5,y5);
	color=1;
	line(x8,y8,x7,y7);
	line(x7,y7,x6,y6);
	line(x6,y6,x5,y5);
	line(x5,y5,x8,y8);

   	}



   wdrgraph();

   wclear(gg);wborder(gg);
   ans='n';

   if(default_mode==DFNO)
   {
   mvwaddstr(gg,2,2,"View from another point ? [N] ");wrefresh(gg);ans=getche();
   }
   if((ans=='y')||(ans=='Y'))
	{
	goto lpg2;
	}


   return;
   } 



void save_pix(char *fln)    /* save as .dgp file  */
   {
   FILE *sv;
   int c,ans,iii,jjj,nor;

   sv=fopen(fln,"w");
   if(sv!=NULL) printf("\nallocated %s\n",fln);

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











void show_output(void)
   {
   int ans,chc;
   char *vfile;

lab:

   vfile=(char *)malloc(20*sizeof(char));

   printf("\033[2J\033[HEnter your choice :\n");

   printf("\n Print to \033[7mP\033[0mrinter / file ");
   printf("\n Print to \033[7mS\033[0mcreen part by part ");
   printf("\n Print to sc\033[7mR\033[0meen whole ");
   printf("\n save as  .\033[7mD\033[0mGP file ");
   printf("\n e\033[7mX\033[0mit");

   ans=getche();

   switch(ans)
   	{
   	case 'p':case 'P': chc=0;
			   getfile();
			   while(chc==0)
			   {
			   print(out);
			   printf("\nWant another print ? [N]         ");
			   chc=getche();
			   if((chc=='y')||(chc=='Y'))chc=0;
			   }
			   break;
   	case 's':case 'S':scrprint();break;
   	case 'c':case 'C':drgraph();break;
   	case 'r':case 'R': printf("\n\nEnter output file [ give 'tt' to view in screen ,will not be saved]\n::");
			   scanf("%s",vfile);
			   drgraph_refined(vfile);break;
   	case 'd':case 'D': printf("\n\nEnter output file \n::");
			   scanf("%s",vfile);
			   save_pix(vfile);break;
   	case 'x':case 'X':return;
   	}



   goto lab;

   }





void wshow_output(void)
   {
   int ans,k;
   char *vfile;
   char **opt;
   WINDOW *qq;

   vfile=(char*)malloc(20*sizeof(char));
   opt=(char**)malloc(5*sizeof(char*));
   for(k=0;k<5;k++)opt[k]=(char*)malloc(60*sizeof(char));

   qq=newwin(7,33,16,1);

   strcpy(opt[0],"e#Xit");
   strcpy(opt[1],"store in #Printable file");
   strcpy(opt[2],"store in sc#Reen typable file");
   strcpy(opt[3],"Save as .#DGP file");
   strcpy(opt[4],"Save as .#BMP file");

   ans=0;

   while((ans!='x')&&(ans!='X'))
   {
   ans=choose_option(qq,opt,5);

   switch(ans)
   	{
   	case 'p':case 'P':

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		out=fopen(vfile,"w");
		print(out);
		break;

   	case 'r':case 'R': 

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		drgraph_refined(vfile);
		break;

   	case 'd':case 'D': 

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		save_pix(vfile);
		break;

   	case 'b':case 'B': 

		wclear(qq);wborder(qq);
		mvwaddstr(qq,2,1,"_File: ");wrefresh(qq);
		wscanw(qq,"%s",vfile);
		save_as_bmp(vfile);
		break;

   	}

   }

   delwin(qq);
   return;

   }




