#include<stdio.h>

int main(void)
{
  int num = 10;
  int pw = 3;
  int ans = 1;
  
  for(int i=0;i<pw;i++)
  { ans *= num; }
  
  printf("Power is:%d\n",ans);
  return 0;
}



