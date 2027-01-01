#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Builds assets/artists.tsv, the related artists Mix Pilot ships with.

Source: ListenBrainz "similar artists" (artists the same people listen to in one session), by the
MetaBrainz Foundation; ListenBrainz data is CC0. It starts from artists DJs play and follows
their neighbours, the closest first, so the file leans towards dance music.

  python3 tools/artists.py crawl CACHE.jsonl --count 6000   (can be stopped and resumed)
  python3 tools/artists.py build CACHE.jsonl assets/artists.tsv

A line of the file is: artist <tab> line numbers (from 0) of its related artists, closest first.
"""
import argparse, collections, json, math, os, sys, time
import urllib.parse, urllib.request
from concurrent.futures import ThreadPoolExecutor

API = "https://labs.api.listenbrainz.org/similar-artists/json?"
ALG = "session_based_days_7500_session_300_contribution_5_threshold_10_limit_100_filter_True_skip_30"
UA = "MixPilot-artists/1.0 (XDJ-AZ community mod)"
# What DJs play, by scene. Only those met while crawling (or found on MusicBrainz) count.
SEEDS = """La Bouche|Haddaway|Corona|2 Unlimited|Snap!|Gala|Eiffel 65|Fisher|Dom Dolla|Chris Lake|John Summit|MK|
James Hype|Mau P|Solomun|Black Coffee|Keinemusik|&ME|Rampa|Tale of Us|Anyma|ARTBAT|Camelphat|Fred again..|Peggy Gou|
Daddy Yankee|Don Omar|Bad Bunny|J Balvin|Ozuna|Nicky Jam|Karol G|Rauw Alejandro|Wisin & Yandel|Marc Anthony|Romeo Santos|
David Guetta|Avicii|Calvin Harris|Swedish House Mafia|Tiësto|Martin Garrix|Hardwell|Afrojack|Armin van Buuren|
Above & Beyond|Paul van Dyk|deadmau5|Eric Prydz|Modjo|Stardust|Daft Punk|Bob Sinclar|Cassius|Martin Solveig|
Armand van Helden|Masters at Work|Kerri Chandler|Frankie Knuckles|Robin S|Crystal Waters|Inner City|Todd Terry|
Carl Cox|Jeff Mills|Adam Beyer|Charlotte de Witte|Amelie Lens|Nina Kraviz|I Hate Models|Laurent Garnier|Vitalic|
Justice|Chic|Donna Summer|Earth, Wind & Fire|Kool & the Gang|Sister Sledge|Michael Jackson|Prince|Madonna|
Dua Lipa|Lady Gaga|Rihanna|Beyoncé|Katy Perry|Usher|50 Cent|Dr. Dre|Missy Elliott|Drake|Travis Scott|
Aya Nakamura|Jul|Gims|Indila|Stromae|Claude François|Sean Paul|Shaggy|Bob Marley & The Wailers|Burna Boy|Wizkid|Tyla|
Major Lazer|Diplo|Skrillex|Excision|Chase & Status|Sub Focus|Andy C|Netsky|Disclosure|Duke Dumont|Gorgon City|
Scooter|Basshunter|Cascada|Gigi D'Agostino|Angerfist|Headhunterz|Brennan Heart|Queen|ABBA|Depeche Mode|New Order"""
BOOT = {"La Bouche", "Dom Dolla", "Don Omar", "Bob Sinclar", "Avicii", "Solomun", "Carl Cox", "Donna Summer",
        "Aya Nakamura", "Drake", "Andy C", "Headhunterz"}


def get(url):
    req = urllib.request.Request(url, headers={"User-Agent": UA})
    with urllib.request.urlopen(req, timeout=20) as f:
        return json.load(f)


def find_mbid(name):
    q = urllib.parse.urlencode({"query": 'artist:"%s"' % name, "fmt": "json", "limit": 5})
    for _ in range(6):
        try:
            d = get("https://musicbrainz.org/ws/2/artist?" + q)
            return next((a["id"] for a in d.get("artists", []) if a["name"].lower() == name.lower()), None)
        except OSError:
            time.sleep(1.5)                              # one request a second, and it is often busy
        finally:
            time.sleep(1.1)
    return None


def similar(mbid):
    for wait in (2, 6, 15):
        try:
            return get(API + urllib.parse.urlencode({"artist_mbids": mbid, "algorithm": ALG}))
        except (OSError, ValueError):
            time.sleep(wait)
    return None


