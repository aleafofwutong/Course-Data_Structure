#include<stdio.h>
#include<stdlib.h>
#include<string.h>
char s[108];
int main(){
	char a;
	int i=0;
	int pow=0;
	int start=0,dot=0,end=0;
	while(scanf("%c",&a)!=EOF){
		if(a=='\n'){
			s[i]='\0';
			break;
		}
		if(a=='.'){
			dot=i;
		}
		s[i]=a;
		i++;
	}
	end=i-1;
	int l=strlen(s);
	for(int j=0;j<i;j++){
		if(s[j]=='0'||s[j]=='.'){
			continue;
		}
		start=j;
		break;
	}
	if(start>0){
		pow=start-1;
		if(start==end){
			printf("%ce-%d",s[start],pow);
		}
		else{
			printf("%c.",s[start]);
			
			for(int t=start+1;t<l;t++){
				printf("%c",s[t]);
			}
			printf("e-%d",pow);
		}
	}
	else if(dot>=1){
		int a=1;
		printf("%c.",s[0]);
		
		while(s[a]!='.'){
			printf("%c",s[a]);
			a++;
		}
		for(a++;a<l;a++){
			printf("%c",s[a]);
		}
		printf("e%d",dot-1);
	}
	return 0;
	
}
