#include<stdio.h>
#include<stdlib.h>
#include<signal.h>
void fpe_handler()
{
	printf("\nSIGFPE caught\n");
	exit(0);
}
void int_handler()
{
        printf("\nSIGINT caught\n");
        exit(0);
}

int main() 
{
	int x,y,z;
	printf("Enter values:");
	scanf("%d%d",&x,&y);
	signal(SIGFPE,fpe_handler);
	signal(SIGINT,int_handler);
		z=(x/y);
	printf("X/y=%d",z);
	while(1)
	{
		z=x+y;
		printf("%d\n",z);
	}
	return 0;
}

