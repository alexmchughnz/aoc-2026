CC      ?= cc
CFLAGS  ?= -O0 -g

# Shared with clangd.
COMMON_FLAGS := $(strip $(file < compile_flags.txt))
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

$(BINS): %.out: %.c main.c compile_flags.txt $(FILE_STAMP)
	$(CC) $(COMMON_FLAGS) $(CFLAGS) -DDAY_N=$(patsubst day%,%,$(notdir $*)) -DINPUT_FILE='"$(FILE)"' -o $@ $(filter %.c,$^)

$(FILE_STAMP): FORCE
	@echo '$(FILE)' | cmp -s - $@ || echo '$(FILE)' > $@

clean:
	rm -f $(BINS) $(FILE_STAMP)
