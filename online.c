/* SPDX-License-Identifier: GPL-3.0-only
 * online.c: see online.h. Runs only on Mix Pilot's network thread. */
#include "online.h"

#include <ctype.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The few libcurl entry points and constants we need (stable ABI since curl 7.x). */
typedef void CURL;
typedef CURL *(*easy_init_fn)(void);
typedef int (*easy_setopt_fn)(CURL *, int, ...);
typedef int (*easy_perform_fn)(CURL *);
typedef int (*easy_getinfo_fn)(CURL *, int, ...);
typedef void (*easy_cleanup_fn)(CURL *);
typedef const char *(*easy_strerror_fn)(int);
typedef int (*global_init_fn)(long);

#define O_WRITEDATA 10001
#define O_POSTFIELDS 10015
#define O_POSTFIELDSIZE 60
#define O_URL 10002
#define O_USERAGENT 10018
#define O_WRITEFUNCTION 20011
#define O_TIMEOUT 13
#define O_LOW_SPEED_LIMIT 19
#define O_LOW_SPEED_TIME 20
#define O_FOLLOWLOCATION 52
#define O_MAXREDIRS 68
#define O_CONNECTTIMEOUT 78
#define O_NOSIGNAL 99
#define O_PROTOCOLS 181
#define O_REDIR_PROTOCOLS 182
#define PROTO_HTTPS 2L
#define I_RESPONSE_CODE 0x200002

static struct {
    int tried, ok;
    easy_init_fn init;
    easy_setopt_fn setopt;
    easy_perform_fn perform;
    easy_getinfo_fn getinfo;
    easy_cleanup_fn cleanup;
    easy_strerror_fn strerror_;
} cu;
static pthread_mutex_t cu_mu = PTHREAD_MUTEX_INITIALIZER;

/* The last failure, in a few words, for the screen ("curl 60 ...", "HTTP 503"). Net thread only. */
static char g_last_err[96];

const char *net_last_error(void)
{
    return g_last_err;
}

int net_available(void)
{
    pthread_mutex_lock(&cu_mu);
#ifdef MP_OFFLINE
    cu.tried = 1;                                         /* tests: never touch the network */
#endif
    if (!cu.tried) {
        cu.tried = 1;
        static const char *const names[] = { "libcurl.so.4", "libcurl-gnutls.so.4", "libcurl.so",
#ifdef __APPLE__
                                             "/usr/lib/libcurl.4.dylib",   /* the tests, on a Mac */
#endif
                                             NULL };
        void *h = NULL;
        for (int i = 0; names[i] && !h; i++) h = dlopen(names[i], RTLD_NOW | RTLD_LOCAL);
        if (h) {
            cu.init = (easy_init_fn)dlsym(h, "curl_easy_init");
            cu.setopt = (easy_setopt_fn)dlsym(h, "curl_easy_setopt");
            cu.perform = (easy_perform_fn)dlsym(h, "curl_easy_perform");
            cu.getinfo = (easy_getinfo_fn)dlsym(h, "curl_easy_getinfo");
            cu.cleanup = (easy_cleanup_fn)dlsym(h, "curl_easy_cleanup");
            cu.strerror_ = (easy_strerror_fn)dlsym(h, "curl_easy_strerror");
            cu.ok = cu.init && cu.setopt && cu.perform && cu.getinfo && cu.cleanup;
            /* libcurl's contract: curl_global_init before any other call, once (it counts calls,
             * so another user of libcurl in the process is not disturbed) */
            global_init_fn gi = (global_init_fn)dlsym(h, "curl_global_init");
            if (cu.ok && (!gi || gi(3L /* CURL_GLOBAL_DEFAULT */) != 0)) cu.ok = 0;
        }
    }
    int ok = cu.ok;
    pthread_mutex_unlock(&cu_mu);
    return ok ? 0 : -1;
}

typedef struct {
    char *b;
    size_t n, cap, max;
    int over;
} sink;

static size_t on_data(char *p, size_t sz, size_t nm, void *user)
{
    sink *s = user;
    size_t add = sz * nm;
    if (s->n + add > s->max) { s->over = 1; return 0; }   /* 0 aborts the transfer */
    if (s->n + add + 1 > s->cap) {
        size_t cap = s->cap ? s->cap : 16384;
        while (cap < s->n + add + 1) cap *= 2;
        char *b = realloc(s->b, cap);
        if (!b) return 0;
        s->b = b;
        s->cap = cap;
    }
    memcpy(s->b + s->n, p, add);
    s->n += add;
    s->b[s->n] = '\0';
    return add;
}

