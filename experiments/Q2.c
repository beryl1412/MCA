#include<stdio.h>

int add(int x, int y)
{ return x+y;	}

int main(void)
{
	int a, b;
	long total = 0;
	printf("Enter the 2 values:");
	scanf("%d %d", &a, &b);
	printf("Sum: %d",add(a,b));

	for(int i=0; i<1000000; i++)
	{	total += add(a,b);	}
	printf("\nDummy total: %ld\n",total);
	return 0;
}