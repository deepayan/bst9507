
extern float crand(void);

float normal(float mean,float var)
{
return mean+ (sqrt(var))*sqrt(-2*log(crand()))*cos(6.2831854*crand());
}


float cauchy(float t)
{
/*return t+tan((crand()-.5)*3.14159);*/
return t+normal(0,1)/normal(0,1);
}


float expon(float l)
{
return -1/l *log(crand());
}

int bin(int m,float p)
{
int d=0,i;
for (i=1;i<=m;i++) if(crand()<p) d++ ;
return d;
}


