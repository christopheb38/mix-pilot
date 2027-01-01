/* SPDX-License-Identifier: GPL-3.0-only
 * The network path for real: Last.fm with an impossible key, from 3 threads.  make net-test */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "../online.h"

static int results[3];

static int on_tag(const char *tag, int count, void *u) { (void)tag; (void)count; (void)u; return 0; }

static void *worker(void *arg)
{
    int i = (int)(long)arg;
    results[i] = lfm_track_tags("00000000000000000000000000000000", "La Bouche",
                                "Be My Lover (Extended Mix By Fuvi Clan)", on_tag, NULL);
    return NULL;
}

static int exact(const char *name, void *u) { return strcasecmp(name, u) == 0; }
static int show(const char *name, double m, void *u) { (void)u; if (m > 0.85) printf(" %s,", name); return 0; }

/* Deezer for real: known artists give related ones, an invented one gives none. */
static int deezer(void)
{
    static char *const who[] = { "La Bouche", "Daddy Yankee", "Fisher", "Zzqx Nobody Vvkw" };
    int bad = 0;
    for (int i = 0; i < 4; i++) {
        printf("  deezer %s:", who[i]);
        int n = dz_related_artists(who[i], exact, show, who[i]);
        printf(" %d%s%s\n", n, n < 0 ? " " : "", n < 0 ? net_last_error() : "");
        if (n != DZ_FAIL && (i < 3 ? n < 5 : n != 0)) bad = 1;   /* no answer is not a bug here */
    }
    return bad;
}

int main(void)
{
    if (net_available() != 0) {
        printf("net-test: no libcurl here, nothing to test\n");
        return 0;
    }
    pthread_t t[3];
    for (long i = 0; i < 3; i++) pthread_create(&t[i], NULL, worker, (void *)i);
    for (int i = 0; i < 3; i++) pthread_join(t[i], NULL);
    int bad = 0;
    for (int i = 0; i < 3; i++) {
        printf("  thread %d: %d (%s)\n", i, results[i],
               results[i] == LFM_BADKEY ? "key refused" : results[i] == LFM_FAIL ? "no answer" : "?");
        if (results[i] != LFM_BADKEY && results[i] != LFM_FAIL) bad = 1;
    }
    bad |= deezer();
    printf("  last error: %s\nnet-test: %s\n", net_last_error(), bad ? "FAILED" : "ok");
    return bad;
}
