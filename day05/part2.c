#include <stdio.h>
#include <stdlib.h>

#include "../common.c"

#define MAXLEN 1000

struct range {
	int64_t start, end;
};

int compare_ranges(const void *a, const void *b) {
	struct range arg1 = *(const struct range*)a;
	struct range arg2 = *(const struct range*)b;
	if (arg1.start < arg2.start) return -1;
	if (arg1.start > arg2.start) return 1;
	return 0;
}

int main(){
	printf("Start\n");
	struct range ranges[MAXLEN];
	int64_t num = 0;
	int64_t count = 0;
	char buf[100];
	while(fgets(buf, sizeof buf, stdin) != NULL){
		if (buf[0] == '\n') break;
		struct range *r = &ranges[num++];
		sscanf(buf, "%lld-%lld", &r->start, &r->end);
	}

	qsort(ranges, num, sizeof(struct range), compare_ranges);

	struct range curr = ranges[0];
	for (int i = 1; i < num; i++){
		struct range r = ranges[i];
		if (r.start <= curr.end) {
			curr.end = curr.end > r.end ? curr.end : r.end;
		} else {
			count += curr.end - curr.start + 1;
			curr = r;
		}
	}
	count += curr.end - curr.start + 1;

	printf("%lld\n", count);
}
