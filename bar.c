#include <stdio.h>
#include <string.h>
#include <stdlib.h>
char a[1000000];

int main(){
	int count_table[256]={0};
	char c;
	int z=0;
	while(scanf("%c",&c)!=EOF){
		a[z]=c;
		z++;
	}
	int l=strlen(a),max=0;
	int t=0;
	for (int i=0;i<l;i++){
		t=a[i];
		count_table[t]++;
		if (count_table[t]>max)
			max=count_table[t];
		
	}
	for(int i=0;i<=max;i++){
		for(int j='a';j<='z';j++){
			if(max-count_table[j]<i){
				printf("*");
			}
			else
				printf(" ");
		}
		printf("\n");
	}
	for(int i='a';i<='z';i++){
		printf("%c",i);
	}
	
	
}

