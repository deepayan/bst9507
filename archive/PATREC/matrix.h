#ifndef _MATRIX_LOADED
#define _MATRIX_LOADED 1

typedef struct mat
   {
   float **x;
   int m;
   int n;
   } mat;

void init_mat( mat* , int, int);
mat madd( mat , mat );
mat mmult( mat , mat );
mat scalar_mmult( mat , float);
mat transpose( mat );
void printm( mat );
mat mcopy( mat );
void fprintm(FILE *, mat);
void interchange_row(mat , int, int);   /* ELEMENTARY OPERATIONS*/
void mult_row(mat , int, float);        
void add_row(mat , int, int, float);  /* Note:The input matrix */
void interchange_col(mat , int, int);   /* itself is changed .To */
void mult_col(mat , int, float);        /* preserve input matrix,*/
void add_col(mat , int, int, float);  /* store it elsewhere.*/
mat reduction_to_hcf( mat , int, int);
mat lin_eqn( mat , mat);
float norm(mat );
mat inverse( mat);
float determinant(mat);



void init_mat( mat *a, int row, int col)
   {
   int i;
   a->m=row;
   a->n=col;
   a->x=(float**)malloc(row*sizeof(float*));
   for(i=0;i<row;i++)
   	a->x[i]=(float*)malloc(col*sizeof(float));
   return;
   }


mat madd( mat a, mat b)
   {
   mat c;
   int i,j;
   if((a.m!=b.m)||(a.n!=b.n))
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}

   init_mat(&c,a.m,a.n);

   for(i=0;i<c.m;i++)
   for(j=0;j<c.n;j++)
   	c.x[i][j]=(a.x[i][j])+(b.x[i][j]);

   return c;
   }




mat mmult( mat a, mat b)
   {
   mat c;
   int i,j,k;
   if(a.n!=b.m)
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}

   init_mat(&c,a.m,b.n);

   for(i=0;i<c.m;i++)
   for(j=0;j<c.n;j++)
   	{
   	c.x[i][j]=0;
   	for(k=0;k<a.n;k++)
   	   c.x[i][j]+=(a.x[i][k])*(b.x[k][j]);
   	}
   
   return c;
   }




mat scalar_mmult( mat a, float b)
   {
   mat c;
   int i,j;

   init_mat(&c,a.m,a.n);

   for(i=0;i<c.m;i++)
   for(j=0;j<c.n;j++)
   	c.x[i][j]=b*a.x[i][j];
   
   return c;
   }


mat transpose( mat a)
   {
   mat c;
   int i,j;

   init_mat(&c,a.n,a.m);

   for(i=0;i<c.m;i++)
   for(j=0;j<c.n;j++)
   	c.x[i][j]=a.x[j][i];
   
   return c;
   }



void printm( mat a)
   {
   int i,j;
   printf("\n");
   for(i=0;i<a.m;i++)
	{
	printf("\n");
	for(j=0;j<a.n;j++)printf("%7.4f  ",a.x[i][j]);
 	}
   return;
   }






mat mcopy( mat a)
   {
   mat b;
   int i,j;

   init_mat(&b,a.m,a.n);

   for(i=0;i<a.m;i++)
   for(j=0;j<a.n;j++)
	{
	b.x[i][j]=a.x[i][j];
 	}
   return b;
   }



void fprintm( FILE *ha , mat a)
   {
   int i,j;
   fprintf(ha,"\n");
   for(i=0;i<a.m;i++)
	{
	fprintf(ha,"\n");
	for(j=0;j<a.n;j++)fprintf(ha,"%7.4f  ",a.x[i][j]);
 	}
   return;
   }


void interchange_row(mat a, int i, int j)
   {
   int k;
   float temp;

   if((i>=a.m)||(j>=a.m))
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}

   for(k=0;k<a.n;k++)
   	{
   	temp=a.x[i][k];
   	a.x[i][k]=a.x[j][k];
   	a.x[j][k]=temp;
   	}
   return;
   }



void mult_row(mat a, int i, float b)
   {
   int k;
   if(i>=a.m)
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}
   for(k=0;k<a.n;k++)a.x[i][k]*=b;
   }


void add_row(mat a, int i, int j, float b)
   {
   int k;
   if((i>=a.m)||(j>=a.m))
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}
   for(k=0;k<a.n;k++)a.x[i][k]+=(b*a.x[j][k]);
   }

void interchange_col(mat a, int i, int j)
   {
   int k;
   float temp;

   if((i>=a.n)||(j>=a.n))
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}

   for(k=0;k<a.m;k++)
   	{
   	temp=a.x[k][i];
   	a.x[k][i]=a.x[k][j];
   	a.x[k][j]=temp;
   	}
   return;
   }



