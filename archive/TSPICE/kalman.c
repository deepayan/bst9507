/* KALMAN.C*/
#include "global.h"
#include "matrix.h"

void kalman(int I)
{
mat G,F,Q,R,X,*Y,Omega,Delta,H,Temp1,Temp2,Temp3,Temp4;
int l,i,k=1;
int t=tseries[I]->X.n;
char*s=malloc(80*sizeof(char));


Y=(mat*)malloc(t*sizeof(mat));


init_mat(&Y[0],1,1);
Y[0].x[0][0]=tseries[I]->X.x[i-1];
for(i=1;i<t+1;i++)
   {
   init_mat(&Y[i],1,1);
   Y[i].x[0][0]=tseries[I]->X.x[i-1];
   }


init_mat(&G,k,l);choose_mat(G);
init_mat(&F,l,l);choose_mat(F);
init_mat(&Q,l,l);choose_mat(Q);
init_mat(&R,k,k);choose_mat(R);
init_mat(&X,l,1);

/* step 1*/

for(i=0;i<l;i++)X.x[i][0]=0;
Omega=mcopy(Q);

i=1;
while(i!=t+1)
 {

	Delta = madd(mmult(mmult(G,Omega),transpose(G)),R);
	H = mmult(mmult(F,Omega),transpose(G));

	Temp1 = madd(Y[i-1],scalar_mmult(mmult(G,X),-1));

	Temp2 = mmult(mmult(H,Delta),Temp1); 
	X = madd(mmult(F,X),Temp2);

 	if (Delta.x[0][0]!=0) Delta = inverse(Delta);
	Temp3 = mmult(mmult(F,Omega),transpose(F));
	Temp4 = mmult(mmult(H,Delta),transpose(H));
	Omega = madd(madd(Temp3,Temp4),Q);

	i++;
    }

 printm(X);

}
