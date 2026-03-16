#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
int is_prime(unsigned int a){
    if (a==2||a==3)
    {
        return 1;
    }
    if (a%3==0||a%2==0||a==1)
    {
        return 0;
    }
    
    double c=a;
    c=sqrt(c)+0.1;
    for (size_t i = 5,seq = 4; i <= c;seq=6-seq,i+=seq)
    {
        if (a%i==0)
        {
            return 0;
        }
        
    }
    return 1;
}
int antiseq(unsigned int a){
unsigned int b[15]={0},i=0,j=0,res=0;
while (a!=0)
{
    b[i]=a%10;
    a/=10;
    i++;
}
while (j!=i)
{
    res*=10;
    res+=b[j++];
    
}


return res;

}


int main(){
    unsigned int input;
    scanf("%d",&input);
    if (is_prime(antiseq(input))&&is_prime(input))
    {
        printf("yes");
    }
    else{
        printf("no");
    }
    
}