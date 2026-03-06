#include <stdio.h>
#include "../common.c"

#define MAXLEN 1000

int find_max(int8_t *bank, int from, int to);
int64_t optimal_bank(int8_t *bank, int len, int count);

int main(){
	printf("Start\n");
	int8_t banks[MAXLEN][MAXLEN];
	int num = 0;
	int row = 0;
	int col = 0;
	char input;
	int64_t sum = 0;
	while(scanf("%c,", &input) == 1){
		if (input != '\n') {
			banks[row][col] = input - '0';
			col++;
			num++;
		} else {
			row++;
			col=0;
		}
	}
	col = num/row;

	for (int i = 0; i < row; i++) {
		sum += optimal_bank(banks[i], col, 12);;
	}
	printf("%ld\n", sum);
}

int64_t optimal_bank(int8_t *bank, int len, int count) {
	int64_t sum = 0;
	int from = 0;
	int to = len-count+1;
	for (int i = 0; i < count; i++){
		int pos = find_max(bank, from, to);
		sum *= 10;
		sum += bank[pos];
		from = pos+1;
		to++;
	}
	return sum;
}

int find_max(int8_t *bank, int from, int to) {
	int max_pos = from;
	for(int i=from+1; i<to; i++){
		if (bank[i] > bank[max_pos]) {
			max_pos = i;
		}
	}
	return max_pos;
}
