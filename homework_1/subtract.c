#include<stdio.h>
#include<stdlib.h>
#include<string.h>
void clear_0(char* x) {
	int l = strlen(x);
	int i = 0;
	char* end = (x + l - 1);
	while ((*(x + i)) == '0' && (x + i) <= end) {
		i++;
	}
	char* start = x + i;
	int j = 0;
	for (; start + j <= end; j++) {
		*(x + j) = (*(start + j));
	}
	*(x + j) = '\0';
	if (strlen(x) == 0) {
		x[0] = '0';
		x[1] = '\0';
	}
}
int cmp(char* x, char* y) {
	int l = strlen(x);
	int r = strlen(y);
	if (l > r) {
		return 1;
	} else if (l < r) {
		return -1;
	} else {
		return strcmp(x, y);
	}
}
void substract(char* a, char* b, char* c) {
	int la = strlen(a);
	int lb = strlen(b);
	int i = la - 1;
	int j = lb - 1;
	int borrow = 0;
	int pos = 0;
	char temp[100] = {0};
	while (i >= 0) {
		int digit_a=a[i]-'0'-borrow;
		int digit_b=(j >= 0)?(b[j]-'0'):0;
		if (digit_a < digit_b) {
			digit_a += 10;
			borrow = 1;
		} else {
			borrow = 0;
		}
		temp[pos++]=(digit_a-digit_b)+'0';
		i--;
		j--;
	}
	int k = 0;
	for (int m = pos - 1; m >= 0; m--) {
		c[k++] = temp[m];
	}
	c[k] = '\0';
	clear_0(c);
}

int main() {
	char a[100];
	char b[100];
	char c[100] = {0};
	scanf("%s%s", a, b);
	clear_0(a);
	clear_0(b);
	int cmp_result = cmp(a, b);
	if (cmp_result > 0) {
		substract(a, b, c);
		printf("%s\n", c);
	} else if (cmp_result < 0) {
		substract(b, a, c);
		printf("-%s\n", c);
	} else {
		printf("0\n");
	}
	
	return 0;
}
