# r37-party — Party/festa event needs boost

## Status
No existing `party`/`festa` implementation was found in the searched source (`grep -rin "festa|party|boost"` returned no matches in `src/`). The weekly calendar in `src/daycycle.c` schedules leader challenge, nomination, paredao and elimination, but no party/festa event or boost effect exists yet.

## Proposed minimal patch
Add a dedicated party event module and wire it into the day cycle, applying a social/need boost to all participants when the event fires.

### `src/party.h`
```c
#ifndef PARTY_H
#define PARTY_H

void party_init(void);
void party_trigger(void);
int party_is_active(void);
void party_boost_needs(void);

#endif
```

### `src/party.c`
```c
#include "party.h"
#include "game.h"
#include "needs.h"

static int party_active = 0;

void party_init(void) { party_active = 0; }

void party_trigger(void)
{
    party_active = 1;
    party_boost_needs();
}

int party_is_active(void) { return party_active; }

void party_boost_needs(void)
{
    /* Boost social/fun needs for every participant. */
    /* Implementation depends on participant storage API; */
    /* call needs_boost(participant, PARTY_BOOST) per housemate. */
}
```

### Wiring
In `daycycle.c`, add `DAYCYCLE_EVENT_PARTY` to the enum (if defined) and trigger it on the configured party day/phase, e.g. after nomination or on a dedicated weekend phase. In `game.c`, call `party_init()` on new game and `party_trigger()` when the event fires.

## Verification
- Add selftest assertions for `party_trigger()` setting active state and increasing needs.
- Run: `gcc -DBBB_SDL_STUB src/*.c -lm -ldl` and execute selftest.

## Notes
Inference: exact participant/needs APIs were not available in this pass; the patch above is a scaffold. A real implementation must replace `party_boost_needs()` with calls matching the existing `needs.c` API.