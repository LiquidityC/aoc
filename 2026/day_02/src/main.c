#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define WAYPOINTS "roygbv"
static const char* waypoints = WAYPOINTS;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

static size_t walk(char target, size_t *start_idx)
{
	static size_t len = strlen(WAYPOINTS);

	size_t const _start_idx = !start_idx ? 0 : *start_idx;
	size_t idx = (_start_idx + 1) % len;
	char cur = waypoints[idx];
	size_t dist = 1;

	while (cur != target) {
		idx = (idx + 1) % len;
		cur = waypoints[idx];
		dist++;
	}

	if (start_idx) {
		*start_idx += dist;
	}
	return dist;
}

int main(int argc, char **argv)
{
	FILE *fp = fopen("input.txt", "r");
	if (fp == NULL) {
		fprintf(stderr, "No input.txt found\n");
		goto err;
	}



	int c;
	size_t dist = 0;
	size_t pos = 0;
	size_t char_count = 0;
	size_t shortest_from_red = 10;
	while ((c = fgetc(fp)) != EOF) {
		char ch = c;
		if (ch == '\n') {
			break;
		}
		dist += walk(ch, &pos);
		shortest_from_red = MIN(shortest_from_red , walk(ch, NULL));
		char_count++;
	}

	fclose(fp);

	printf("Part 1: %lu\n", dist);
	printf("Part 2: %lu\n", shortest_from_red + 6*(char_count-1));
	return 0;

err:
	if (fp != NULL)
		fclose(fp);
	return -1;
}
