#include curses
#include math

#include "matrix.h"

void ols_regn(mat x,mat y)
   {
   mat beta,xt,xtx,xty;

   xt=transpose(x);
   xty=mmult(xt,y);
   xtx=mmult(xt,x);

   beta=lin_eqn(xtx,xty);

   printm(beta);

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


