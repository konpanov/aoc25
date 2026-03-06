#include <stdio.h>

int main() {
	int pos = 50;
	int count = 0;
	char side;
	int amount;
	while (scanf("%c%d\n", &side, &amount) == 2) {
		pos += amount * (1 - 2 * (side == 'L'));
		count += (pos % 100 == 0);
	}
	printf("%d\n", count);
	return 0;
}
