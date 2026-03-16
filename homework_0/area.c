#include<stdio.h>
#include<stdlib.h>
int max(int a,int b){
	if(a>b){
		return a;
	}
	return b;
}
int min(int a,int b){
	if(a<b){
		return a;
	}
	return b;
}
int _abs(int a,int b){
	if(a>b){
		return a-b;
	}
	return b-a;
}
typedef struct point{
	int x;
	int y;
}Point;
typedef struct rectangle{
	Point A;
	Point B;
}Rect;

int is_in_gap(int a,int x,int b){
	return (a<=x&&x<=b)|(b<=x&&x<=a);
}
int middle_two(int a,int b,int c,int d){
	int* res=(int*)malloc(2*sizeof(int));
	res[0]=max(min(a,b),min(c,d));
	res[1]=min(max(a,b),max(c,d));
	return _abs(res[0],res[1]);
}
int isin(Rect A,Rect B){
	if((is_in_gap(A.A.x,B.B.x,A.B.x)&&is_in_gap(A.A.y,B.B.y,A.B.y))||(is_in_gap(A.A.x,B.A.x,A.B.x)&&is_in_gap(A.A.y,B.A.y,A.B.y))){
//相交
		return middle_two(A.A.x,A.B.x,B.A.x,B.B.x)*middle_two(A.A.y,A.B.y,B.A.y,B.B.y); 
	}
	else if((is_in_gap(A.A.x,B.A.x,A.B.x)&&is_in_gap(A.A.y,B.B.y,A.B.y))||(is_in_gap(A.A.x,B.B.x,A.B.x)&&is_in_gap(A.A.y,B.A.y,A.B.y))){
		return middle_two(A.A.x,A.B.x,B.A.x,B.B.x)*middle_two(A.A.y,A.B.y,B.A.y,B.B.y);
	}
	return 0;
}

int main(){
	int x,y;
	scanf("%d %d",&x,&y);
	Point A={x,y};
	scanf("%d %d",&x,&y);
	Point B={x,y};
	scanf("%d %d",&x,&y);
	Point C={x,y};
	scanf("%d %d",&x,&y);
	Point D={x,y};
	Rect a={A,B};
	Rect b={C,D};
	printf("%d",isin(a,b));
}
