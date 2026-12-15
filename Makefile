AGBCC := game/tools/agbcc
WARN := -Wall -Wextra -Werror
CFLAGS_EBT := -std=c11 -O2 $(WARN) -iquote game/include
RULES := game/src/ebt/rules.inc.c build/cups.c
HEADERS := $(wildcard game/include/ebt/*.h)
OBJECTS := build/rules.o build/cups.o build/layout.o

.PHONY: check reference reference-check smoke isolated-test
.DELETE_ON_ERROR:

check: build/test_rules build/test_groups build/test_progress build/test_tactics $(OBJECTS)
	python3 -m unittest discover -s tests
	./build/test_rules
	./build/test_groups
	./build/test_progress
	./build/test_tactics

build/test_tactics: tests/tactics.c game/src/ebt/tactics.c game/src/ebt/strategy.c $(GROUP_SRC) $(HEADERS) catalog | build
	$(CC) $(CFLAGS_EBT) $< game/src/ebt/tactics.c game/src/ebt/strategy.c $(GROUP_SRC) -o $@

PROGRESS_SRC := game/src/ebt/progress.c game/src/ebt/strategy.c
build/test_progress: tests/progress.c $(PROGRESS_SRC) $(GROUP_SRC) $(HEADERS) catalog | build
	$(CC) $(CFLAGS_EBT) $< $(PROGRESS_SRC) $(GROUP_SRC) -o $@

.PHONY: catalog
catalog:
	python3 tools/catalog.py
	python3 tools/language.py
	python3 tools/badges.py
	python3 tools/arenas.py
	python3 tools/posters.py

GROUP_SRC := game/src/ebt/defs.c game/src/ebt/selection.c
build/test_groups: tests/groups.c $(GROUP_SRC) game/src/ebt/rules.inc.c $(HEADERS) catalog | build
	$(CC) $(CFLAGS_EBT) $< $(GROUP_SRC) -o $@

build:
	mkdir -p $@

build/cups.c: game/data/ebt/source/cups.json tools/generate.py | build
	python3 tools/generate.py $< $@

build/test_rules: tests/rules_test.c $(RULES) $(HEADERS) | build
	$(CC) $(CFLAGS_EBT) $< $(RULES) -o $@

build/rules.o: game/src/ebt/rules.inc.c
build/cups.o: build/cups.c
build/layout.o: tests/layout.c
$(OBJECTS): $(HEADERS) $(AGBCC)/bin/agbcc Makefile | build
	arm-none-eabi-cpp -Igame/include -I$(AGBCC)/include -nostdinc -undef -std=gnu89 $(filter %.c,$^) -o $@.i
	$(AGBCC)/bin/agbcc -mthumb-interwork -Wimplicit -Wparentheses -Werror -O2 -fhex-asm -o $@.s < $@.i
	arm-none-eabi-as -mcpu=arm7tdmi -mthumb -o $@ $@.s

reference-check:
	python3 tools/check_reference.py

reference:
	cd pokeemerald && shasum -c rom.sha1

.local/runner: tests/mgba_runner.c .local/lib/libmgba.a Makefile
	$(CC) -std=c11 -O2 $(WARN) -I.local/lib/include -I.local/mgba/include $< .local/lib/libmgba.a -o $@ -framework CoreFoundation

.local/lab-runner: tests/mgba_runner.c .local/lib/libmgba.a Makefile
	$(CC) -std=c11 -O2 $(WARN) -DEBT_HEADLESS -I.local/lib/include -I.local/mgba/include $< .local/lib/libmgba.a -o $@ -framework CoreFoundation

smoke: check reference .local/runner
	python3 tests/reference.py

.PHONY: game island-test rental-test battle-test series-test
game: check
	$(MAKE) -C game
	mkdir -p dist
	cp game/build/emerald_battle_tower.gba dist/emerald_battle_tower.gba.tmp
	mv dist/emerald_battle_tower.gba.tmp dist/emerald_battle_tower.gba

isolated-test: game .local/runner
	python3 tools/rebuild.py --mgba

island-test: game .local/runner
	python3 tests/island.py

rental-test: game .local/runner
	python3 tests/rental.py

battle-test: game .local/runner
	python3 tests/outcomes.py

series-test: game .local/runner
	python3 tests/series.py --retry --replay

.PHONY: coast
coast:
	mkdir -p build/coast
	$(CC) -std=c11 -O2 $(WARN) tools/coast/island.c -o build/coast/bake -lm $(shell pkg-config --cflags --libs libpng)
	build/coast/bake
	python3 tools/island.py
	python3 tools/pack_island_map.py

.PHONY: atlas
atlas:
	python3 tools/atlas.py

.PHONY: coast-test
coast-test: game .local/runner
	python3 tests/coast.py --talk --doors $(COAST_ARGS)

.PHONY: vistas-test
vistas-test: game .local/runner
	python3 tests/vistas.py $(VISTA_ARGS)

.PHONY: entry-test party-test music-test postgame-test campaign-report
entry-test: game .local/runner
	python3 tests/entry.py $(ENTRY_ARGS)

party-test: game .local/runner
	python3 tests/party.py

CAMPAIGN ?= .local/qualification
music-test: game .local/runner
	python3 tests/music.py "$(CAMPAIGN)"

postgame-test: game .local/runner
	python3 tests/postgame.py "$(CAMPAIGN)"

campaign-report:
	python3 tests/qualify.py "$(CAMPAIGN)"

.PHONY: fair-test
fair-test: game .local/runner
	python3 tests/fair.py

.PHONY: settings-test
settings-test: game .local/runner
	python3 tests/settings.py

.PHONY: tempo-test
tempo-test: game .local/runner
	python3 tests/tempo.py

.PHONY: archive-test
archive-test: game .local/runner
	python3 tests/archive.py

.PHONY: venues-test gates-test
venues-test: game .local/runner
	python3 tests/venues.py
gates-test: game .local/runner
	python3 tests/progression.py

.PHONY: map-test
map-test: game .local/runner
	python3 tests/island_map.py $(MAP_ARGS)
