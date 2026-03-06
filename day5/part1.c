#include <stdio.h>
#include "../common.c"

#define MAXLEN 1000

struct range {
	int64_t start, end;
};

int main(){
	printf("Start\n");
	struct range ranges[MAXLEN];
	int64_t ids[MAXLEN];
	int64_t range_num = 0;
	int64_t id_num = 0;
	int64_t count = 0;
	char buf[100];
	for(;;){
		if (fgets(buf, sizeof buf, stdin) && buf[0] == '\n') {
			break;
		} 
		struct range *r = &ranges[range_num];
		sscanf(buf, "%lld-%lld", &(*r).start, &(*r).end);
		range_num++;
	}
	for(;;){
		if (fgets(buf, sizeof buf, stdin) == 0) {
			break;
		}
		sscanf(buf, "%lld", &ids[id_num]);
		id_num++;
	}
	for (int64_t i=0; i < id_num; i++){
		for(int64_t j=0; j <range_num; j++){
			struct range r = ranges[j];
			if (r.start <= ids[i] && ids[i] <= r.end) {
				count++;
				break;
			}
		}
	}
	printf("count: %lld\n", count);
}

