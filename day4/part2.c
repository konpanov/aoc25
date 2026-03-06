#include <stdio.h>
#include "../common.c"

#define MAXLEN 1000

int main(){
	printf("Start\n");
	int8_t grid[MAXLEN][MAXLEN];
	int8_t count[MAXLEN][MAXLEN];
	int num = 0;
	int row = 1;
	int col = 1;
	char input;
	int sum = 0;
	int updated = 1;
	while(scanf("%c", &input) == 1){
		if (input != '\n') {
			grid[row][col] = input == '@' ? 1 : 0;
			col++;
			num++;
		} else {
			row++;
			col=1;
		}
	}
	col = (num/(row-1))+1;

	for (int i = 1; i < row; i++) {
		for (int j = 1; j < col; j++) {
			if (grid[i][j]) {
				count[i-1][j]++;
				count[i-1][j+1]++;
				count[i-1][j-1]++;
				count[i][j+1]++;
				count[i][j-1]++;
				count[i+1][j]++;
				count[i+1][j+1]++;
				count[i+1][j-1]++;
			}
		}
	}

	while (updated) {
		updated = 0;
		for (int i = 1; i < row; i++) {
			for (int j = 1; j < col; j++) {
				if (grid[i][j] != 0 && count[i][j] < 4) {
					sum++;
					count[i-1][j]--;
					count[i-1][j+1]--;
					count[i-1][j-1]--;
					count[i][j+1]--;
					count[i][j-1]--;
					count[i+1][j]--;
					count[i+1][j+1]--;
					count[i+1][j-1]--;
					grid[i][j] = 0;
					updated = 1;
				}
			}
		}
	}
	printf("%d\n", sum);
}

