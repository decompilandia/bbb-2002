# r39-shop: Food shop/estalecas

## Status
Exploration stopped before implementation; no code changes were made in this turn.

## Intended scope
- Add a food shop interaction in the kitchen/cozinha area.
- Track and spend `estalecas` as the in-game currency.
- Expose shop purchase flow through FSM/house input and render status in HUD.
- Add selftest coverage for purchase, insufficient funds, and need recovery.

## Suggested implementation targets
- `src/game.h` / `src/game.c`: player `estalecas` balance and shop inventory.
- `src/house_input.c`: shop trigger and buy action.
- `src/needs.c`: `needs_apply_eat` integration after purchase.
- `src/hud.c`: balance and item feedback.
- `src/selftest.c`: shop/estaleca assertions.

## Verification
```sh
make clean && make && ./bbb --selftest
```

Expected: build with zero warnings and all selftests passing.