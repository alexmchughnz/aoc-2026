CC      ?= cc
CFLAGS  ?= -std=c17 -Wall -Wextra -O2 -g
FILE    ?= input.txt

DAYS := $(notdir $(basename $(wildcard day*/day*.c)))
BINS := $(join $(addsuffix /,$(DAYS)),$(addsuffix .out,$(DAYS)))

# Records the last FILE value; only touched when it changes, forcing a rebuild.
FILE_STAMP := .file.stamp

.PHONY: all clean FORCE $(DAYS)
all: $(BINS)

# `make dayN` builds dayN/dayN.out and runs it from dayN/
.SECONDEXPANSION:
$(DAYS): $$@/$$@.out
	cd $@ && ./$@.out

$(BINS): %.out: %.c main.c $(FILE_STAMP)
	$(CC) $(CFLAGS) -I. -DDAY_N=$(patsubst day%,%,$(notdir $*)) -DINPUT_FILE='"$(FILE)"' -o $@ $(filter %.c,$^)

$(FILE_STAMP): FORCE
	@echo '$(FILE)' | cmp -s - $@ || echo '$(FILE)' > $@

clean:
	rm -f $(BINS) $(FILE_STAMP)
