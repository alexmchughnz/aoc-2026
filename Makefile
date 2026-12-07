CC      ?= cc
CFLAGS  ?= -std=c17 -Wall -Wextra -O2 -g

DAYS := $(notdir $(basename $(wildcard day*/day*.c)))
BINS := $(join $(addsuffix /,$(DAYS)),$(addsuffix .out,$(DAYS)))

.PHONY: all clean $(DAYS)
all: $(BINS)

# `make dayN` builds dayN/dayN.out and runs it from dayN/
.SECONDEXPANSION:
$(DAYS): $$@/$$@.out
	cd $@ && ./$@.out

$(BINS): %.out: %.c main.c
	$(CC) $(CFLAGS) -I. -DDAY_N=$(patsubst day%,%,$(notdir $*)) -o $@ $(filter %.c,$^)

clean:
	rm -f $(BINS)
