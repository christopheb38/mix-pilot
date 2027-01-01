/* SPDX-License-Identifier: GPL-3.0-only
 * The network path for real: the community pairings file, from 3 threads.  make net-test */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../online.h"

#define URL "https://raw.githubusercontent.com/christopheb38/mix-pilot-pairings/main/pairings.tsv"

static int results[3], good[3];

static void *worker(void *arg)
{
    int i = (int)(long)arg;
    char *body = NULL;
    size_t len = 0;
    results[i] = net_get(URL, &body, &len, 4u << 20, 20);
    good[i] = results[i] == 200 && body && strlen(body) == len && strchr(body, '\t');
    free(body);
    return NULL;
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
        printf("  thread %d: %d\n", i, results[i]);
        if (results[i] != -1 && !good[i]) bad = 1;        /* -1: no internet here, not a bug */
    }
    char *b = NULL;                                       /* http and a tiny limit are refused */
    if (net_get("http://example.com/", &b, NULL, 1000, 5) != -1 || b) bad = 1;
    if (net_get(URL, &b, NULL, 10, 10) != -1 || b) bad = 1;
    printf("  last error: %s\nnet-test: %s\n", net_last_error(), bad ? "FAILED" : "ok");
    return bad;
}
