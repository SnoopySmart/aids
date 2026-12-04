SRC := \
	aids.c \

DEFAULT_CFLAGS := -pipe -march=native -std=c11
CFLAGS         ?= -Og -ggdb3
LIBRARIES      += vulkan
CC             ?= cc
BUILDDIR       ?= out
TARGET         ?= a.out
.DEFAULT_GOAL   = $(BUILDDIR)/$(TARGET)

OBJ = $(addprefix $(BUILDDIR)/,$(SRC:.c=.o))
LIBRARIES := $(addprefix -l,$(LIBRARIES))

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(BUILDDIR)/%.o: %.c | $(BUILDDIR)
	@mkdir -p $(dir $@)
	$(CC) -o $@ $(DEFAULT_CFLAGS) $(CFLAGS) -c $<

$(BUILDDIR)/%: | $(BUILDDIR)
	@mkdir -p $(dir $@)
	$(CC) -o $@ $(DEFAULT_CFLAGS) $(CFLAGS) $(LIBRARIES) $^

$(BUILDDIR)/%.a: | $(BUILDDIR)
	@mkdir -p $(dir $@)
	ar rcsu $@ $^

$(BUILDDIR)/%.so: | $(BUILDDIR)
	@mkdir -p $(dir $@)
	$(CC) -shared -o $@ $(DEFAULT_CFLAGS) $(CFLAGS) $(LIBRARIES) $^

$(BUILDDIR)/$(TARGET): aids.c aids.h

.PHONY: clean
clean:
	-rm -rf $(BUILDDIR)

