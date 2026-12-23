#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include <fribidi.h>

#include "../st.h"
#include "../bidi.h"

#define ROWS 8

void *
xmalloc(size_t n)
{
	void *p = malloc(n);
	if (!p)
		exit(1);
	return p;
}

void *
xrealloc(void *p, size_t n)
{
	if (!(p = realloc(p, n)))
		exit(1);
	return p;
}

static const char *
formof(const Glyph *line, const Bidi *b, int x)
{
	static const char *names[] = { "isolated", "final", "initial", "medial" };
	const Glyph *g = &b->vis[b->tovis[x]];
	Rune letters[2], first[2];
	int back = 0, type = fribidi_get_joining_type(line[x].u);

	if (g->mode == ATTR_WDUMMY && b->tovis[x] > 0) {
		g = &b->vis[b->tovis[x]-1];
		if (lettersof(g->u, letters) == 2)
			return g->u & 1 ? "initial" : "medial";
	}
	if (lettersof(g->u, letters) == 2)
		return "final";
	if (type != FRIBIDI_JOINING_TYPE_D && type != FRIBIDI_JOINING_TYPE_R)
		return "none";
	if (letters[0] == g->u)
		return "isolated";
	while (back < 3 && lettersof(g->u - back - 1, first) == 1 && first[0] == letters[0])
		back++;
	return names[back];
}

static void
answer(const wchar_t *s, int col)
{
	static Glyph line[ROWS][256];
	static int letter[ROWS][256];
	Bidi b = { 0 };
	Rune before, after;
	int count[ROWS] = { 0 }, x = 0, y = 0, n = 0, k, w, rtl = -1, last, lx = 0, ly = 0;

	memset(line, 0, sizeof(line));
	for (; *s; s++) {
		if (!(w = wcwidth(*s))) {
			for (k = 0; n && k < MARKS; k++) {
				if (!line[ly][lx].marks[k]) {
					line[ly][lx].marks[k] = *s;
					break;
				}
			}
			continue;
		}
		if (x + w > col) {
			x = 0;
			if (++y == ROWS)
				exit(1);
		}
		line[y][x].u = *s;
		letter[y][x] = n++;
		lx = x;
		ly = y;
		if (w == 2) {
			line[y][x].mode = ATTR_WIDE;
			line[y][x+1].mode = ATTR_WDUMMY;
			letter[y][x+1] = -1;
		}
		x += w;
		count[y] = x;
	}
	last = y;
	putchar('[');
	for (y = 0; y <= last; y++) {
		for (x = count[y]; x < col; x++)
			line[y][x].u = ' ';
		before = y && isarabic(line[y-1][col-1].u) ? line[y-1][col-1].u : 0;
		for (k = 0; before && k < MARKS; k++)
			if (line[y-1][col-1].marks[k] == 0x200C)
				before = 0;
		after = y < last && isarabic(line[y+1][0].u) ? line[y+1][0].u : 0;
		bidilayout(&b, line[y], col, y ? rtl : -1, 0, before, after);
		rtl = b.rtl;
		printf("%s{\"order\": [", y ? ", " : "");
		for (x = k = 0; x < col; x++)
			if (b.tolog[x] < count[y] && letter[y][b.tolog[x]] >= 0)
				printf("%s%d", k++ ? ", " : "", letter[y][b.tolog[x]]);
		printf("], \"forms\": [");
		for (x = k = 0; x < count[y]; x++)
			if (letter[y][x] >= 0)
				printf("%s\"%s\"", k++ ? ", " : "", formof(line[y], &b, x));
		printf("]}");
	}
	puts("]");
	bidifree(&b);
}

int
main(void)
{
	char buf[4096], *text;
	wchar_t wide[1024];

	setlocale(LC_ALL, "C.UTF-8");
	while (fgets(buf, sizeof(buf), stdin)) {
		buf[strcspn(buf, "\n")] = 0;
		if (!(text = strchr(buf, '\t')))
			return 1;
		*text++ = 0;
		if (mbstowcs(wide, text, LEN(wide)) >= LEN(wide) || atoi(buf) < 1 || atoi(buf) > 255)
			return 1;
		answer(wide, atoi(buf));
	}
	return 0;
}
