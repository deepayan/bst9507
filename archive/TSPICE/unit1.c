/*UNIT1.C*/
#include "global.h"
#include "matrix.h" /* i believe its in timeseries dir */






/* the following two functions are from linear_models.h */

void ols_regn(mat x,mat y)
   {
   mat beta,xt,xtx,xty;

   xt=transpose(x);
   xty=mmult(xt,y);
   xtx=mmult(xt,x);

   beta=lin_eqn(xtx,xty);


   return ;
   }



mat beta_hat_ols(mat x,mat y)
   {
   mat beta,xt,xtx,xty;

   xt=transpose(x);
   xty=mmult(xt,y);
   xtx=mmult(xt,x);

   beta=lin_eqn(xtx,xty);

   return beta;
   }

/* mains now */









WINDOW * unitscreen, * unitmenu;
float ** tableB5;
int B5id;


test_for_unit_roots(int I){
int i,ucase_is;
int dfa;
mat y;
float tee;
void  unitucase1( mat,int );
void  unitucase2( mat,int );
void  unitucase3( mat,int );
void  unitucase4( mat,int );
void  load_table(void);
float Uucasein(int,int,int);

init_mat(&y,tseries[I]->X.n,1);
for(i=0;i<(y.m);i++) y.x[i][0]=tseries[I]->X.x[i];


/* unit root main screen */

unitscreen=newwin(21,76,1,1);
mvwaddstr(unitscreen,3,3,"          Dickey-Fuller  Unit Root Tests ");

  wprintw(unitscreen,"\n         (in absence of serial correlation)\n\n");
  wprintw(unitscreen,"     ucase 1:\n");
  wprintw(unitscreen,"     Estimated Regression: y(t)=rho*y(t-1)+u(t)\n");
  wprintw(unitscreen,"     True Process:         y(t)=  y(t-1)+u(t)\n\n");
  wprintw(unitscreen,"     ucase 2:\n");
  wprintw(unitscreen,"     Estimated Regression: y(t)=alp + rho*y(t-1)+u(t)\n");
  wprintw(unitscreen,"     True Process:         y(t)=  y(t-1)+u(t)\n\n");
  wprintw(unitscreen,"     ucase 3:\n");
  wprintw(unitscreen,"     Estimated Regression: y(t)=alp + rho*y(t-1)+u(t)\n");
  wprintw(unitscreen,"     True Process:         y(t)=alp + y(t-1)+u(t)\n\n");
  wprintw(unitscreen,"     ucase 4:\n");
  wprintw(unitscreen,"     Estimated Regression: y(t)=alp+rho*y(t-1)+ d*t +u(t)\n");
  wprintw(unitscreen,"     True Process:         y(t)=alp +  y(t-1)+ u(t)\n\n");
  wprintw(unitscreen,"     \n\n");
  wprintw(unitscreen,"                      Choose option");  
wborder(unitscreen);
wrefresh(unitscreen);







dfa=0;
unitmenu=newwin(7,8,14,65);
ucase_is=choose_option(unitmenu,uuu,5,&dfa);
wclear(unitscreen);

if(B5id!=1) load_table();

switch(ucase_is){
case '1': unitucase1(y,I);break;
case '2': unitucase2(y,I);break;
case '3': unitucase3(y,I);break;
case '4': unitucase4(y,I);break;

default: pop_message("Exiting ...",1);
}

}/* Main ends */

/*____________________________________________________________*/






/* ucase 1                      */


