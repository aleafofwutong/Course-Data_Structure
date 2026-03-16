#include<stdio.h>
int x[10000];
int flag[10000];
int i=0;
int main(){
	static int a;
	scanf("%d",&a);
	while(a!=-1){
		x[i]=a;
		flag[x[i]]=1;
		i++;
		scanf("%d",&a);	
	}
	x[i]=-1;
		scanf("%d",&a);
	while(a!=-1){
		if(flag[a]){
			flag[a]=0;
		}
			scanf("%d",&a);
	}
	int t=0;
	for(int j=0;j<i;j++){
		if(flag[x[j]]){
			if(t){
				printf(" ");
			}
			printf("%d",x[j]);
			t++;
		}
	}
	
}
