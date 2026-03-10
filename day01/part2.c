#include <stdio.h>
#include "../common.c"
// 6678 - too low
// 6706 - too high

int main() {
	int pos = -50;
	int count = 0;
	char side;
	int amount;
	printf("%d\n", pos);
	while (scanf("%c%d\n", &side, &amount) == 2) {
		if (amount == 0) continue;
		int inc = amount/100;
		amount %= 100;
		int new = pos + amount * (side == 'L' ? -1 : 1);
		inc += abs_int(new/100);
		if (new == 0) inc++;
		new %= 100;
		if (new * pos < 0) inc++;
		printf("%c%d: %d -> %d %d\n", side, amount, pos, new, inc);
		count += inc;
		pos = new;
	}
	printf("%d\n", count);
	return 0;
}