void unitucase1(mat y , int I){
int i;
mat x,beta;
float sTsqr,yTsqr,rowHat,sigHat,teestat,tee;

init_mat(&x,y.m,1);
x.x[0][0]=0;
for(i=1;i<y.m;i++) x.x[i][0]=y.x[i-1][0];
beta=beta_hat_ols(x,y);
rowHat=beta.x[0][0];

sTsqr=0;
for(i=0;i<y.m;i++) 
       sTsqr+=(y.x[i][0]-rowHat*y.x[i-1][0])*(y.x[i][0]-rowHat*y.x[i-1][0]);
sTsqr/=(y.m -1);

yTsqr=0;
for(i=0;i<y.m;i++) 
       yTsqr+=y.x[i][0]*y.x[i][0];

sigHat=sqrt(sTsqr/yTsqr);


tee=y.m*(rowHat-1);


 if(tseries[I]->X.n<25){ pop_message("Data size too small to perform large sample tests",2);
return;}
 else{
  mvwaddstr(unitscreen,3,3,"          Dickey-Fuller  Unit Root Tests ");
  wprintw(unitscreen,"\n         (in absence of serial correlation)\n\n");
  wprintw(unitscreen,"     ucase 1:\n");
  wprintw(unitscreen,"     Estimated Regression: y(t)=rho*y(t-1)+u(t)\n");
  wprintw(unitscreen,"     True Process:         y(t)=  y(t-1)+u(t)\n\n");
  wprintw(unitscreen,"     Sample Size %d",tseries[I]->X.n);
  wprintw(unitscreen,"     Estimated row^ = %f\n",rowHat);
  wprintw(unitscreen,"     Statistics n(row^-1) = %f\n",tee);
  wprintw(unitscreen,"     Level    Left-Cut Right-Cut    Result\n");
  wprintw(unitscreen,"     0.98       %f8.5f %f8.5f",Uucasein(1,tseries[I]->X.n,1),Uucasein(1,tseries[I]->X.n,8));
  if(tee<Uucasein(1,tseries[I]->X.n,1) || tee >Uucasein(1,tseries[I]->X.n,8))
        wprintw(unitscreen,"  REJECTED\n");
  else  wprintw(unitscreen,"  ACCEPTED\n");

  wprintw(unitscreen,"     0.95       %f8.5f %f8.5f",Uucasein(1,tseries[I]->X.n,2),
                                               Uucasein(1,tseries[I]->X.n,7));
  if(tee<Uucasein(1,tseries[I]->X.n,2) || tee >Uucasein(1,tseries[I]->X.n,7))
        wprintw(unitscreen,"  REJECTED\n");
  else  wprintw(unitscreen,"  ACCEPTED\n");
  wprintw(unitscreen,"     0.90       %f8.5f %f8.5f",Uucasein(1,tseries[I]->X.n,3),
                                               Uucasein(1,tseries[I]->X.n,6));
  if(tee<Uucasein(1,tseries[I]->X.n,3) || tee >Uucasein(1,tseries[I]->X.n,6))
        wprintw(unitscreen,"  REJECTED\n");
  else  wprintw(unitscreen,"  ACCEPTED\n");

  wprintw(unitscreen,"     0.80       %f8.5f %f8.5f",Uucasein(1,tseries[I]->X.n,4),
                                               Uucasein(1,tseries[I]->X.n,5));
  if(tee<Uucasein(1,tseries[I]->X.n,4) || tee >Uucasein(1,tseries[I]->X.n,5))
        wprintw(unitscreen,"  REJECTED\n");
  else  wprintw(unitscreen,"  ACCEPTED\n");



  mvwaddstr(unitscreen,20,3,"     Press any key to continue     ");
  wrefresh(unitscreen);
  getche();

     }

}












/* ucase 2              */
void unitucase2(mat y,int I){
int i;
mat x,beta;
float sTsqr,yTsqr,rowHat,sigHat,teestat,alpHat,yT,tee;

init_mat(&x,y.m,2);
x.x[0][0]=1;x.x[0][1]=0;
for(i=1;i<y.m;i++){ 
          x.x[i][1]=y.x[i-1][0];
          x.x[i][0]=1;
                  }
beta=beta_hat_ols(x,y);
alpHat=beta.x[0][0];
rowHat=beta.x[0][1];

sTsqr=0;
for(i=0;i<y.m;i++) 
sTsqr+=(y.x[i][0]-rowHat*y.x[i-1][0]-alpHat)*(y.x[i][0]-rowHat*y.x[i-1][0]-alpHat);
sTsqr/=(y.m -2);

yTsqr=0; yT=0;
for(i=0;i<y.m;i++){ 
       yTsqr+=y.x[i][0]*y.x[i][0];
       yT+=y.x[i][0];
                  } 
sigHat=sqrt(y.m * sTsqr /(y.m* yTsqr- yT*yT));

tee=y.m*(rowHat-1);
}









