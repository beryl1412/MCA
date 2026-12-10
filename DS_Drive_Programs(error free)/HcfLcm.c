#include<stdio.h>

int main(void)
{ int a = 42;
  int b = 12;
  int max = 0;
  int hcf = 1;
  int lcm = 1;
  
  if(a<b)
  { max = a;  }
  else
  { max = b;  }
  for(int i=1;i<=max;i++)
  {  if((a%i==0) && (b%i==0))
     { hcf = i;  }
  }
  lcm = (a*b)/hcf;
  printf("\n H.C.F: %d\n",hcf);
  printf("\n L.C.M: %d\n",lcm);
  return 0;
}


