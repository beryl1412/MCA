#include <stdio.h>
int main(void) {
    int a[]={1,2,3,4,5}, b[]={6,7,8,9};
    int na=(int)(sizeof(a)/sizeof(a[0])), nb=(int)(sizeof(b)/sizeof(b[0]));
    int c[sizeof(a)/sizeof(a[0])+sizeof(b)/sizeof(b[0])];
    int i=0,j=0,k=0;
    while(i<na && j<nb) c[k++]=(a[i]<=b[j])?a[i++]:b[j++];
    while(i<na) c[k++]=a[i++];
    while(j<nb) c[k++]=b[j++];
    for(i=0;i<k;i++) printf("%d ",c[i]);
    putchar('\n');
    return 0;
}
