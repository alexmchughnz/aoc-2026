CC      ?= cc
CFLAGS  ?= -O0 -g

# Shared with clangd. ($(shell) rather than $(file <), so it works on macOS's Make 3.81.)
COMMON_FLAGS := $(strip $(shell cat compile_flags.txt))
FILE    ?= input.txt

# Which part(s) `make submit-dayN` sends: empty = both, or PART=1 / PART=2.
PART    ?=

# Numbered days only (day1, day12, ...), so the dayN template is excluded.
DAYS := $(notdir $(basename $(wildcard day[0-9]*/day[0-9]*.c)))
BINS := $(join $(addsuffix /,$(DAYS)),$(addsuffix .out,$(DAYS)))
BUILD_TARGETS  := $(addprefix build-,$(DAYS))
RUN_TARGETS    := $(addprefix run-,$(DAYS))
SUBMIT_TARGETS := $(addprefix submit-,$(DAYS))

# Records the last FILE value; only touched when it changes, forcing a rebuild.
FILE_STAMP := .file.stamp

.PHONY: all clean FORCE $(BUILD_TARGETS) $(RUN_TARGETS) $(SUBMIT_TARGETS)
all: $(BINS)

# `make build-dayN`  builds dayN/dayN.out
# `make run-dayN`    builds it if needed, then runs it from dayN/
# `make submit-dayN` builds, runs, then submits the Part One/Two answers with aoc
.SECONDEXPANSION:
$(BUILD_TARGETS): build-%: $$*/$$*.out

$(RUN_TARGETS): run-%: build-%
	cd $* && ./$*.out

$(SUBMIT_TARGETS): submit-%: build-%
	@[ "$(FILE)" = input.txt ] || { echo "Refusing to submit: FILE=$(FILE), not input.txt"; exit 1; }; \
	out=$$(cd $* && ./$*.out) || exit 1; \
	echo "$$out"; \
	p1=$$(echo "$$out" | sed -n 's/^Part One: *//p'); \
	p2=$$(echo "$$out" | sed -n 's/^Part Two: *//p'); \
	if [ -z "$(PART)" ] || [ "$(PART)" = 1 ]; then \
		if [ -n "$$p1" ]; then \
			echo "Submitting Part One: $$p1"; \
			aoc -d $(subst day,,$*) submit 1 "$$p1" || exit 1; \
		else echo "No Part One answer, skipping"; fi; \
	fi; \
	if [ -z "$(PART)" ] || [ "$(PART)" = 2 ]; then \
		if [ -n "$$p2" ]; then \
			echo "Submitting Part Two: $$p2"; \
			aoc -d $(subst day,,$*) submit 2 "$$p2" || exit 1; \
		else echo "No Part Two answer, skipping"; fi; \
	fi

$(BINS): %.out: %.c main.c compile_flags.txt $(FILE_STAMP)
	$(CC) $(COMMON_FLAGS) $(CFLAGS) -DDAY_N=$(patsubst day%,%,$(notdir $*)) -DINPUT_FILE='"$(FILE)"' -o $@ $(filter %.c,$^)

$(FILE_STAMP): FORCE
	@echo '$(FILE)' | cmp -s - $@ || echo '$(FILE)' > $@

# `make setup-dayX` creates dayX/, copies the template, and downloads the input and puzzle text.
setup-day%:
	mkdir -p day$*
	[ -e day$*/day$*.c ] || cp dayN/dayN.c day$*/day$*.c
	aoc -d $* -i day$*/input.txt -p day$*/day$*.md download

clean:
	rm -f $(BINS) $(FILE_STAMP)