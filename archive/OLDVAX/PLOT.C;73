/*
this is a primitive program for 3-d graphs. intend to modify
this to a more sophisticated interactive 3-d graf rendering
program. IDEAS : make grid. initialise values to ? (distance?).
interactively transform values . keep option of involving grid
co-ordinates
*/


#include stdio
#include string
#include math
#include stdlib
#define angle 40 
#define ix 300
#define yy 60
#define max(a,b) ((a>b)?a:b)
#define min(a,b) ((a<b)?a:b)
#include "graphics.h"


float s,c;


int f(int x,int y) {
float d=.0159*(1+sqrt(x*x+y*y));
 	return (int) (-1/tan(d*.009));}



int xProj(int x,int y,int z){
return (int)(x*c+y*s);
}


int yProj(int x,int y,int z){
return (int)((-x*s+y*c)/4+z);
}


main() {


/*     Insert Main Program Here :-----------------------------------------*/

int x,y,x1,x2,x3,x4,y1,y2,y3,y4,diff;


iy=yy*6;
for(i=0;i<6;i++) on[i]=pow(2,i);

color=0;
for(i=1;i<ix;i++)
for(j=1;j<iy;j++)
  point(i,j);




c=cos(angle*.0174533);
s=sin(angle*.0174533);


color=0;
for (x=1;x<ix;x++) {
for (y=1;y<iy;y++) {
    arr[x][y]=color;  }}



diff=10;

	for (x=(-200);x<=200;x=x+diff){
	for (y=200;y>=-200;y=y-diff){
		x1=ix/2+xProj(x,y,f(x,y));
		x2=ix/2+xProj(x,y+diff,f(x,y+diff));
		x3=ix/2+xProj(x+diff,y,f(x+diff,y));
		x4=ix/2+xProj(x+diff,y+diff,f(x+diff,y+diff));
		y1=iy/2+yProj(x,y,f(x,y));
		y2=iy/2+yProj(x,y+diff,f(x,y+diff));
		y3=iy/2+yProj(x+diff,y,f(x+diff,y));
		y4=iy/2+yProj(x+diff,y+diff,f(x+diff,y+diff));



	color=0;
	triangle(x1,y1,x2,y2,x3,y3);
	triangle(x2,y2,x3,y3,x4,y4);
	color=1;
	line(x1,y1,x3,y3);
	line(x3,y3,x4,y4);
	line(x4,y4,x2,y2);
	line(x2,y2,x1,y1);

	}
	}

/*________________________________________________________________________*/


	line(1,1,1,iy);
	line(1,iy,ix,iy);
	line(ix,iy,ix,1);
	line(ix,1,1,1);


/*___________________________________________________________________*/


getfile();   /*  assign a file to *out   */

print();

}