void mult_col(mat a, int i, float b)
   {
   int k;
   if(i>=a.n)
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}
   for(k=0;k<a.m;k++)a.x[k][i]*=b;
   }


void add_col(mat a, int i, int j, float b)
   {
   int k;
   if((i>=a.n)||(j>=a.n))
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}
   for(k=0;k<a.m;k++)a.x[k][i]+=(b*a.x[k][j]);
   }






mat reduction_to_hcf( mat a, int row, int col)
   {
   mat t;
   int i,j,k;

   t=mcopy(a);

   /*Function to reduce to hcf.Takes as input matrix of arbitrary order.
   A matrix in hcf is necessarily square.This fn produces a square matrix
   of order col from the 1st col columns of the mat a, and uses the 1st 
   row rows to do this. Row operations are made on the whole matrix. 
   The matrix returned is of the same order as the matrix given, the
   appropriate principal diagonal matrix of the returned matrix gives
   the hcf matrix.                                                      */


   if((row>a.m)||(col>a.n))
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}

   i=j=0;

   for(;;)
   	{
	if(t.x[i][j]!=0)
	   {
	   interchange_row(t,i,j);
	   mult_row(t,j,1/t.x[i][j]);
	   for(k=0;k<j;k++)add_row(t,k,j,-t.x[k][j]);
	   for(k=j+1;k<t.m;k++)add_row(t,k,j,-t.x[k][j]);

	   if(j>=col-1)return t;
	   j++;
	   i=j;
	   }
	else if (i>=row-1)
	   {
	   if(j==0)
		{
		if(col==1)return t;
		j++;
		i=j;
		}
	   else
		{
		i=1;
		while((i<j-1)&&(!((t.x[i][j]!=0)&&(t.x[i][i]==0))))i++;

		if((t.x[i][j]!=0)&&(t.x[i][i]==0))
			{
			interchange_row(t,i,j);
			mult_row(t,j,1/t.x[i][j]);
			for(k=0;k<j;k++)add_row(t,k,j,-t.x[k][j]);
			for(k=j+1;k<t.m;k++)add_row(t,k,j,-t.x[k][j]);
			}

		if(j>=col-1)return t;
		j++;i=j;
		}

	   }
	else i++;	

   	}/*end of for*/




   }





mat lin_eqn( mat a, mat b)
   {
   mat sol;
   mat t;
   int i,j,m,n,rank;
   int ci;  /*consistency indicator*/

   /*This function takes a matrix A and a vector(mat) b and returns a 
   vector(mat) x such that Ax=b,using G-inv if necessary.returns an 
   arbitrary vector if system is incostintent.*/

   if((a.m!=b.m)||(b.n!=1))
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}

   m=a.m;
   n=a.n;

   if(m>=n)
   	{
   	init_mat(&t,m,n+m+1);

   	for(i=0;i<m;i++)
   	for(j=0;j<n;j++)
   	   t.x[i][j]=a.x[i][j];
   	
   	for(i=0;i<m;i++)
   	for(j=0;j<m;j++)
	   {
   	   if(i==j)t.x[i][j+n]=1;
   	   else t.x[i][j+n]=0;
   	   }

   	for(i=0;i<m;i++) t.x[i][m+n]=b.x[i][0];
   	}
   else
   	{
   	init_mat(&t,n,n+n+1);
   	
   	for(i=0;i<m;i++)
   	for(j=0;j<n;j++)
   	   t.x[i][j]=a.x[i][j];
   	
   	for(i=m;i<n;i++)
   	for(j=0;j<n;j++)
   	   t.x[i][j]=0;
   	
   	for(i=0;i<n;i++)
   	for(j=0;j<n;j++)
   	   if(i==j)t.x[i][j+n]=1;
   	   else t.x[i][j+n]=0;
   	
   	for(i=0;i<m;i++) t.x[i][n+n]=b.x[i][0];
   	for(i=m;i<n;i++) t.x[i][n+n]=0;
   	}

   t=reduction_to_hcf(t,t.m,a.n);

   init_mat(&sol,a.n,1);

   for(i=0;i<sol.m;i++)sol.x[i][0]=t.x[i][t.n-1];

   rank=0;

   for(i=0;i<n;i++)rank+=t.x[i][i];

   if(m<=n)
   	{
   	if((m==n)&&(rank==n))return sol;
   	else
   	{
   	ci=1;
   	for(i=0;i<n;i++)
   	   if((t.x[i][i]*sol.x[i][0]==0)&&(t.x[i][i]+sol.x[i][1]!=0))ci=0;
   	if(ci==1)
   	   {
   	 /*  printf("\nNo unique solution,returning a particular solution");*/
   	   return sol;
   	   }
   	/*printf("\nEquations inconsistent,returning arbitrary vector.");*/
   	return sol;
   	}
   	}

   else 
   	{
   	ci=1;
   	for(i=n;i<m;i++)
   	   if(t.x[i][t.n-1]!=0)ci=0;
   	if(ci==1)
   	for(i=0;i<n;i++)
   	   if((t.x[i][i]*sol.x[i][0]==0)&&(t.x[i][i]+sol.x[i][1]!=0))ci=0;
   	
   	if(ci==1)
   	   {
   	   /*printf("\nNo unique solution,returning a particular solution");*/
   	   return sol;
   	   }
 /*  	printf("\nEquations inconsistent,returning arbitrary vector.");*/
   	return sol;

   	}

   }





