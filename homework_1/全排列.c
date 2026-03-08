#include <stdio.h>
#include<stdlib.h>
#include<string.h>
void dfs(int n,int count,int* tmp,int* flags){
	if(count+1==n){
		for(int i=0;i<n;i++){
			if(flags[i]==0){
				tmp[count]=i+1;
				break;
			}
		}
		for(int i=0;i<n-1;i++){
			printf("%d ",tmp[i]);
		}
		printf("%d",tmp[n-1]);
		printf("\n");
		return;
	}
	for(int i=0;i<n;i++){
		if(flags[i]){
			continue;
		}
		tmp[count]=i+1;
		flags[i]=1;
		dfs(n,count+1,tmp,flags);
		flags[i]=0;
		
	}
}
int tmp[15],flags[15];
int main(){
	int n,count=0;
	scanf("%d",&n);
	dfs(n,count,tmp,flags);
	
}
