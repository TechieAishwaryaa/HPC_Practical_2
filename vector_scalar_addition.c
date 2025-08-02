#include<stdio.h>
#include<omp.h>

int main()
{
	int n=100000;
	float a[n];
	float scalar=5.0;
	for(int i=0;i<n;i++)
	{
		a[i]=i*1.0;
	}
	for(int j=0;j<=5;j++)
	{
		printf("%f ",a[j]);
	}
	printf("\n");
	double start=omp_get_wtime();
	#pragma omp parallel for 
	for(int i=0;i<n;i++)
	{
		a[i]=a[i]+scalar;
	}
	double end=omp_get_wtime();
	printf("Execution Time: %.2f\n",end-start);
	for(int k=0;k<=5;k++)
        {
                printf("%f ",a[k]);
        }
	printf("\n");
}
