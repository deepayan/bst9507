

void load(screen *s, int x, int y, int row, int col)
{
int ii;
FILE *vout;
char ouname[30];

printf("\nfile[give 'tt' to print to screen]: ");
scanf("%s",ouname);

vout=fopen(ouname,"w");

fprintf(vout,"ê1;1;1;15;1;2;12;0{ @\n");

for(i=y;i<y+20;i+=2) 
   for(j=0;j<9;j++) 
	{
	   for(ii=x+15*j;ii<x+15*(j+1);ii++)  fprintf(vout,"%c",63+s->arr[ii][i+1]);
	   fprintf(vout,"/");
	   for(ii=x+15*j;ii<x+15*(j+1);ii++)  fprintf(vout,"%c",63+s->arr[ii][i+2]);
	   fprintf(vout,";\n");
	}

fprintf(vout,"ú");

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


