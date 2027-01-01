/* SPDX-License-Identifier: GPL-3.0-only
 *
 * online.h: Mix Pilot's web access, used only from the mod's own network thread.
 *
 * HTTPS through the deck's own libcurl, opened with dlopen at the first use (the deck's
 * Community Mods fetcher already relies on curl). When the library is missing, every call
 * fails cleanly and the mod runs offline. Downloads are HTTPS only, size-capped and
 * time-limited. It downloads the community pairings file and sends shared transitions.
 */
#ifndef MIXPILOT_ONLINE_H
#define MIXPILOT_ONLINE_H

#include <stddef.h>

/* 0 = libcurl found and usable. Safe to call again; cheap after the first call. */
int net_available(void);
/* GET an https:// URL into a malloc'd, NUL-terminated buffer (*body, caller frees).
 * Returns the HTTP status (200 = ok), or -1 on a refused URL, a network failure, a body over
 * max bytes or a timeout of `timeout_s`. */
int net_get(const char *url, char **body, size_t *len, size_t max, int timeout_s);
/* The last failure in a few words ("curl 60 SSL ...", "HTTP 503"). */
const char *net_last_error(void);
/* POST len bytes of body to an https:// URL. Returns the HTTP status (200 = ok) or -1. */
int net_post(const char *url, const char *body, size_t len, int timeout_s);

#endif
