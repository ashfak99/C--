#include<stdio.h>
#include<stdlib.h>
#include<signal.h>

void fpe_handler()
{
	printf("\nSIGFPE caught!!!\n");
	int z=1+2;
	printf("z=%d",z);
	exit(0);
}
int main()
{
	int x,y,z;
	printf("enter the two values\n");
	scanf("%d %d",&x,&y);
	signal(SIGFPE,fpe_handler);
	z=(x/y);
	printf("x/y=%d",z);
	return 0;

}
