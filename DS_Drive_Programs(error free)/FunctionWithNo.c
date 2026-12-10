#include<stdio.h>
#include<math.h>

void mtable(int n)
{
  for(int i=1;i<=10;i++)
  { printf("%d * %d = %d\n",n,i,(n*i)); }
}

void fact(int n)
{
  
  int fact =1;
  for(int i=1;i<=n;i++)
  { fact*=i; }
  printf("Factorial: %d\n",fact);
}

void fibo(int n)
{
  int a = 0;
  int b = 1;

  printf("Fibonocci series: ");
  printf("%d ",a);
  printf("%d ",b);
  
  for(int i=3;i<=n;i++)
  { 
    int sum = a + b;
    printf("%d ",sum);
    a = b;
    b = sum;
  }
  printf("\n");
}

void noofdig(int n)
{
  int count = (n == 0) ? 1 : 0;
  for (; n != 0; n /= 10) count++;
  printf("No. of digits: %d\n",count);
}

void palindrome(int n)
{
  int rev = 0;
  int val = n;
  
  for(n;n!=0;n/=10)
  { int last = n%10;
    rev = (rev*10) + last;
  }
  
  if(val==rev)
  { printf("No. is palindrome\n");  }
  else
  { printf("No. is not palindrome\n");  }
}

void prime(int n) {
  if (n < 2) { printf("The no. is not a Prime.\n"); return; }
  int count = 0;
  for(int i=2;i<n;i++)
  { if(n%i==0)
    { count++; }
  }
  if(count==0)
  { printf("The no. is Prime.\n"); }
  else
  { printf("The no. is not a Prime.\n"); }
}

void armstrong(int n)
{
  int count = 0;
  int val = n;
  int sum = 0;
  int temp = n;
  if (temp == 0) count = 1;
  for (; temp != 0; temp /= 10) count++;
  temp = n;
  for (; temp != 0; temp /= 10)
  { int last = temp % 10; sum += (int)pow(last, count); }
  printf("%d,",count);
  printf("%d,",val);
  printf("%d\n",sum);
  if(sum==val)
  { printf("The no. is Armstrong.\n"); }
  else
  { printf("The no. is not a Armstrong.\n"); }

}

void factors(int n)
{
  printf("The factors are: 1");
  for(int i=2;i<=n;i++)
  { if(n%i==0)
    { printf(", %d",i); }
  }
  printf("\n");
}

void sumn(int n)
{
  int sum = 0;
  for(int i=1;i<=n;i++)
  { sum+=i; }
  printf("Sum: %d\n",sum);
}

int main()
{
  int n;
  printf("Enter the number: ");
  scanf("%d",&n);
  armstrong(n);
/*  mtable(n);  
  fact(n);
  fibo(n);
  noofdig(n);
  palindrome(n);
  prime(n);  
  
  factors(n);
  sumn(n); */
}