def load(path):
    rows = {}
    if os.path.exists(path):
        for line in open(path, encoding="utf-8"):
            r = json.loads(line)
            rows[r["id"]] = r
    return rows


def crawl(path, count, minutes):
    rows, names, heat = load(path), {}, collections.Counter()
    seeds = {s.strip().lower() for s in SEEDS.replace("\n", "").split("|")}
    seeded = set()

    def spread(r):
        total = sum(s for _, _, s in r["rel"]) or 1
        for m, n, s in r["rel"]:
            names.setdefault(m, n)
            if n.lower() in seeds and m not in seeded:
                seeded.add(m)
                heat[m] += 1
            heat[m] += 0.85 * min(heat[r["id"]], 4) * s / total

    for r in rows.values():
        names[r["id"]] = r["name"]
        heat[r["id"]] += r["name"].lower() in seeds
        spread(r)
    if not rows:
        for n in sorted(BOOT):
            m = find_mbid(n)
            print("start:", n, m or "not found", flush=True)
            if m:
                names[m] = n
                heat[m] += 1
                seeded.add(m)
    end = time.time() + minutes * 60
    with open(path, "a", encoding="utf-8") as out, ThreadPoolExecutor(3) as ex:
        while len(rows) < count and time.time() < end:
            todo = [m for m, _ in heat.most_common(len(rows) + 400) if m not in rows][:24]
            if not todo:
                break
            fails = 0
            for m, got in zip(todo, ex.map(similar, todo)):
                if not isinstance(got, list):
                    fails += 1
                    continue
                r = {"id": m, "name": names[m], "rel": [[x["artist_mbid"], x["name"], x["score"]] for x in got
                     if x.get("artist_mbid") and x.get("name") and x.get("score")]}
                rows[m] = r
                out.write(json.dumps(r, ensure_ascii=False) + "\n")
                spread(r)
            out.flush()
            if fails > 12:
                print("the service does not answer; stopping", flush=True)
                break
            if len(rows) // 24 % 10 == 0:
                print(len(rows), "artists", flush=True)
    print("crawled", len(rows), flush=True)


def build(path, out, keep, per, floor):
    rows = load(path)
    # Every link seen, from both sides. Artists met but not crawled count too: what the others say.
    names, links = {m: r["name"] for m, r in rows.items()}, collections.defaultdict(dict)
    for m, r in rows.items():
        for o, n, s in r["rel"]:
            if o != m:
                names.setdefault(o, n)
                links[m][o] = max(links[m].get(o, 0), s)
                links[o][m] = max(links[o].get(m, 0), s)
    # Popular artists are close to everybody, so a link is weighed by what it is worth to both
    # sides; the floor keeps artists with very few listeners from looking like perfect matches.
    mass = {m: sum(v.values()) + floor for m, v in links.items()}
    order = [m for m in rows if links[m]]
    order += sorted((m for m in links if m not in rows and len(links[m]) >= 5), key=lambda m: -mass[m])
    order = [m for m in order if "\t" not in names[m] and "\n" not in names[m]][:keep]
    at = {m: i for i, m in enumerate(order)}
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("# Related artists for Mix Pilot, from ListenBrainz (MetaBrainz Foundation, CC0). tools/artists.py\n")
        for m in order:
            best = sorted((o for o in links[m] if o in at),
                          key=lambda o: (-links[m][o] / math.sqrt(mass[m] * mass[o]), at[o]))[:per]
            f.write(names[m].lstrip("#") + "\t" + ",".join(str(at[o]) for o in best) + "\n")
    print(len(order), "artists,", os.path.getsize(out), "bytes")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("crawl")
    c.add_argument("cache")
    c.add_argument("--count", type=int, default=6000)
    c.add_argument("--minutes", type=float, default=60)
    b = sub.add_parser("build")
    b.add_argument("cache")
    b.add_argument("out")
    b.add_argument("--keep", type=int, default=12000)
    b.add_argument("--per", type=int, default=20)
    b.add_argument("--floor", type=float, default=5000)
    a = p.parse_args()
    if a.cmd == "crawl":
        crawl(a.cache, a.count, a.minutes)
    else:
        build(a.cache, a.out, a.keep, a.per, a.floor)
