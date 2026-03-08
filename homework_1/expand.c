#include<stdio.h>
#include <string.h>
#include<stdint.h>
char s[10000000];
void expand(char s[],int i){
	char end=s[i+1];
	for(char c=s[i-1]+1;c<end;c++){
		putchar(c);
	}
}
uint8_t table[128] = {
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,
	0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
	2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,
	0,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
	3,3,3,3,3,3,3,3,3,3,3,0,0,0,0,0
};
int check(char s[],int i){
	
	
	if(i>=1){
		unsigned char a = (unsigned char)s[i-1];
		unsigned char b = (unsigned char)s[i+1];
		if(table[a]==table[b]&&(b>a))return 1;
	}
	return 0;
}
int main(){
	scanf("%s",s);
	int l=strlen(s);
	for(int i=0;i<l;i++){
		if(s[i]=='-' && check(s,i)){
			expand(s,i);
		}
		else
			printf("%c",s[i]);
	}
}
