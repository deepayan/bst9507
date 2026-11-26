/* can be used only with the wstat program , though routines are standard
   and should be useful in general. However, nothing can be done, and 
   general routines, if necessary would have to be written separately.    */


float a_mean(float *);
float var(float *);
float std_dev(float *);
float mode(float *);
float median(float *);
float covar(float *,float *);
float corr(float *, float *);
void kwixort1(float *, int, int);



float a_mean(float *a)
	{
	int in;
	float x_bar=0.0;
	for (in=0;in<no_dat;in++)if(mask[in]==OFF)x_bar+=a[in];
	return x_bar/eff_no_dat;
	}


float var(float *a)
	{
	int in;
	float x_bar,var=0;
	x_bar=a_mean(a);
	for (in=0;in<no_dat;in++)if(mask[in]==OFF) var += ( (a[in]-x_bar) * a[in] );
	return var/eff_no_dat;
	}


float std_dev(float *a){return sqrt(var(a));}


float mode(float *a){return 0.0;}


float median(float *a)
   {
   int in,in2=0;
   float *dd=malloc(eff_no_dat*sizeof(float));

   for(in=0;in<no_dat;in++)if(mask[in]==OFF) {dd[in2]=a[in];in2++;}
   kwixort1(dd,0,eff_no_dat-1);
   if((eff_no_dat%2)==1)  return dd[(eff_no_dat-1)/2];
   else  return .5*(dd[eff_no_dat/2-1]+dd[eff_no_dat/2]);
   }
   



float covar(float *a, float *b)
   {
   int jk;
   float mean_a;
   float cov=0.0;

   mean_a=a_mean(a);

   for(jk=0;jk<no_dat;jk++)if(mask[jk]==OFF) cov+=((a[jk]-mean_a)*b[jk]);
   return cov/eff_no_dat;
   }



float corr(float *a, float *b)
   {
   return covar(a,b)/(std_dev(a)*std_dev(b));
   }




void kwixort1(float *y,int first,int last)
   {
   int right,left;
   int index;
   float temp;

   index=1;

   if(first>=last)return;
   left=first+1;right=last;
    
   while(index==1)
   	{
   	while(y[left]<=y[first]){left++;}
   	while(y[right]>y[first]){right--;} 
   
   	if(left>right)index=0;
   	else temp=y[left];y[left]=y[right];y[right]=temp;
   	}


   temp=y[first];y[first]=y[right];y[right]=temp;


   kwixort1(y,first,right-1);
   kwixort1(y,left,last);
   return;
   }

