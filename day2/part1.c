#include <stdio.h>
#include "../common.c"


int main(){
	printf("Start\n");
	int64_t start, end;
	int64_t sum = 0;
	// int num = 9;
	while(scanf("%ld-%ld,", &start, &end) == 2){
		// printf("%ld to %ld\n", start, end);
		for(int64_t i = start; i <= end; i++){
			int64_t log = log10_int64(i);
			if (log % 2 != 0) continue;
			int shift = pow_int64(10, log/2);
			int64_t left = i / shift;
			int64_t right = i - (left * shift);
			// printf("%d, %d\n", i, right);
			if (left == right) {
				sum += i;
				printf("%d is invalid\n", i);
			}
		}
		// if (num == 0) break;
		// num--;
	}
	printf("%ld\n", sum);
}