float norm(mat a)
   {
   float res=0;
   int i;
   if(a.n!=1)
   	{
   	printf("\nInvalid matrix operation attempted...");
   	exit(1);
   	}
   for(i=0;i<a.m;i++)res+=(a.x[i][0] * a.x[i][0]); 
   return res;
   }





mat inverse( mat a)
   {
   mat sol;
   mat t;
   int i,j,m,n,rank;
   int ci;  /*consistency indicator*/

   init_mat(&sol,a.n,a.m);


   /*This function takes a matrix A and returns its inverse(G-inv if sing)*/

/*   if((a.m!=a.n))printf("\nNot a square matrix, returning g-inverse...");*/

   m=a.m;
   n=a.n;

   if(m>=n)
   	{
   	init_mat(&t,m,n+m);

   	for(i=0;i<m;i++)
   	for(j=0;j<n;j++)
   	   t.x[i][j]=a.x[i][j];
   	
   	for(i=0;i<m;i++)
   	for(j=0;j<m;j++)
	   {
   	   if(i==j)t.x[i][j+n]=1;
   	   else t.x[i][j+n]=0;
   	   }

   	}
   else
   	{
   	init_mat(&t,n,n+n);
   	
   	for(i=0;i<m;i++)
   	for(j=0;j<n;j++)
   	   t.x[i][j]=a.x[i][j];
   	
   	for(i=m;i<n;i++)
   	for(j=0;j<n;j++)
   	   t.x[i][j]=0;
   	
   	for(i=0;i<n;i++)
   	for(j=0;j<n;j++)
   	   if(i==j)t.x[i][j+n]=1;
   	   else t.x[i][j+n]=0;
   	
   	}


   t=reduction_to_hcf(t,t.m,a.n);
   for(i=0;i<sol.m;i++)
     for(j=0;j<sol.n;j++)
       sol.x[i][j]=t.x[i][j+n];

   rank=0;

   for(i=0;i<n;i++)rank+=t.x[i][i];

/* if((m==n)&&(rank!=m))printf("\nsingular matrix,returning g-inverse...");*/
   return sol;
   }








/*         LU decompn                */



float determinant(mat A)
{
  int i,j,k,n,p,s;
  mat AA,L,U;
  float det;

  if(A.m!=A.n){printf("\nImproper matrix operation attempted.\n");exit(0);}

  n=A.m;
  p=2*n;
  init_mat(&AA, n, p);
  init_mat(&L, n, n);
  init_mat(&U, n, p);

  for(i=0;i<n;i++)
    {
      for(j=0;j<n;j++){
	AA.x[i][j]=A.x[i][j];
	L.x[i][j]=0;
	if(i==j)U.x[i][j]=1;else U.x[i][j]=0;
      }
      for(j=n;j<2*n;j++){
	if(j-n==i)A.x[i][j]=1;
	else A.x[i][j]=0;
      }
    }


  for(k=0;k<n;k++)
    {
      for(i=k;i<n;i++){
	L.x[i][k]=AA.x[i][k];
	for(s=0;s<k;s++)L.x[i][k]-=L.x[i][s]*U.x[s][k];
      }


      for(j=k+1;j<p;j++){
	U.x[k][j]=AA.x[k][j];
	for(s=0;s<k;s++)U.x[k][j]-=L.x[k][s]*U.x[s][j];
	if(L.x[k][k]!=0)U.x[k][j]/=L.x[k][k];
      }
    }


  det=1;
  for(k=0;k<n;k++)det*=L.x[k][k];
  return det;
}




#endif


