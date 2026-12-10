#include<stdio.h>

int main(void)
{ char a = 'c';
  int asc = a;
  
  if((asc>64 && asc<91) || (asc>96 && asc<123))
  { printf("It's an alphabet.\n");  }
  else
  { printf("Not an alphabet.\n");  }
}


