#include <assert.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "../st.h"
#include "../bidi.h"

#define COL 40

void *
xmalloc(size_t n)
{
	void *p = malloc(n);
	assert(p);
	return p;
}

void *
xrealloc(void *p, size_t n)
{
	assert((p = realloc(p, n)));
	return p;
}

static Bidi b;
static int failed;

static int
fill(Glyph *line, int col, const wchar_t *s)
{
	int x = 0, k, w;

	memset(line, 0, col * sizeof(*line));
	for (; *s && x < col; s++) {
		w = wcwidth(*s);
		if (w == 0) {
			for (k = 0; x && k < MARKS && line[x-1].marks[k]; k++)
				;
			if (x && k < MARKS)
				line[x-1].marks[k] = *s;
			continue;
		}
		if (w == 2 && x + 1 >= col)
			break;
		line[x].u = *s;
		if (w == 2) {
			line[x++].mode = ATTR_WIDE;
			line[x].mode = ATTR_WDUMMY;
		}
		x++;
	}
	for (k = x; k < col; k++)
		line[k].u = ' ';
	return x;
}

static void
sound(const Glyph *line, int col)
{
	int x;

	for (x = 0; x < col; x++) {
		assert(BETWEEN(b.tolog[x], 0, col - 1));
		assert(BETWEEN(b.tovis[x], 0, col - 1));
		assert(b.tovis[b.tolog[x]] == x);
		if (b.vis[x].mode & ATTR_WIDE && !(line[col-1].mode & ATTR_WIDE))
			assert(x + 1 < col && b.vis[x+1].mode & ATTR_WDUMMY);
	}
}

static void
checkcut(const wchar_t *text, const wchar_t *want, int asked, int align,
         Rune before, Rune after)
{
	Glyph line[COL];
	wchar_t got[COL + 1];
	int x, n = 0, end, len = before || after ? (int)wcslen(text) : COL;

	fill(line, len, text);
	bidilayout(&b, line, len, asked, align, before, after);
	sound(line, len);
	for (end = len; end > 0 && b.vis[end-1].u == ' '; end--)
		;
	for (x = 0; x < end; x++)
		if (!(b.vis[x].mode & ATTR_WDUMMY))
			got[n++] = b.vis[x].u;
	got[n] = 0;
	if (wcscmp(got, want)) {
		printf("text %ls\nwant %ls\ngot  %ls\n", text, want, got);
		failed = 1;
	}
}

static void
check(const wchar_t *text, const wchar_t *want, int asked, int align)
{
	checkcut(text, want, asked, align, 0, 0);
}