int net_get(const char *url, char **body, size_t *len, size_t max, int timeout_s)
{
    *body = NULL;
    if (len) *len = 0;
    if (!url || strncmp(url, "https://", 8) != 0) return -1;
    if (net_available() != 0) return -1;
    CURL *c = cu.init();
    if (!c) return -1;
    sink s = { NULL, 0, 0, max, 0 };
    cu.setopt(c, O_URL, url);
    cu.setopt(c, O_USERAGENT, "MixPilot/1.0 (XDJ-AZ community mod)");
    cu.setopt(c, O_WRITEFUNCTION, on_data);
    cu.setopt(c, O_WRITEDATA, &s);
    cu.setopt(c, O_NOSIGNAL, 1L);                         /* never touch EP147's signals */
    cu.setopt(c, O_CONNECTTIMEOUT, 6L);
    cu.setopt(c, O_TIMEOUT, (long)timeout_s);
    cu.setopt(c, O_LOW_SPEED_LIMIT, 512L);
    cu.setopt(c, O_LOW_SPEED_TIME, 8L);
    cu.setopt(c, O_FOLLOWLOCATION, 1L);
    cu.setopt(c, O_MAXREDIRS, 4L);
    cu.setopt(c, O_PROTOCOLS, PROTO_HTTPS);
    cu.setopt(c, O_REDIR_PROTOCOLS, PROTO_HTTPS);
    int rc = cu.perform(c);
    long code = 0;
    cu.getinfo(c, I_RESPONSE_CODE, &code);
    cu.cleanup(c);
    if (rc != 0 || s.over || !s.b) {
        if (rc != 0) snprintf(g_last_err, sizeof g_last_err, "curl %d %s", rc, cu.strerror_ ? cu.strerror_(rc) : "");
        else snprintf(g_last_err, sizeof g_last_err, s.over ? "answer too big" : "empty answer");
        free(s.b);
        return -1;
    }
    if (code != 200) snprintf(g_last_err, sizeof g_last_err, "HTTP %ld", code);
    *body = s.b;
    if (len) *len = s.n;
    return (int)code;
}

int net_post(const char *url, const char *body, size_t len, int timeout_s)
{
#ifdef MP_FAKE_POST
    (void)timeout_s;                                      /* tests: the body goes to a file */
    if (!url || strncmp(url, "https://", 8) != 0) return -1;
    FILE *f = fopen(MP_FAKE_POST, "ae");
    if (!f) return -1;
    fwrite(body, 1, len, f);
    fclose(f);
    return 200;
#else
    if (!url || strncmp(url, "https://", 8) != 0 || !body) return -1;
    if (net_available() != 0) return -1;
    CURL *c = cu.init();
    if (!c) return -1;
    sink s = { NULL, 0, 0, 64 * 1024, 0 };                /* the answer is small: keep it, then drop it */
    cu.setopt(c, O_URL, url);
    cu.setopt(c, O_USERAGENT, "MixPilot/1.1 (XDJ-AZ community mod)");
    cu.setopt(c, O_POSTFIELDS, body);
    cu.setopt(c, O_POSTFIELDSIZE, (long)len);
    cu.setopt(c, O_WRITEFUNCTION, on_data);
    cu.setopt(c, O_WRITEDATA, &s);
    cu.setopt(c, O_NOSIGNAL, 1L);
    cu.setopt(c, O_CONNECTTIMEOUT, 6L);
    cu.setopt(c, O_TIMEOUT, (long)timeout_s);
    cu.setopt(c, O_PROTOCOLS, PROTO_HTTPS);
    cu.setopt(c, O_REDIR_PROTOCOLS, PROTO_HTTPS);
    int rc = cu.perform(c);
    long code = 0;
    cu.getinfo(c, I_RESPONSE_CODE, &code);
    cu.cleanup(c);
    free(s.b);
    if (rc != 0) {
        snprintf(g_last_err, sizeof g_last_err, "curl %d %s", rc, cu.strerror_ ? cu.strerror_(rc) : "");
        return -1;
    }
    if (code != 200) snprintf(g_last_err, sizeof g_last_err, "HTTP %ld", code);
    return (int)code;
#endif
}
