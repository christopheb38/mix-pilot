<div align="center">

<img src="icon.png" width="128" alt="Mix Pilot">

# Mix Pilot

**Next-track suggestions on the Pioneer DJ XDJ-AZ.**

A community mod for [AZ-MODS](https://github.com/Kyle-Hosman/xdj-az-mods).

</div>

<p align="center">
  <img src="shots/1.png" width="32%" alt="The panel at the bottom of the SEARCH screen">
  <img src="shots/2.png" width="32%" alt="The panel on the right of a playlist">
  <img src="shots/3.png" width="32%" alt="The Mix Pilot page in the Mod Menu">
</p>

Mix Pilot watches what your decks are playing, finds the track in the rekordbox library on
your USB stick, and shows the tracks that mix best after it, right on the BROWSE and SEARCH
screens. It looks at key, tempo, style and the transitions DJs actually play, and it learns
from your own sets.

- **Suggestions while you browse**: a panel on the BROWSE and SEARCH screens, at the bottom
  above the decks (or on the right or left), plus a full-screen page in the Mod Menu.
- **Three energy tabs**: *Smooth* (stay at the same level), *Build up* (lift the energy),
  *Cool down* (bring it down).
- **Two modes**: *Next tracks* (the best tracks to play right after) and *Chain* (an ordered
  plan of several tracks, each mixing into the next).
- **Known transitions**: the transitions you play are remembered and suggested again, and every
  deck shares the [community pairings file](https://github.com/christopheb38/mix-pilot-pairings):
  transitions DJs really play, contributed by Mix Pilot users.
- **Related artists**: it knows which artists the same people listen to, from a list that ships
  with the mod.
- **Works offline**, with no account and no API key. WiFi only brings the latest community file
  and lets you share.
- **Five languages**: English, French, Spanish, German, Italian.

> [!NOTE]
> Mix Pilot only **reads** your library. It never changes, moves or deletes anything in it. It
> writes only its own files, in its own folder on the USB stick.

<br>

## Contents

- [Requirements](#requirements)
- [Install](#install)
- [Update](#update)
- [Using Mix Pilot](#using-mix-pilot)
- [How a suggestion is chosen](#how-a-suggestion-is-chosen)
- [Settings](#settings)
- [Related artists](#related-artists)
- [Known transitions and the pairings file](#known-transitions-and-the-pairings-file)
- [Where Mix Pilot finds your library](#where-mix-pilot-finds-your-library)
- [Files on the USB stick](#files-on-the-usb-stick)
- [Network and privacy](#network-and-privacy)
- [Troubleshooting](#troubleshooting)
- [Limitations](#limitations)
- [For developers](#for-developers)
- [Feedback](#feedback)
- [Credits](#credits)

<br>

## Requirements

- An XDJ-AZ running **AZ-MODS 1.2.3 or newer** ([install guide](https://github.com/Kyle-Hosman/xdj-az-mods#install)).
- A USB stick exported with **rekordbox**, with your music analyzed (BPM and key).
- Optional: the deck on **WiFi**, to download the community pairings file and to share your
  transitions.

<br>

## Install

### On the deck (recommended)

1. Connect the deck to WiFi.
2. Open **Mod Menu > Community Mods**.
3. If Mix Pilot is not listed under **Browse** yet, add its repository first: **Repositories >
   Add**, then type `christopheb38/mix-pilot`.
4. In **Browse**, open **Mix Pilot** and press **Install**.
5. Press **Reload now** when the deck offers it, or power-cycle the deck.

### With the AZ-MODS desktop app

In the desktop app's **Community Mods** tab, add the repository `christopheb38/mix-pilot` if
needed, select your USB stick and install **Mix Pilot**. Put the stick in the deck and power it on.
Because the mod was not installed from the deck itself, the deck asks once: **Mod Menu >
Community Mods > Installed > Mix Pilot > New mod found: allow? > Allow**, then **Reload now**.

### By hand

1. Download `mix-pilot-<version>.azmod` from the [Releases](../../releases) page.
2. Unzip it into `MODS/community-mods/mix-pilot/` on your USB stick (it holds `azmod.json`,
   `mix-pilot.so`, `icon.png`, `LICENSE` and `assets/`).
3. Add the line `community-mods.mix-pilot = on` to `MODS/azmods.cfg`.
4. Power the deck on with the stick in, then **Mod Menu > Community Mods > Installed > Mix Pilot
   > Allow**, then **Reload now**.

<br>

## Update

Updates come from the same place you installed from: **Mod Menu > Community Mods > Browse >
Mix Pilot > Update**, then **Reload now**.

> [!TIP]
> The deck refreshes its list of mods the first time you open Community Mods after a power-on,
> then at most every 10 minutes. If a new version does not show up yet, power-cycle the deck
> (on WiFi) and open Community Mods again.

<br>

## Using Mix Pilot

### The panel

Load a track and open **BROWSE** (or a playlist, the Tag List or SEARCH). The Mix Pilot panel shows:

```
MIX PILOT - NEXT   After D1: Every Single Day (Extended Mix)  130.0 8A    [Smooth][Build up][Cool down]  [-]
|  1  Infinity 2008 (Extended Mix) - Guru Josh Project     128.0  8A   8A>8A Perfect  -1.5%  eurodance   in Eurodance
|  2  People Hold On (Extended Mix) - Mike Candys          128.0  9A   8A>9A +1 Mix  -1.5%  eurodance   in Eurodance
...
1430 tracks (pdb)  -  12 transitions known  -  318 artists linked
```

Each suggestion shows its title and artist, its BPM and Camelot key, and why it was chosen: the
key move and its harmonic mixing rule (`8A>10A Energy Boost`, see
[the rules](#harmonic-mixing-rules)), the pitch change needed (`-1.5%`), a shared genre, `mixed 3x` when
it is a transition you have played, `similar artist` when the two artists are related, and **the
playlist where you will find it** (`in Eurodance`).

The colored bar on the left is the match quality: **green** very good, **yellow** good,
**orange** possible, **blue** a transition you (or the community) actually played.

| On the panel | Does |
|---|---|
| Tap a tab: **Smooth**, **Build up**, **Cool down** | shows the suggestions for that energy (all three are computed together, so switching is instant) |
| Tap anywhere else | switches between **Next tracks** and **Chain** |
| Tap **–** (top right) | folds the panel to one line with the top suggestion; **+** opens it again |

### Next tracks or Chain

- **Next tracks**: the best tracks to play **right after** the current one. They are
  alternatives for the next slot: pick one.
- **Chain**: a **plan**. Track 1 goes after the current track, track 2 after track 1, track 3
  after track 2, and so on (a beam search over the same transition score).

### Which deck it follows

In **Auto** (the default), Mix Pilot follows the deck that most recently started playing, once
it has played for 6 seconds. If nothing is playing and only one deck has a track loaded, it plans
after that track. You can also pin it to one deck (**Follow** setting).

Tracks loaded on the other decks and tracks already played in this session are never suggested.

### The Mix Pilot page

**Mod Menu > Mix Pilot** opens the mod's page: every setting, Share my transitions, Reload library,
and **Show suggestions** for the list in full screen (turn the knob there to change the
energy tab, click to switch Next tracks / Chain). Turn the knob to pick a row and click (or tap
the row) to change it. **BACK** returns.

<br>

## How a suggestion is chosen

Every track in your library is scored as a next track for the playing one:

| Signal | Weight | What it measures |
|---|---|---|
| **Key** | 24% | How well the keys mix, by the [harmonic mixing rules](#harmonic-mixing-rules) |
| **Tempo** | 24% | The pitch change needed, half and double time included |
| **Known transition** | 22% | How often this exact transition was played: by you (learned on the deck) and by the community |
| **Style** | 18% | rekordbox genre, and the playlists both tracks are in (a huge "all tracks" playlist counts for little) |
| **Related artists** | 12% | The same people listen to both artists (see [Related artists](#related-artists)) |

### Harmonic mixing rules

From the best key match to the most daring, with the name shown on the panel:

| Rule | From 8A | From 8B | |
|---|---|---|---|
| **Perfect** | 8A | 8B | same key |
| **-1 Mix**, **+1 Mix** | 7A, 9A | 7B, 9B | one step on the wheel |
| **Scale Change** | 8B | 8A | relative major / minor |
| **Diagonal** | 7B | 9A | one step and a scale change |
| **Energy Boost** | 10A | 10B | two steps up |
| **Jaw's Mix** | 3A | 3B | one semitone up |
| **Mood Shifter** | 11B | 5A | same tonic, major / minor |

No name means that no rule applies: the track is suggested for its tempo, its style or because
DJs play that transition. Set **Sort by** to **Key** to list the suggestions in this order
(the same tracks, best key match first; Chain keeps its own order).

The **energy tab** then shifts the ranking. Rekordbox gives no energy value, so energy is
estimated from tempo and key: *Build up* favors tracks a little faster and keys moving up the
wheel, *Cool down* the opposite, *Smooth* the same tempo and key.

The **Avoid same artist** setting ranks the playing artist's other tracks a little lower.

**Duplicates.** When your library holds the same song twice, it is suggested once: the copy
you **sorted** (in playlists, rated with stars, colored) wins, then the one that mixes better.
Nothing is removed from your stick.

<br>

## Settings

All settings are on the Mix Pilot page (**Mod Menu > Mix Pilot**) and are kept by the deck.

| Setting | Values | Default |
|---|---|---|
| **Show suggestions** | opens the list in full screen | |
| **Panel** | Bottom (one line per suggestion, full width, above the decks), Right, Left, Hidden | Bottom |
| **Mode** | Next tracks, Chain | Next tracks |
| **Tracks shown** | 4, 5, 8, 10 | 5 |
| **Sort by** | Best match, Key: the order of the suggestions in Next tracks | Best match |
| **Energy** | Smooth, Build up, Cool down (the tab shown on the panel) | Smooth |
| **Follow** | Auto, Deck 1, Deck 2, Deck 3, Deck 4 | Auto |
| **Avoid same artist** | On, Off | On |
| **Learn my transitions** | On, Off | On |
| **Learn from rekordbox history** | On, Off: also count the transitions in the play histories saved on the stick (see below) | Off |
| **Share automatically** | On, Off: send your new transitions to the community file by themselves when online (see below) | Off |
| **Online (community)** | On, Off (Off: no network access at all) | On |
| **Language** | English, Francais, Espanol, Deutsch, Italiano | English |
| **Share my transitions** | sends your new transitions to the community file, after asking; the row shows how many are new | |
| **Reload library** | reads the library, `config.txt` and the pairings files again; the row shows `reading...`, then `OK - <number of tracks>` | |

<br>

## Related artists

`assets/artists.tsv` ships with the mod: thousands of artists, each with the artists closest to
it. When the artist of a suggestion is related to the one playing, the track moves up and shows
`similar artist`. The status line says how many artists of **your** library are linked to another one
(`318 artists linked`).

- It is a file, not a service: no account, no key, no WiFi, and **the artists you play never leave
  the deck**.
- It comes from [ListenBrainz](https://listenbrainz.org), the open listening data of the
  [MetaBrainz Foundation](https://metabrainz.org) (CC0): artists the same people listen to in one
  session. It leans towards what DJs play.
- It compares artists, not tracks, and little-known artists may be missing. Those tracks are
  still scored by key, tempo, genre, playlists and known transitions.

> [!NOTE]
> Up to version 1.2, Mix Pilot could use **Last.fm** with an API key. Last.fm now asks for a paid
> Pro account, so this was replaced. An old key in `config.txt` is ignored: you can delete that
> line.

<br>

## Known transitions and the pairings file

Mix Pilot can tell you that "everybody plays B after A". It gets that from three places:

1. **Your own sets.** When a track has played for 40 seconds after another one, Mix Pilot writes
   the transition to `my-transitions.tsv` on your stick (turn this off with **Learn my
   transitions**). Next time, that transition comes up in **blue**, with `mixed 2x`.
2. **Your rekordbox history** (optional, **Learn from rekordbox history**, off by default). The
   players save play histories on the stick (rekordbox's HISTORY playlists); Mix Pilot counts each
   track that followed another in them as a played transition. It is off by default because it
   brings your past sets back: leave it off when you want fresh ideas. It needs the library read
   from `export.pdb` (see [Where Mix Pilot finds your library](#where-mix-pilot-finds-your-library)).
3. **The community pairings file**, shared by every deck:
   [**christopheb38/mix-pilot-pairings**](https://github.com/christopheb38/mix-pilot-pairings).
   Mix Pilot downloads it at start and on **Reload library** while **Online (community)** is
   on, and `assets/pairings.tsv` ships with the mod.

### Share your transitions with everybody

The more DJs share, the better the suggestions get for all.

**From the deck:** **Mod Menu > Mix Pilot > Share my transitions**. The row shows how many
transitions are new; the deck asks before it sends anything, then sends them over WiFi. Turn
on **Share automatically** to send new ones by themselves while the deck is online (at most
about every 10 minutes, so a gig's transitions go together). Each transition is sent once.
Shared transitions are checked and merged into the community file every night.

**From a computer:** your transitions are in `MODS/community-mods/mix-pilot/data/my-transitions.tsv`
on your stick. Open a **pull request** on [mix-pilot-pairings](https://github.com/christopheb38/mix-pilot-pairings)
that adds your lines to `pairings.tsv`, or an **issue** there titled *My transitions* with the
file attached.

### The format

All pairings files use the same format: one transition per line, tab-separated.

```
From artist	From title	To artist	To title	count	date
```

`count` (1 to 50) and `date` are optional. Lines starting with `#` are comments. Titles are
matched loosely: `(Original Mix)`, `(Extended Mix)`, `feat. X`, case and accents do not matter,
but a named remix (`(Fisher Remix)`) is a different track.

### Another file, or none

`share_url` in `config.txt` chooses where **Share my transitions** sends: empty uses the
community relay, `off` never sends.

`pairings_url` in `config.txt` chooses the shared file: empty uses the community file, an
`https://` address uses yours (for example your crew's own list), `off` uses none. Then choose
**Reload library**.

```
pairings_url=https://raw.githubusercontent.com/someone/pairings/main/pairings.tsv
pairings_url=off
```

<br>

## Where Mix Pilot finds your library

1. **Through AZ-MODS' library service**, which reads `PIONEER/rekordbox/exportLibrary.db`
   (rekordbox's *Device Library Plus*) on a stick plugged straight into **USB 1** or **USB 2**.
2. **Otherwise, from `export.pdb`**, which Mix Pilot reads itself, in `PIONEER/rekordbox/` or in
   the **hidden `.PIONEER/rekordbox/`** folder, where rekordbox sometimes keeps the library (for
   example on a Mac-formatted stick). This format is publicly documented and not encrypted. It also
   brings each track's **genre**, **stars** and **color**. The status line then shows `(pdb)` after
   the number of tracks.

If the playing track is not found by its rekordbox id, it is matched by artist and title.

When no library is found, the panel says why:

| Message | What to do |
|---|---|
| `No exportLibrary.db: export with Device Library Plus` | the stick has only an old-format library that could not be read: export it again from rekordbox |
| `Library is in the hidden .PIONEER folder` | the library is in `.PIONEER/rekordbox/` but has no readable `export.pdb`: export the stick again from rekordbox |
| `USB stick found, but no rekordbox export on it` | there is no `PIONEER/rekordbox` folder: the music was copied without a rekordbox export |
| `USB port not recognized: plug the stick straight in` | the stick is behind a hub or an adapter |
| `The deck sees no USB stick` | no stick is mounted |
| `Library refused by the deck (codes below)` | open an issue with the status line (see below) |

The status line then reads like `USB1 -1/-1  USB2 -1/-1  sda1:db p1 P+ R5 H:db+pdb`:

| Part | Meaning |
|---|---|
| `USB1 -1/-1` | what AZ-MODS' library service answered for that port (tracks / playlists; -1 = nothing) |
| `sda1` | the stick's device |
| `db`, `pdb`, `-` | `exportLibrary.db`, `export.pdb`, or neither, in `PIONEER/rekordbox/` |
| `p1`, `p2`, `p0` | the USB port (0 = not recognized) |
| `P+`, `P-` | the `PIONEER` folder exists or not |
| `R5` | files in `PIONEER/rekordbox/` (`R-1` = no such folder) |
| `H:db+pdb` | library files in the hidden `.PIONEER/rekordbox/` folder |

<br>

## Files on the USB stick

Mix Pilot keeps its files in its own data folder, `MODS/community-mods/mix-pilot/data/`. It is
created by AZ-MODS, kept when the mod is updated, and deleted when the mod is removed.

| File | Contents |
|---|---|
| `config.txt` | `pairings_url=` and `share_url=` (created on the first run) |
| `my-transitions.tsv` | the transitions you played (pairings format, one line each): share it! |
| `community.tsv` | the community pairings file (or your `pairings_url`), as last downloaded |
| `shared.pos` | how much of `my-transitions.tsv` was already shared (so nothing is sent twice) |

All of these are plain text: you can open, edit, back up or delete them on a computer.

<br>

## Network and privacy

- Mix Pilot uses the network **only** with **Online (community)** on, and only for:
  - the **community pairings file** on GitHub (`raw.githubusercontent.com`), or the
    `pairings_url` you set in `config.txt` (`off` for none);
  - **only if you share**: your transitions (artist and title pairs, no date, no deck ID) to the
    community relay, when you press **Share my transitions** (after a confirmation) or with
    **Share automatically** turned on. The relay is described in
    [mix-pilot-pairings/relay](https://github.com/christopheb38/mix-pilot-pairings/tree/main/relay).
- Everything goes over **HTTPS**, through the deck's own libcurl, outside the audio path, with
  timeouts and size limits. If the network is down, Mix Pilot waits and tries again later; the
  suggestions keep working offline.
- Nothing about your sets is sent unless you choose to share it. Your transitions stay in
  `my-transitions.tsv` on your stick until you press **Share my transitions** or turn on
  **Share automatically**; neither is on by default.

<br>

## Troubleshooting

**The panel says it found no library.** See [Where Mix Pilot finds your library](#where-mix-pilot-finds-your-library):
the message says what to do.

**"Deck 1: track not in the USB library".** The playing track is not in the library Mix Pilot
read (for example a track from another stick inserted after the deck started). Choose
**Reload library**.

**Some suggestions have no playlist ("in ...").** Those tracks are in no playlist on the stick.

**Accented letters look plain** (`Cafe` for `Café`). On purpose: the deck's font cannot draw
accented letters, so Mix Pilot writes them without accents.

**The panel covers the end of the track list.** Fold it with **–**, or move it with the
**Panel** setting (Right, Left, Hidden).

**I do not see a new version.** Power-cycle the deck on WiFi, then open Community Mods again.

**I want the deck stock for a gig.** Switch Mix Pilot off under **Mod Menu > Community Mods >
Installed**, or set **Online (community)** to Off to keep the suggestions without any network use.

<br>

## Limitations

- **A suggestion cannot be loaded onto a deck from the panel.** AZ-MODS gives mods no way to load
  a track; the panel tells you the playlist where each suggestion is.
- **The panel is drawn over the track list.** Mods can draw on the screen but cannot shrink the
  deck's own list. Fold it with **–** when you need the space.
- **Energy is estimated** from tempo and key; rekordbox has no energy value.
- **Genre, stars and color** are used only when the library is read from `export.pdb`; AZ-MODS'
  library service does not provide them.

<br>

## For developers

Mix Pilot is written in C against the [AZ-MODS SDK](https://github.com/Kyle-Hosman/az-mods-sdk).
It uses services only: no firmware hooks, no change to controls, LEDs or audio.

| File | Role |
|---|---|
| `engine.c`, `engine.h` | the recommendation engine: Camelot, tempo, style, pair maps, ranking, beam-search chain (pure C, no I/O) |
| `mix-pilot.c` | the mod: deck watching, library loading, learning, panel, page, settings, diagnostics |
| `pdb.c`, `pdb.h` | an `export.pdb` (rekordbox DeviceSQL) reader, every read bounds-checked |
| `online.c`, `online.h` | HTTPS through the deck's libcurl (`dlopen`) |
| `assets/artists.tsv`, `tools/artists.py` | the related artists, and the script that builds them from ListenBrainz |
| `i18n.h` | the on-screen text in five languages (plain ASCII) |
| `tests/` | engine and reader tests, a synthetic `export.pdb`, the end-to-end simulation, the network test |

**Threads**, following the SDK's guidelines: the UI thread (tick, panel, page) never touches
files or the network; a worker thread reads the library, writes files and scores; a network
thread downloads the community file and sends shared transitions.

**Build** (Docker and the SDK; the release workflow does this on every tag):

```sh
<sdk>/tools/azmod-pack build .
<sdk>/tools/azmod-pack package . --out dist
```

**Tests** (clang or gcc on macOS or Linux; the `test` workflow runs them all on every push):

```sh
make engine-test                                         # engine, export.pdb reader (3000 damaged files)
make sim AZ_SDK_INCLUDE=<sdk>/include                    # end-to-end simulation, ThreadSanitizer
make sim-fortify AZ_SDK_INCLUDE=<sdk>/include            # same, built like the deck (-O2, _FORTIFY_SOURCE=2, ASan)
make net-test                                            # the real community file, 3 threads
make test AZ_SDK=<sdk> AZ_SDK_INCLUDE=<sdk>/include      # the SDK's harness: plain, ASan+UBSan, TSan
```

**Release:** bump `version` in `azmod.json`, then push a tag `mix-pilot-<version>`. The
`release` workflow builds in the SDK container, validates, packages, attaches the `.azmod` to a
GitHub release and adds it to `azmods-repo.json`.

Issues and pull requests are welcome.

<br>

## Feedback

Mix Pilot is made for DJs, so your experience matters most. English or French, both are fine.

- **Something does not work?** [Report a problem](../../issues/new?template=bug.yml): the form asks
  for what helps fix it fast (version, the panel's messages, a photo of the screen).
- **An idea?** [Suggest it](../../issues/new?template=idea.yml): a feature, a setting, a language,
  a better way to pick the next track.
- **Just want to talk?** Find us on the [AZ-MODS Discord](https://discord.gg/SGBxQPK24J).
- **Played a great transition?** Share it with **Share my transitions** on the deck, or in the
  [community pairings file](https://github.com/christopheb38/mix-pilot-pairings).

A star on the repository also helps other DJs find it.

<br>

## Credits

Made by **Christophe B** ([@christopheb38](https://github.com/christopheb38)), built on
[AZ-MODS](https://github.com/Kyle-Hosman/xdj-az-mods) by Kyle Hosman. The `export.pdb` reader
follows the format analysis published by [Deep Symmetry](https://djl-analysis.deepsymmetry.org/rekordbox-export-analysis/exports.html).
Related artists come from [ListenBrainz](https://listenbrainz.org) by the MetaBrainz Foundation.

**Love Mix Pilot? Follow us on Instagram!**
[@blinkevents38](https://www.instagram.com/blinkevents38/) ·
[@christopheb_38](https://www.instagram.com/christopheb_38/)

<br>

## License

GPL-3.0-only, like AZ-MODS and every community mod. See [LICENSE](LICENSE).

Not affiliated with AlphaTheta, Pioneer DJ, rekordbox or the MetaBrainz Foundation; trademarks belong to their owners.
Community mods run with full access to the deck: install what you trust, and keep a spare stick
for trying new mods.
