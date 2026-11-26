
short int color,arr[ix][iy];
FILE *out;
char File1[10],File2[10],d[1];
int i,j,k,temp;






void point(int x,int y) {
if ((x>1)&&(x<ix)&&(y>1)&&(y<iy)) arr[x][y]=color;
return;
}





void line(int x1,int y1,int x2,int y2) {
int isgny,isgnx,isgnk,x,y,k1,k2,i;


	if ((x1==x2)&&(y1==y2)) {
	    point(x1,y1);
	    return;
	}


	if (x1==x2) {
	  isgny=(y2-y1)/abs(y2-y1);
	  for(i=y1;i!=y2;i=i+isgny) point(x1,i);
	      }
	else {
	  isgnx=(x2-x1)/abs(x2-x1);
	  for (x=x1;x!=x2;x=x+isgnx) {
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







void triangle(int x1,int y1,int x2,int y2,int x3,int y3){
int x,y,a,b,xMax,yMax,xMin,yMin;

line(x1,y1,x2,y2);
line(x1,y1,x3,y3);
line(x3,y3,x2,y2);


xMin=min(x1,min(x2,x3));
xMax=max(y1,max(x2,x3));
yMin=min(y1,min(y2,y3));
yMax=max(y1,max(y2,y3));

    for (y=yMin;y<=yMax;y++) {
    for (x=xMin;x<=xMax;x++) {

  if ((x>1)&&(x<ix)&&(y>1)&&(y<iy)) {

	a=abs(x*(y2-y3)+x2*(y3-y)+x3*(y-y2)) ;
	a=a+abs(x1*(y-y3)+x*(y3-y1)+x3*(y1-y)) ;
	a=a+abs(x1*(y2-y)+x2*(y-y1)+x*(y1-y2)) ;

	b=abs(x1*(y2-y3)+x2*(y3-y1)+x3*(y1-y2)) ;
     if (a==b) arr[x][y]=color;
     }
     }
  }

return;
}














void getfile(void){

printf("\nEnter the name of the first  output file :");
scanf("%s",&File1);
printf("Enter the name of the second output file :");
scanf("%s",&File2);


a:
out=fopen(File1,"w");
if(out==NULL) {
out=fopen(File2,"w"); 
if(out==NULL) goto a; else printf("\nallocated %s",File2);
		}
else printf("\nallocated %s",File1);

}




void print(void) {

b:


fprintf(out,"P9q");

	
  	for (j=iy-6;j>=0;j=j-6) {
	      for (i=1;i<=ix;i++) {
		  temp=63;
		       for (k=1;k<=6;k++){
			  temp=temp+(arr[i][j+k])*pow(2,(6-k));
		       }
			  fputc(temp,out);
		}

		fprintf(out,"-");

	}
	fprintf(out,"\\");

 printf("\n Do you want another print ?");
 scanf("%s",&d);
 if (strcmp(d,"y")==0) goto b;

 fclose(out);

 } 





