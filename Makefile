CC      ?= cc
CFLAGS  ?= -O0 -g

# Shared with clangd.
COMMON_FLAGS := $(strip $(shell cat compile_flags.txt))
FILE    ?= input.txt

# Numbered days only (day1, day12, ...), so the dayN template is excluded.
DAYS := $(notdir $(basename $(wildcard day[0-9]*/day[0-9]*.c)))
BINS := $(join $(addsuffix /,$(DAYS)),$(addsuffix .out,$(DAYS)))
BUILD_TARGETS := $(addprefix build-,$(DAYS))
RUN_TARGETS   := $(addprefix run-,$(DAYS))

# Records the last FILE value; only touched when it changes, forcing a rebuild.
FILE_STAMP := .file.stamp

.PHONY: all clean FORCE $(BUILD_TARGETS) $(RUN_TARGETS)
all: $(BINS)

# `make build-dayN` builds dayN/dayN.out
# `make run-dayN` builds it if needed, then runs it from dayN/
.SECONDEXPANSION:
$(BUILD_TARGETS): build-%: $$*/$$*.out

$(RUN_TARGETS): run-%: build-%
	cd $* && ./$*.out

$(BINS): %.out: %.c main.c compile_flags.txt $(FILE_STAMP)
	$(CC) $(COMMON_FLAGS) $(CFLAGS) -DDAY_N=$(patsubst day%,%,$(notdir $*)) -DINPUT_FILE='"$(FILE)"' -o $@ $(filter %.c,$^)

$(FILE_STAMP): FORCE
	@echo '$(FILE)' | cmp -s - $@ || echo '$(FILE)' > $@

# `make setup-dayX` creates dayX/, copies the template, and downloads the input and puzzle text.
setup-day%:
	mkdir -p day$*
	[ -e day$*/day$*.c ] || cp dayN/dayN.c day$*/day$*.c
	aoc -d $* -i day$*/input.txt -p day$*/day$*.md -o download

clean:
	rm -f $(BINS) $(FILE_STAMP)