int
main(void)
{
	static const wchar_t *bits[] = {
		L"ا", L"ل", L"لا", L"ب", L"أ", L"َ", L"ّ", L"ـ", L"ש", L"a", L"Z",
		L"1", L"٣", L" ", L"   ", L"|", L" | ", L"│", L"(", L")", L"漢",
		L"\u200c", L"\u200d", L"\u200f", L"\u0301", L".", L"/", L"گ", L"ﻼ",
	};
	Glyph line[100];
	wchar_t text[400];
	int i, k, col;

	setlocale(LC_ALL, "C.UTF-8");

	check(L"plain (text) | here", L"plain (text) | here", -1, 1);
	check(L"بيت", L"\uFE96\uFEF4\uFE91", -1, 0);
	check(L"a بيت b", L"a \uFE96\uFEF4\uFE91 b", -1, 1);
	check(L"دار", L"راد", -1, 0);
	check(L"دار", L"                                     راد", -1, 1);
	check(L"  دار", L"                                   راد", -1, 1);
	check(L"دار (12)", L"(12) راد", -1, 0);
	check(L"دار a.b", L"a.b راد", -1, 0);
	check(L"a دار 12 b", L"a 12 راد b", -1, 0);
	check(L"دار | دور", L"راد | رود", -1, 1);
	check(L"│دار│a│", L"│راد│a│", -1, 1);
	check(L"دار   دور", L"راد   رود", -1, 1);
	check(L"دار.txt", L"راد.txt", -1, 1);
	check(L"دار.txt   a", L"راد.txt   a", -1, 1);
	check(L"دار دار.txt", L"txt.راد راد", -1, 0);
	check(L"  12 دار", L"  12 راد", -1, 1);
	check(L"12 دار", L"راد 12", -1, 0);
	check(L"│  3 دار│ 4 دور", L"│  3 راد│ 4 رود", -1, 1);
	check(L"/دار", L"/راد", -1, 1);
	check(L"- دار", L"راد -", -1, 0);
	check(L"> دار", L"> راد", -1, 1);
	check(L"  > دار", L"  > راد", -1, 1);
	check(L"❯ دار دور", L"❯ رود راد", -1, 1);
	check(L"$ دار a", L"$ a راد", -1, 1);
	check(L"❯\u00a0دار دور", L"❯\u00a0رود راد", -1, 1);
	check(L"❯\u00a0", L"❯\u00a0", -1, 1);
	check(L"~ ❯ دار دور", L"~ ❯ رود راد", -1, 1);
	check(L"~ ❯", L"~ ❯", -1, 1);
	check(L"~/a ❯ دار دور", L"~/a ❯ رود راد", -1, 1);
	check(L"~/دار ❯ دور", L"~/راد ❯ رود", -1, 1);
	check(L"~/دار ❯ ls", L"~/راد ❯ ls", -1, 1);
	check(L"~/a main 7s ❯ دار", L"~/a main 7s ❯ راد", -1, 1);
	check(L"~ $ دار", L"~ $ راد", -1, 1);
	check(L"│~ ❯ دار │ دور", L"│~ ❯ راد │ رود", -1, 1);
	check(L"12 > دار", L"راد < 12", -1, 0);
	check(L"دار ❯ دور", L"رود ❮ راد", -1, 0);
	check(L"> a دار", L"> a راد", -1, 1);
	check(L"│> دار    │", L"│> راد    │", -1, 1);
	check(L"│ > دار │ دور", L"│ > راد │ رود", -1, 1);
	check(L">دار", L"راد<", -1, 0);
	check(L"دار > دور", L"رود < راد", -1, 0);
	check(L"> دار", L"راد <", 1, 0);
	check(L"abc", L"abc", 1, 0);
	check(L"abc.", L".abc", 1, 0);
	check(L"لا", L"\uFEFB", -1, 0);
	check(L"لَا", L"\uFEFB", -1, 0);
	check(L"بلا", L"\uFEFC\uFE91", -1, 0);
	check(L"ب\u200cب", L"بب", -1, 0);
	check(L"\uFEAC\uFEEC\uFE91", L"\uFE90\uFEEB\u0630", -1, 0);
	check(L"\uFEDD\uFEFC\uFEB4\uFEE3", L"\uFEE2\uFEB3\uFEFC\uFEDF", -1, 0);
	check(L"\uFEFC", L"\uFEFB", -1, 0);
	check(L"\uFB57\uFB94", L"\uFB93\uFB58", -1, 0);

	checkcut(L"بي", L"\uFEF4\uFE91", -1, 1, 0, L'ت');
	checkcut(L"بي", L"\uFEF4\uFE91", -1, 1, 0, L'ا');
	checkcut(L"تب", L"\uFE90\uFE98", 1, 1, L'ي', 0);
	checkcut(L"تب", L"\uFE90\uFE97", 1, 1, L'ر', 0);
	checkcut(L"بل", L"\uFEE0\uFE91", -1, 0, 0, L'ا');
	checkcut(L"اب", L"ب\uFE8E", 1, 0, L'ل', 0);
	checkcut(L"ab", L"ab", 0, 0, L'ل', L'ب');

	srand(7);
	for (i = 0; i < 300000; i++) {
		col = 1 + rand() % 100;
		text[0] = 0;
		for (k = rand() % 100; k > 0; k--)
			wcscat(text, bits[rand() % LEN(bits)]);
		fill(line, col, text);
		bidilayout(&b, line, col, rand() % 3 - 1, rand() % 2,
		           rand() % 2 ? bits[rand() % 5][0] : 0,
		           rand() % 2 ? bits[rand() % 5][0] : 0);
		sound(line, col);
	}
	bidifree(&b);
	if (!failed)
		puts("layout: all good");
	return failed;
}
