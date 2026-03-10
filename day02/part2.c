#include <stdio.h>
#include "../common.c"

int isEqualParts(int64_t value){
	int64_t log = log10_int64(value);
	for(int parts = 2; parts <= log; parts++){
		if (log % parts != 0) continue;
		int shift = pow_int64(10, log/parts);
		int64_t rest = value;
		int64_t left = rest % shift;
		int equal = 1;
		for(int part = 1; part < parts; part++){
			rest = rest / shift;
			int64_t right = rest % shift;
			equal = equal && left == right;
			if (!equal) break;
			left = right;
		}
		if (equal) return 1;
	}
	return 0;
}

int main(){
	printf("Start\n");
	int64_t start, end;
	int64_t sum = 0;
	int num = 100;
	while(scanf("%ld-%ld,", &start, &end) == 2){
		for(int64_t value = start; value <= end; value++){
			if (isEqualParts(value)) {
				sum += value;
			}
		}
		if (num ==0) break;
		num--;
	}
	printf("%ld\n", sum);
}
