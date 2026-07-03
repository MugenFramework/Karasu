CC     = gcc
CFLAGS = -O2 -Wall -Wextra -IInclude
SRCDIR = Source
OUTDIR = Bin

SOURCES = \
	$(SRCDIR)/Main.c     \
	$(SRCDIR)/Core.c     \
	$(SRCDIR)/Transport.c \
	$(SRCDIR)/Package.c  \
	$(SRCDIR)/Parser.c   \
	$(SRCDIR)/Command.c

.PHONY: all clean

all: $(OUTDIR) $(OUTDIR)/karasu

$(OUTDIR):
	mkdir -p $(OUTDIR)

$(OUTDIR)/karasu: $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $@

clean:
	rm -f $(OUTDIR)/karasu
