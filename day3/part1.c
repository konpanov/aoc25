#include <stdio.h>
#include "../common.c"

#define MAXLEN 1000

int find_max(int8_t *bank, int from, int to);

int main(){
	printf("Start\n");
	int8_t banks[MAXLEN][MAXLEN];
	int num = 0;
	int row = 0;
	int col = 0;
	char input;
	int sum = 0;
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
		int first_pos = find_max(banks[i], 0, col-1);
		int second_pos = find_max(banks[i], first_pos+1, col);
		sum += banks[i][first_pos] * 10 + banks[i][second_pos];
	}
	printf("%d\n", sum);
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
