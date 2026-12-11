#include <libcollections.h>
#include <libinput.h>

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

static bool is_square(Matrix *m, size_t x, size_t y, size_t side_size)
{
	if (y + side_size >= m->height) {
		return false;
	} else if (x + side_size >= m->width) {
		return false;
	}

	char tr, tl, br, bl;

	tl = m->data[y][x];
	tr = m->data[y][x + side_size];
	bl = m->data[y + side_size][x];
	br = m->data[y + side_size][x + side_size];

	return tl == '#' && tr == '#' && bl == '#' && br == '#';
}

static bool is_any_square(Matrix *m, size_t x, size_t y, size_t dx, size_t dy)
{
	if (dy > x || y + dy >= m->height) {
		return false;
	} else if (x + dx >= m->width) {
		return false;
	} else if (y + dy + dx >= m->height) {
		return false;
	} else if (dy > x + dx || dy > x) {
		return false;
	}

	char tr, tl, br, bl;

	tl = m->data[y][x]; // The 'top' point
	tr = m->data[y + dy][x + dx]; // The first point clockwise from 'top'
	br = m->data[y + dy + dx][x + dx - dy]; // The bottom point
	bl = m->data[y + dx][x - dy]; // The point counter clockwise from 'top'

	return tl == '#' && tr == '#' && bl == '#' && br == '#';
}

static size_t count_squares(Matrix *m)
{
	size_t count = 0;
	for (size_t i = 0; i < m->height; ++i) {
		for (size_t j = 0; j < m->width; ++j) {
			if (m->data[i][j] == '.') {
				continue;
			}
			for (size_t k = j + 1; k < m->width; ++k) {
				if (m->data[i][k] == '#' && is_square(m, j, i, k - j)) {
					count++;
				}
			}
		}
	}
	return count;
}

static size_t count_all_squares(Matrix *m)
{
	size_t count = 0;
	for (size_t y = 0; y < m->height; ++y) {
		for (size_t x = 0; x < m->width; ++x) {
			if (m->data[y][x] == '.') {
				continue;
			}
			for (size_t oy = y; oy < m->height; ++oy) {
				for (size_t ox = x + 1; ox < m->width; ++ox) {
					if (m->data[oy][ox] == '.') {
						continue;
					}
					size_t const dx = ox - x;
					size_t const dy = oy - y;
					if (is_any_square(m, x, y, dx, dy)) {
						count++;
					}
				}
			}
		}
	}
	return count;
}

int main(int argc, char **argv)
{
	Lines *lines = lines_read_file("./input.txt");
	Matrix *m = matrix_new(lines->length, lines->size);

	for (size_t i = 0; i < lines->size; ++i) {
		for (size_t j = 0; j < lines->length; ++j) {
			m->data[i][j] = lines->lines[i][j];
		}
	}

	printf("Part 1: %lu\n", count_squares(m));
	printf("Part 2: %lu\n", count_all_squares(m));

	matrix_free(m);
	lines_free(lines);
}
