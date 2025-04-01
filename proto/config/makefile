
# build destination directories
#OUTPUTDIR = ../output/$(MACHINE)
#OBJDIR = $(OUTPUTDIR)/object
#
SRCDIR = ./

PROTOS = $(wildcard $(SRCDIR)/*.proto)
#SOURCES = $(wildcard $(SRCDIR)/*pb-c.c)
#OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.pb-c.c=.o)))

PROTOC = $(shell which protoc-c)

# Build rule for the protocol
#
all: check_protoc proto 

check_protoc:
ifeq (, $(PROTOC))
	$(error "No protoc in $(PATH)")
endif

proto: $(PROTOS)
	$(PROTOC) --c_out=. $^

clean:
	-rm *.pb-c.*

.PHONY: all proto clean
