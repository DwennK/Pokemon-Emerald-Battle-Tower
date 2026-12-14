AGBCC := pokeemerald/tools/agbcc
WARN := -Wall -Wextra -Werror
CFLAGS_EBT := -std=c11 -O2 $(WARN) -Iinclude -iquote pokeemerald/include
RULES := src/competition/rules.c build/cups.c
HEADERS := $(wildcard include/ebt/*.h)
OBJECTS := build/rules.o build/cups.o build/layout.o

.PHONY: check reference smoke
.DELETE_ON_ERROR:

check: build/test_rules build/test_groups build/test_progress build/test_tactics $(OBJECTS)
	python3 -m unittest discover -s tools/tests
	./build/test_rules
	./build/test_groups
	./build/test_progress
	./build/test_tactics

build/test_tactics: tools/tests/tactics.c pokeemerald/src/ebt/tactics.c pokeemerald/src/ebt/strategy.c $(GROUP_SRC) $(HEADERS) catalog | build
	$(CC) $(CFLAGS_EBT) $< pokeemerald/src/ebt/tactics.c pokeemerald/src/ebt/strategy.c $(GROUP_SRC) -o $@

PROGRESS_SRC := pokeemerald/src/ebt/progress.c pokeemerald/src/ebt/strategy.c
build/test_progress: tools/tests/progress.c $(PROGRESS_SRC) $(GROUP_SRC) $(HEADERS) catalog | build
	$(CC) $(CFLAGS_EBT) $< $(PROGRESS_SRC) $(GROUP_SRC) -o $@

.PHONY: catalog
catalog:
	python3 tools/catalog.py
	python3 tools/language.py
	python3 tools/badges.py
	python3 tools/arenas.py
	python3 tools/posters.py

GROUP_SRC := pokeemerald/src/ebt/defs.c pokeemerald/src/ebt/selection.c
build/test_groups: tools/tests/groups.c $(GROUP_SRC) src/competition/rules.c $(HEADERS) catalog | build
	$(CC) $(CFLAGS_EBT) $< $(GROUP_SRC) -o $@

build:
	mkdir -p $@

build/cups.c: data/cups.json tools/generate.py | build
	python3 tools/generate.py $< $@

build/test_rules: tools/tests/rules_test.c $(RULES) $(HEADERS) | build
	$(CC) $(CFLAGS_EBT) $< $(RULES) -o $@

build/rules.o: src/competition/rules.c
build/cups.o: build/cups.c
build/layout.o: tools/tests/layout.c
$(OBJECTS): $(HEADERS) $(AGBCC)/bin/agbcc Makefile | build
	arm-none-eabi-cpp -Iinclude -I$(AGBCC)/include -nostdinc -undef -std=gnu89 $(filter %.c,$^) -o $@.i
	$(AGBCC)/bin/agbcc -mthumb-interwork -Wimplicit -Wparentheses -Werror -O2 -fhex-asm -o $@.s < $@.i
	arm-none-eabi-as -mcpu=arm7tdmi -mthumb -o $@ $@.s

reference:
	cd pokeemerald && shasum -c rom.sha1

.local/runner: tools/tests/mgba_runner.c .local/lib/libmgba.a Makefile
	$(CC) -std=c11 -O2 $(WARN) -I.local/lib/include -I.local/mgba/include $< .local/lib/libmgba.a -o $@ -framework CoreFoundation

.local/lab-runner: tools/tests/mgba_runner.c .local/lib/libmgba.a Makefile
	$(CC) -std=c11 -O2 $(WARN) -DEBT_HEADLESS -I.local/lib/include -I.local/mgba/include $< .local/lib/libmgba.a -o $@ -framework CoreFoundation

smoke: check reference .local/runner
	python3 tools/tests/reference.py

.PHONY: game island-test rental-test battle-test series-test
game: check
	$(MAKE) -C pokeemerald

island-test: game .local/runner
	python3 tools/tests/island.py

rental-test: game .local/runner
	python3 tools/tests/rental.py

battle-test: game .local/runner
	python3 tools/tests/outcomes.py

series-test: game .local/runner
	python3 tools/tests/series.py --retry --replay

.PHONY: coast
coast:
	mkdir -p build/coast
	$(CC) -std=c11 -O2 $(WARN) tools/coast/island.c -o build/coast/bake -lm
	build/coast/bake
	python3 tools/island.py

.PHONY: atlas
atlas:
	python3 tools/atlas.py

.PHONY: coast-test
coast-test: game .local/runner
	python3 tools/tests/coast.py --talk --doors $(COAST_ARGS)

.PHONY: vistas-test
vistas-test: game .local/runner
	python3 tools/tests/vistas.py $(VISTA_ARGS)

.PHONY: entry-test party-test music-test postgame-test campaign-report
entry-test: game .local/runner
	python3 tools/tests/entry.py $(ENTRY_ARGS)

party-test: game .local/runner
	python3 tools/tests/party.py

CAMPAIGN ?= .local/qualification
music-test: game .local/runner
	python3 tools/tests/music.py "$(CAMPAIGN)"

postgame-test: game .local/runner
	python3 tools/tests/postgame.py "$(CAMPAIGN)"

campaign-report:
	python3 tools/tests/qualify.py "$(CAMPAIGN)"

.PHONY: fair-test
fair-test: game .local/runner
	python3 tools/tests/fair.py

.PHONY: tempo-test
tempo-test: game .local/runner
	python3 tools/tests/tempo.py

.PHONY: archive-test
archive-test: game .local/runner
	python3 tools/tests/archive.py

.PHONY: venues-test gates-test
venues-test: game .local/runner
	python3 tools/tests/venues.py
gates-test: game .local/runner
	python3 tools/tests/progression.py
