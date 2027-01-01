/* SPDX-License-Identifier: GPL-3.0-only
 * Host unit tests for engine.c:  make engine-test */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../engine.h"
#include "../minijson.h"
#include "../pdb.h"
#include "../online.h"
#include "pdbgen.h"

static int fails, checks;
#define CHECK(c)                                                                   \
    do {                                                                           \
        checks++;                                                                  \
        if (!(c)) { fails++; fprintf(stderr, "%s:%d: FAIL %s\n", __FILE__, __LINE__, #c); } \
    } while (0)

static void keys(void)
{
    char b[4];
    CHECK(nt_camelot("Am") == 8 * 2 + 0);
    CHECK(nt_camelot("C") == 8 * 2 + 1);
    CHECK(nt_camelot("8A") == 16);
    CHECK(nt_camelot("08B") == 17);
    CHECK(nt_camelot("F#m") == 11 * 2);
    CHECK(nt_camelot("Gbm") == 11 * 2);
    CHECK(nt_camelot("Db") == 3 * 2 + 1);
    CHECK(nt_camelot("C#") == 3 * 2 + 1);
    CHECK(nt_camelot("Abm") == 1 * 2);
    CHECK(nt_camelot("E") == 12 * 2 + 1);
    CHECK(nt_camelot("Ebmin") == 2 * 2);                  /* Ebm = 2A */
    CHECK(nt_camelot("A minor") == 16);
    CHECK(nt_camelot("") == -1 && nt_camelot("13A") == -1 && nt_camelot("H") == -1);
    nt_camelot_str(nt_camelot("Bm"), b);
    CHECK(strcmp(b, "10A") == 0);

    int st;
    CHECK(nt_key_score(16, 16, &st) == 1.0f && st == 0);
    CHECK(nt_key_score(16, 18, &st) > 0.85f && st == 1);  /* 8A -> 9A */
    CHECK(nt_key_score(24, 2, &st) > 0.85f && st == 1);   /* 12A -> 1A wraps */
    CHECK(nt_key_score(16, 17, NULL) > 0.8f);             /* 8A -> 8B relative */
    CHECK(nt_key_score(16, 4, NULL) < 0.2f);              /* 8A -> 2A: far */
    CHECK(nt_key_score(-1, 16, NULL) == 0.5f);
}

/* The harmonic mixing chart DJs use, row by row: from (= Perfect), -1, +1, Energy Boost, Scale
 * Change, Diagonal, Jaw's, Mood Shifter. Every other pair must have no rule. */
static void harmonic_chart(void)
{
    static const char *const chart[24][8] = {
        { "1A", "12A", "2A", "3A", "1B", "12B", "8A", "4B" },
        { "2A", "1A", "3A", "4A", "2B", "1B", "9A", "5B" },
        { "3A", "2A", "4A", "5A", "3B", "2B", "10A", "6B" },
        { "4A", "3A", "5A", "6A", "4B", "3B", "11A", "7B" },
        { "5A", "4A", "6A", "7A", "5B", "4B", "12A", "8B" },
        { "6A", "5A", "7A", "8A", "6B", "5B", "1A", "9B" },
        { "7A", "6A", "8A", "9A", "7B", "6B", "2A", "10B" },
        { "8A", "7A", "9A", "10A", "8B", "7B", "3A", "11B" },
        { "9A", "8A", "10A", "11A", "9B", "8B", "4A", "12B" },
        { "10A", "9A", "11A", "12A", "10B", "9B", "5A", "1B" },
        { "11A", "10A", "12A", "1A", "11B", "10B", "6A", "2B" },
        { "12A", "11A", "1A", "2A", "12B", "11B", "7A", "3B" },
        { "1B", "12B", "2B", "3B", "1A", "2A", "8B", "10A" },
        { "2B", "1B", "3B", "4B", "2A", "3A", "9B", "11A" },
        { "3B", "2B", "4B", "5B", "3A", "4A", "10B", "12A" },
        { "4B", "3B", "5B", "6B", "4A", "5A", "11B", "1A" },
        { "5B", "4B", "6B", "7B", "5A", "6A", "12B", "2A" },
        { "6B", "5B", "7B", "8B", "6A", "7A", "1B", "3A" },
        { "7B", "6B", "8B", "9B", "7A", "8A", "2B", "4A" },
        { "8B", "7B", "9B", "10B", "8A", "9A", "3B", "5A" },
        { "9B", "8B", "10B", "11B", "9A", "10A", "4B", "6A" },
        { "10B", "9B", "11B", "12B", "10A", "11A", "5B", "7A" },
        { "11B", "10B", "12B", "1B", "11A", "12A", "6B", "8A" },
        { "12B", "11B", "1B", "2B", "12A", "1A", "7B", "9A" },
    };
    static const int rule[8] = { NT_RULE_PERFECT, NT_RULE_MINUS1, NT_RULE_PLUS1, NT_RULE_ENERGY, NT_RULE_SCALE,
                                 NT_RULE_DIAGONAL, NT_RULE_JAWS, NT_RULE_MOOD };
    int named = 0;
    for (int i = 0; i < 24; i++) {
        int from = nt_camelot(chart[i][0]);
        for (int j = 0; j < 8; j++) {
            CHECK(nt_key_rule(from, nt_camelot(chart[i][j])) == rule[j]);
            CHECK(nt_key_score(from, nt_camelot(chart[i][j]), NULL) >= 0.4f);
        }
        for (int to = 2; to < 26; to++) named += nt_key_rule(from, to) != NT_RULE_NONE;
    }
    CHECK(named == 24 * 8);
    CHECK(nt_key_rule(-1, 16) == NT_RULE_NONE && nt_key_rule_name(NT_RULE_NONE)[0] == 0);
    CHECK(strcmp(nt_key_rule_name(nt_key_rule(16, 15)), "Diagonal") == 0);    /* 8A > 7B */

    int out[4] = { 1, 2, 3, 4 };
    nt_reason why[4];
    memset(why, 0, sizeof why);
    why[0].key = 0.5f; why[1].key = 0.9f; why[2].key = 1.0f; why[3].key = 0.9f;
    nt_sort_by_key(out, why, 4);
    CHECK(out[0] == 3 && out[1] == 2 && out[2] == 4 && out[3] == 1);           /* stable */
}

static void tempo(void)
{
    double p;
    int hd;
    CHECK(nt_bpm_score(124, 124, &p, &hd) > 0.99f && fabs(p) < 1e-9 && !hd);
    float s2 = nt_bpm_score(124, 126, &p, &hd);
    CHECK(s2 > 0.8f && p < 0);                            /* faster track pitched down */
    CHECK(nt_bpm_score(124, 140, NULL, NULL) < 0.01f);
    CHECK(nt_bpm_score(140, 70, &p, &hd) > 0.7f && hd);   /* half time */
    CHECK(nt_bpm_score(0, 120, NULL, NULL) == 0.45f);
}

static void identity(void)
{
    char n[128];
    CHECK(nt_ident("Daft Punk", "One More Time") == nt_ident("DAFT PUNK", "One More Time (Original Mix)"));
    CHECK(nt_ident("Beyoncé", "Cuff It") == nt_ident("Beyonce", "CUFF IT"));
    CHECK(nt_ident("Artist feat. Guest", "Song") == nt_ident("Artist", "Song"));
    CHECK(nt_ident("A", "Song feat. Guest") == nt_ident("A", "Song"));
    CHECK(nt_ident("A", "Song (Fisher Remix)") != nt_ident("A", "Song"));
    CHECK(nt_ident("A", "Song (feat. B) [Extended Mix]") == nt_ident("A", "Song"));
    CHECK(nt_ident("A & B", "Song") == nt_ident("A", "Song"));
    nt_normalize("Café del Mar (Energy 52 Remix)", n, sizeof n);
    CHECK(strcmp(n, "cafe del mar energy 52 remix") == 0);
}

static void pairmap(void)
{
    nt_pairmap m = { 0 };
    for (uint32_t i = 1; i < 5000; i++) nt_pair_add(&m, i, i * 7, 1);
    nt_pair_add(&m, 3, 21, 2);
    CHECK(nt_pair_get(&m, 3, 21) == 3.0f);
    CHECK(nt_pair_get(&m, 21, 3) == 0.0f);
    CHECK(nt_pair_get(&m, 4999, 4999 * 7) == 1.0f);
    nt_pair_set(&m, 3, 21, 1);
    CHECK(nt_pair_get(&m, 3, 21) == 3.0f);
    nt_pair_free(&m);
}

static void ranking(void)
{
    nt_lib L;
    CHECK(nt_lib_init(&L, 100) == 0);
    int a = nt_lib_add(&L, 0, 1, "Now", "DJ One", "", "Am", 124, 360);
    int good = nt_lib_add(&L, 0, 2, "Next Good", "DJ Two", "", "Em", 125, 360);   /* 9A, +0.8% */
    int key_bad = nt_lib_add(&L, 0, 3, "Clash", "DJ Three", "", "F#", 124, 360);  /* 2B */
    int far = nt_lib_add(&L, 0, 4, "Too Fast", "DJ Four", "", "Am", 150, 360);
    int known = nt_lib_add(&L, 0, 5, "Classic Follow", "DJ Five", "", "Dm", 122, 360); /* 7A, 1.6% */
    int dup = nt_lib_add(&L, 1, 77, "Now", "DJ One", "", "Am", 124, 360);           /* same song, USB 2 */
    CHECK(nt_lib_add(&L, 0, 2, "Next Good", "DJ Two", "", "Em", 125, 360) == good);  /* dedup */
    CHECK(L.n == 6);
    nt_lib_in_playlist(&L, a, 0, "Deep");
    nt_lib_in_playlist(&L, good, 0, "Deep");
    nt_lib_in_playlist(&L, key_bad, 1, "Peak");
    nt_pair_add(&L.pairs, L.t[a].ident, L.t[known].ident, 3);
    int tags[2] = { nt_tag_index(&L, "Deep House"), nt_tag_index(&L, "house") };
    int w[2] = { 100, 60 };
    nt_set_tags(&L, L.t[a].ident, tags, w, 2);
    nt_set_tags(&L, L.t[good].ident, tags, w, 2);

    nt_ctx c = { NT_FLOW_SMOOTH, 1, NULL };
    int out[NT_MAX_RESULTS];
    nt_reason why[NT_MAX_RESULTS];
    int n = nt_rank(&L, &c, a, 0, 5, out, why);
    CHECK(n >= 2);
    CHECK(out[0] == known);                               /* a transition you play wins */
    int pos_bad = -1, pos_far = -1, pos_dup = -1;
    for (int i = 0; i < n; i++) {
        if (out[i] == key_bad) pos_bad = i;
        if (out[i] == far) pos_far = i;
        if (out[i] == dup) pos_dup = i;
    }
    CHECK(pos_far < 0);                                   /* 21% off: never suggested */
    CHECK(pos_dup < 0);                                   /* the playing song itself */
    CHECK(pos_bad < 0 || pos_bad > 1);
    char s[96];
    for (int i = 0; i < n; i++) {
        nt_reason_str(&L, &why[i], a, out[i], s, sizeof s);
        printf("  next %d: %-16s %.3f  %s\n", i + 1, nt_str(&L, L.t[out[i]].title), why[i].total, s);
    }
    for (int i = 0; i < n; i++)
        if (out[i] == known) CHECK(why[i].pair_count == 3);

    /* a song in the library twice (two ids) is suggested once */
    int twin = nt_lib_add(&L, 0, 99, "Next Good", "DJ Two", "", "Em", 125, 360);
    CHECK(twin >= 0 && twin != good);
    n = nt_rank(&L, &c, a, 0, 5, out, why);
    int copies = 0;
    for (int i = 0; i < n; i++) copies += L.t[out[i]].ident == L.t[good].ident;
    CHECK(copies == 1);
    /* ...and it is the copy you sorted: in a playlist, with stars */
    L.t[twin].rating = 4;
    nt_lib_in_playlist(&L, twin, 1, "Peak");
    n = nt_rank(&L, &c, a, 0, 5, out, why);
    int shown = -1;
    for (int i = 0; i < n; i++)
        if (L.t[out[i]].ident == L.t[good].ident) shown = out[i];
    CHECK(shown == twin);
    for (int i = 1; i < n; i++) CHECK(why[i - 1].total >= why[i].total);

    /* excluded tracks never come back */
    uint8_t ex[100] = { 0 };
    ex[known] = 1;
    c.excluded = ex;
    n = nt_rank(&L, &c, a, 0, 5, out, why);
    for (int i = 0; i < n; i++) CHECK(out[i] != known);
    c.excluded = NULL;

    /* a chain never repeats a song and starts with a good first step */
    n = nt_chain(&L, &c, a, 0, 4, out, why);
    CHECK(n >= 2);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) CHECK(L.t[out[i]].ident != L.t[out[j]].ident);
    for (int i = 0; i < n; i++) {
        CHECK(L.t[out[i]].ident != L.t[a].ident);
        printf("  chain %d: %s\n", i + 1, nt_str(&L, L.t[out[i]].title));
    }

    /* flow: building up prefers the natively faster track */
    nt_reason r1, r2;
    nt_ctx up = { NT_FLOW_UP, 0, NULL }, down = { NT_FLOW_DOWN, 0, NULL };
    nt_score(&L, &up, a, 0, good, &r1);
    nt_score(&L, &down, a, 0, good, &r2);
    CHECK(r1.total > r2.total);
    nt_lib_free(&L);
}

/* The energy tabs: Build up and Cool down must not show the same first track. */
static void energy(void)
{
    nt_lib L;
    CHECK(nt_lib_init(&L, 16) == 0);
    int a = nt_lib_add(&L, 0, 1, "Now", "A", "", "Am", 124, 300);
    int faster = nt_lib_add(&L, 0, 2, "Faster", "B", "", "Em", 127, 300);    /* 9A, natively faster */
    int slower = nt_lib_add(&L, 0, 3, "Slower", "C", "", "Dm", 121, 300);    /* 7A, natively slower */
    int same = nt_lib_add(&L, 0, 4, "Same", "D", "", "Am", 124, 300);
    int out[NT_MAX_RESULTS];
    nt_reason why[NT_MAX_RESULTS];
    nt_ctx up = { NT_FLOW_UP, 0, NULL }, down = { NT_FLOW_DOWN, 0, NULL }, smooth = { NT_FLOW_SMOOTH, 0, NULL };
    CHECK(nt_rank(&L, &up, a, 0, 3, out, why) == 3 && out[0] == faster);
    CHECK(nt_rank(&L, &down, a, 0, 3, out, why) == 3 && out[0] == slower);
    CHECK(nt_rank(&L, &smooth, a, 0, 3, out, why) == 3 && out[0] == same);
    nt_lib_free(&L);
}

static void big(void)
{
    nt_lib L;
    CHECK(nt_lib_init(&L, NT_MAX_TRACKS) == 0);
    static const char *const K[] = { "Am", "Em", "Bm", "F#m", "C", "G", "D", "Dm", "Gm", "Cm" };
    char t[32], a[32];
    unsigned seed = 7;
    for (int i = 0; i < NT_MAX_TRACKS; i++) {
        seed = seed * 1103515245u + 12345u;
        snprintf(t, sizeof t, "Track %d", i);
        snprintf(a, sizeof a, "Artist %u", (seed >> 8) % 900);
        int ix = nt_lib_add(&L, 0, (uint32_t)i + 1, t, a, "", K[(seed >> 16) % 10],
                            100 + (seed >> 4) % 50, 300);
        nt_lib_in_playlist(&L, ix, (int)((seed >> 12) % 300), "pl");
    }
    CHECK(L.n == NT_MAX_TRACKS);
    CHECK(nt_lib_add(&L, 0, 999999, "x", "y", "", "", 120, 1) == -1);
    nt_ctx c = { 0, 1, NULL };
    int out[NT_MAX_RESULTS];
    nt_reason why[NT_MAX_RESULTS];
    CHECK(nt_rank(&L, &c, 5, 0, 10, out, why) == 10);
    for (int i = 1; i < 10; i++) CHECK(why[i - 1].total >= why[i].total);
    CHECK(nt_chain(&L, &c, 5, 0, 10, out, why) == 10);
    nt_lib_free(&L);
}

static void json(void)
{
    const char *doc = "{\"similartracks\":{\"track\":[{\"name\":\"Song \\u00e9\",\"match\":0.83,"
                      "\"artist\":{\"name\":\"X\"}},{\"name\":\"B\",\"match\":\"0.5\",\"artist\":{\"name\":\"Y\"}}]}}";
    mj_doc d;
    CHECK(mj_parse(&d, doc, strlen(doc)) == 0);
    int arr = mj_path(&d, 0, "similartracks.track");
    CHECK(arr >= 0 && mj_len(&d, arr) == 2);
    int e0 = mj_at(&d, arr, 0);
    char s[64];
    mj_str(&d, mj_get(&d, e0, "name"), s, sizeof s);
    CHECK(strcmp(s, "Song \xc3\xa9") == 0);
    CHECK(fabs(mj_num(&d, mj_get(&d, e0, "match")) - 0.83) < 1e-9);
    CHECK(fabs(mj_num(&d, mj_get(&d, mj_at(&d, arr, 1), "match")) - 0.5) < 1e-9);
    mj_str(&d, mj_path(&d, e0, "artist.name"), s, sizeof s);
    CHECK(strcmp(s, "X") == 0);
    CHECK(mj_get(&d, e0, "nope") < 0);
    mj_free(&d);
    CHECK(mj_parse(&d, "{\"a\":[1,2", 9) != 0);
    mj_free(&d);
    const char *one = "{\"toptags\":{\"tag\":{\"name\":\"house\",\"count\":100}}}";   /* object, not array */
    CHECK(mj_parse(&d, one, strlen(one)) == 0);
    int tg = mj_path(&d, 0, "toptags.tag");
    CHECK(mj_len(&d, tg) == 1 && mj_at(&d, tg, 0) == tg);
    mj_free(&d);
}

/* ---- export.pdb ---------------------------------------------------------------------- */

struct pdbseen {
    int ntr, npl, nfold, nent, latino_entries;
    char t5_artist[64], t3_artist[64], t1_genre[32], t2_key[8];
    double t20_bpm;
    int t20_len;
};

static int seen_track(const pdb_track *t, void *u)
{
    struct pdbseen *s = u;
    s->ntr++;
    if (t->id == 5) snprintf(s->t5_artist, sizeof s->t5_artist, "%s", t->artist);
    if (t->id == 3) snprintf(s->t3_artist, sizeof s->t3_artist, "%s", t->artist);
    if (t->id == 1) snprintf(s->t1_genre, sizeof s->t1_genre, "%s", t->genre);
    if (t->id == 2) snprintf(s->t2_key, sizeof s->t2_key, "%s", t->key);
    if (t->id == 20) { s->t20_bpm = t->bpm; s->t20_len = t->len_s; }
    return 0;
}

static int seen_pl(uint32_t id, uint32_t parent, const char *name, int folder, void *u)
{
    struct pdbseen *s = u;
    (void)id;
    if (folder) { s->nfold++; CHECK(strcmp(name, "STYLE") == 0 && parent == 0); }
    else { s->npl++; CHECK(parent == 1); }
    return 0;
}

static int seen_entry(uint32_t pl, uint32_t tr, uint32_t idx, void *u)
{
    struct pdbseen *s = u;
    (void)tr; (void)idx;
    s->nent++;
    if (pl == 2) s->latino_entries++;
    return 0;
}

static int hist_seen(uint32_t hist, uint32_t track, uint32_t index, void *u)
{
    struct { uint32_t tr[8]; int n; } *h = u;
    if (hist == 1 && index >= 1 && index <= 8) h->tr[index - 1] = track;
    h->n++;
    return 0;
}

static int count_only(const pdb_track *t, void *u) { (void)t; (*(int *)u)++; return 0; }

static void pdbfile(void)
{
    pdbgen g = pg_build();
    struct pdbseen s;
    memset(&s, 0, sizeof s);
    CHECK(pdb_read(g.b, g.len, seen_track, seen_pl, seen_entry, &s) == 20);
    CHECK(s.ntr == 20);                                    /* both row groups */
    CHECK(strcmp(s.t5_artist, "J Balvin") == 0);           /* far name offset */
    CHECK(strcmp(s.t3_artist, "Beyonc\xc3\xa9") == 0);   /* UTF-16 to UTF-8 */
    CHECK(strcmp(s.t1_genre, "Reggaeton") == 0 && strcmp(s.t2_key, "Em") == 0);
    CHECK(fabs(s.t20_bpm - 129.5) < 1e-9 && s.t20_len == 219);
    CHECK(s.nfold == 1 && s.npl == 2 && s.nent == 20 && s.latino_entries == 10);

    /* the play history: tracks 1 -> 5 -> 9 */
    struct { uint32_t tr[8]; int n; } hs = { { 0 }, 0 };
    CHECK(pdb_history(g.b, g.len, hist_seen, &hs) == 3);
    CHECK(hs.n == 3 && hs.tr[0] == 1 && hs.tr[1] == 5 && hs.tr[2] == 9);

    /* not a pdb */
    CHECK(pdb_read(g.b, 100, NULL, NULL, NULL, NULL) == -1);
    unsigned char junk[8192] = { 1, 2, 3 };
    CHECK(pdb_read(junk, sizeof junk, NULL, NULL, NULL, NULL) == -1);

    /* damaged files never read outside the buffer (ASan watches): flip random bytes */
    unsigned seed = 12345;
    unsigned char *copy = malloc(g.len);
    for (int round = 0; round < 3000; round++) {
        memcpy(copy, g.b, g.len);
        int flips = 1 + round % 24;
        for (int k = 0; k < flips; k++) {
            seed = seed * 1103515245u + 12345u;
            size_t at = (seed >> 8) % g.len;
            seed = seed * 1103515245u + 12345u;
            copy[at] = (unsigned char)(seed >> 16);
        }
        int n = 0;
        pdb_read(copy, g.len, count_only, NULL, NULL, &n);
        pdb_history(copy, g.len, NULL, NULL);
        CHECK(n >= 0 && n <= 8 * 2000);              /* garbage row counts stay inside their page */
    }
    /* a truncated file too */
    for (size_t cut = 0; cut < g.len; cut += 509) pdb_read(g.b, cut, NULL, NULL, NULL, NULL);
    free(copy);
    free(g.b);
}

/* Related artists: count in both directions, never for the same artist, never make an unmixable
 * tempo mixable, and a known transition still matters more. */
static void related_artists(void)
{
    nt_lib L;
    nt_lib_init(&L, 16);
    int a = nt_lib_add(&L, 0, 1, "One", "Ann", "", "Am", 124, 300);
    int b = nt_lib_add(&L, 0, 2, "Two", "Bob", "", "Am", 124, 300);
    int c = nt_lib_add(&L, 0, 3, "Three", "Cid", "", "Am", 124, 300);
    int d = nt_lib_add(&L, 0, 4, "Four", "Ann", "", "Am", 124, 300);
    int e = nt_lib_add(&L, 0, 5, "Five", "Bob", "", "Am", 170, 300);
    nt_ctx ctx = { NT_FLOW_SMOOTH, 0, NULL };
    nt_reason r;
    float base = nt_score(&L, &ctx, a, 0, b, &r), slow = nt_score(&L, &ctx, a, 0, e, NULL);
    CHECK(!r.by_artist && r.sim == 0);
    nt_pair_set(&L.arel, L.t[a].aident, 0, 1);
    nt_pair_set(&L.arel, L.t[a].aident, L.t[b].aident, 0.6f);
    nt_pair_set(&L.arel, L.t[a].aident, L.t[d].aident, 0.6f);
    float with = nt_score(&L, &ctx, a, 0, b, &r);
    CHECK(r.by_artist && with > base && with < base + 0.1f);
    CHECK(nt_score(&L, &ctx, b, 0, a, &r) > base && r.by_artist);      /* the other way round */
    nt_score(&L, &ctx, a, 0, c, &r);
    CHECK(!r.by_artist);
    nt_score(&L, &ctx, a, 0, d, &r);
    CHECK(!r.by_artist);                                               /* the same artist */
    CHECK(slow > 0 || nt_score(&L, &ctx, a, 0, e, NULL) == 0);
    nt_pair_add(&L.pairs, L.t[a].ident, L.t[c].ident, 3);
    CHECK(nt_score(&L, &ctx, a, 0, c, NULL) > with);
    nt_pair_set(&L.sim, L.t[a].ident, L.t[b].ident, 0.9f);             /* a track match wins */
    nt_score(&L, &ctx, a, 0, b, &r);
    CHECK(!r.by_artist && r.sim > 0.8f);
    nt_lib_free(&L);
}

static void lastfm_names(void)
{
    char a[160], t[200];
    lfm_clean("La Bouche", "Be My Lover (Extended Mix By Fuvi Clan)", a, sizeof a, t, sizeof t);
    CHECK(strcmp(a, "La Bouche") == 0 && strcmp(t, "Be My Lover") == 0);
    lfm_clean("Ozuna Feat. Manuel Turizo", "Vaina Loca [Extended Mix]", a, sizeof a, t, sizeof t);
    CHECK(strcmp(a, "Ozuna") == 0 && strcmp(t, "Vaina Loca") == 0);
    lfm_clean("Daddy Yankee & Katy Perry ft Snow", "Con Calma - Club Mix", a, sizeof a, t, sizeof t);
    CHECK(strcmp(a, "Daddy Yankee") == 0 && strcmp(t, "Con Calma") == 0);
    lfm_clean("Don Omar, Tego Calderon", "(Intro)", a, sizeof a, t, sizeof t);
    CHECK(strcmp(a, "Don Omar") == 0 && strcmp(t, "(Intro)") == 0);   /* nothing left: keep it */
}

int main(void)
{
    keys();
    harmonic_chart();
    tempo();
    identity();
    pairmap();
    ranking();
    energy();
    big();
    json();
    pdbfile();
    lastfm_names();
    related_artists();
    printf("%d checks, %d failed\n", checks, fails);
    return fails != 0;
}
