//特喵的，明明能在后面的C++中出的题为什么要在C中来恶心人！
//(╯°□°）╯︵ ┻━┻
//(⋟﹏⋞)
// ·.  ·.
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
typedef struct element{
	int data;
	int is_operation;
}El;
typedef struct stack Stack;
struct stack{
	El array[10000];
	El* top;
	El (*pop)(Stack*);
	void (*push)(Stack*,El);
};
El pop(Stack* st){
	if((*st).top!=NULL){
		El ret=(*(*st).top);
		El rep={0,0};
		*(*st).top=rep;
		if((*st).top!=(*st).array){
			(*st).top--;
		}
		else (*st).top=NULL;
		return ret;
	}
	printf("error");
	exit(-1);
}
void push(Stack* st,El ch){
	if((*st).top!=NULL){
	*(++(*st).top)=ch;
	}
	else{
		(*st).top=(*st).array;
		*(*st).top=ch;
	}
	
}
void init_stack(Stack* st){
	(*st).pop=pop;
	(*st).push=push;
	(*st).top=NULL;
}
int is_op(char c){
	switch (c) {
	case '+':
		return 1;
		break;
	case '-':
		return 2;
		break;
	case '*':
		return 3;
		break;
	case '/':
		return 4;
		break;
	case '=':
		return 5;
		break;
	}
	return 0;
}
int cal(int l,int r,int opr){
	if(opr==1){
		return l+r;
	}
	else if(opr==2){
		return l-r;
	}
	else if(opr==3){
		return l*r;
	}
	else if(opr==4){
		return l/r;
	}
	exit(-1);
return -1;
}
int priority(int c){
	if(c>=3&&c<=4){
		return 2;
	}
	else if((c)<=2&&(c)>=1){
		return 1;
	}
	else if((c)==5){
		return 3;
	}
	else return 0;
}
char s[100000];
int main(){
	char z;
	int to=0;
	while(scanf("%c",&z)!=EOF){
		if(z=='\n'||z=='\0'||z=='='){
			break;
		}
		s[to]=z;
		to++;
	}
	int l=strlen(s);
	Stack cal_fmt,op;
	init_stack(&cal_fmt);
	init_stack(&op);
	for(int i=0;i<l;i++){
		if(s[i]==' '){
			continue;
		}
		else if(s[i]>='0'&&s[i]<='9'){
			int t=0;
			while(s[i]>='0'&&s[i]<='9'){
				t*=10;
				t+=s[i]-'0';
				
				i++;
			}
			i--;
			El a={t,0};
			cal_fmt.push(&cal_fmt,a);
		}
		else if(is_op(s[i])){
			El a={is_op(s[i]),1};
			if(op.top!=NULL&&priority((*op.top).data)>=priority(is_op(s[i]))){
				int r=cal_fmt.pop(&cal_fmt).data;
				int l=cal_fmt.pop(&cal_fmt).data;
				int operate=op.pop(&op).data;
				El ans={cal(l,r,operate),0};
				cal_fmt.push(&cal_fmt,ans);
				op.push(&op,a);
			}
			else {
				op.push(&op,a);
			}
			
		}
		else{
			printf("error");
		}
	}
	while(op.top!=NULL){
		int r=cal_fmt.pop(&cal_fmt).data;
		int l=cal_fmt.pop(&cal_fmt).data;
		int operate=op.pop(&op).data;
		El ans={cal(l,r,operate),0};
		cal_fmt.push(&cal_fmt,ans);
	}
	printf("%d",(*cal_fmt.top).data);
}