/* ucase 3              */
void unitucase3(mat y, int I){
int i;
mat x,beta;
float sTsqr,yTsqr,rowHat,sigHat,teestat,alpHat,yT,tee;

init_mat(&x,y.m,2);
x.x[0][0]=1;x.x[0][1]=0;
for(i=1;i<y.m;i++){ 
          x.x[i][1]=y.x[i-1][0];
          x.x[i][0]=1;
                  }
beta=beta_hat_ols(x,y);
alpHat=beta.x[0][0];
rowHat=beta.x[0][1];

sTsqr=0;
for(i=0;i<y.m;i++) 
sTsqr+=(y.x[i][0]-rowHat*y.x[i-1][0]-alpHat)*(y.x[i][0]-rowHat*y.x[i-1][0]-alpHat);
sTsqr/=(y.m -2);

yTsqr=0; yT=0;
for(i=0;i<y.m;i++){ 
       yTsqr+=y.x[i][0]*y.x[i][0];
       yT+=y.x[i][0];
                  } 
sigHat=sqrt(y.m * sTsqr /(y.m* yTsqr- yT*yT));

tee=(rowHat-1)/sigHat;
}













/* ucase 4              */
void unitucase4(mat y, int I){
int i;
mat x,beta;
float sTsqr,yTsqr,rowHat,sigHat,teestat,alpHat,yT,tee,delHat;

init_mat(&x,y.m,3);
x.x[0][0]=1;x.x[0][1]=0;x.x[0][2]=0;
for(i=1;i<y.m;i++){ 
          x.x[i][2]=i;
          x.x[i][1]=y.x[i-1][0];
          x.x[i][0]=1;
                  }
beta=beta_hat_ols(x,y);
alpHat=beta.x[0][0];
rowHat=beta.x[0][1];
delHat=beta.x[0][2];

tee=y.m*(rowHat-1);
}













void load_table(){
int i,j;
FILE * table;

if(B5id==1) return;

tableB5=(float **)malloc(sizeof(float *) * 19);
for(i=0;i<19;i++) tableB5[i]=(float *)malloc(sizeof(float ) * 9);
B5id=1;

table=fopen("tableb5.tsp","r");
if(table==NULL) { printf("Table File input error..."); return;}

for(i=1;i<19;i++) {
  for(j=1;j<9;j++) fscanf(table,"%f",&tableB5[i][j]);
                  }

return;

}







float Uucasein(int ucase ,int n,int level){
float ans,t_n;
float tlebel;

if(ucase==3){
  if(level==1) tlebel=0.01;
  if(level==2) tlebel=0.025;
  if(level==3) tlebel=0.05;
  if(level==4) tlebel=0.1;
  if(level==5) tlebel=0.9;
  if(level==6) tlebel=0.95;
  if(level==7) tlebel=0.975;
  if(level==8) tlebel=0.99;
  t_n=n;
  ans=TIN(&tlebel,&t_n);
  return ans;
}

if(ucase==4) ucase=3; 

ucase--;

if(n<25) return 0;
if(n>=25 && n<50){
ans=((tableB5[6*ucase+2][level]-tableB5[6*ucase+1][level])*(n-25)/(50-25)
                   + tableB5[6*ucase+1][level];
                       
return ans;
                 }

if(n>=50 && n<100){
ans=((tableB5[6*ucase+3][level]-tableB5[6*ucase+2][level])*(n-50)/(100-50)
                   + tableB5[6*ucase+2][level];
                       
return ans;
                 }

if(n>=100 && n<250){
ans=((tableB5[6*ucase+4][level]-tableB5[6*ucase+3][level])*(n-100)/(250-100)
                   + tableB5[6*ucase+3][level];
                       
return ans;
                 }

if(n>=250 && n<500){
ans=((tableB5[6*ucase+5][level]-tableB5[6*ucase+4][level])*(n-250)/(500-250)
                   + tableB5[6*ucase+4][level];
                       
return ans;
                 }

if(n==500){
ans=tableB5[6*ucase+5][level];                   
return ans;
                 }


if(n>500) return tableB5[6*ucase+6][level];  

}



