
# build destination directories
#OUTPUTDIR = ../output/$(MACHINE)
#OBJDIR = $(OUTPUTDIR)/object
#
SRCDIR = ./

PROTOS = $(wildcard $(SRCDIR)/*.proto)
#SOURCES = $(wildcard $(SRCDIR)/*pb-c.c)
#OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.pb-c.c=.o)))

PROTOC = $(shell which protoc-c)
ifeq (, $(PROTOC))
 $(error "No protoc in $(PATH)")
endif

# Build rule for the protocol
#
all: proto 
	
proto: $(PROTOS)
	$(PROTOC) --c_out=. $^

clean:
	rm -f *.pb-c.*

.PHONY: all proto clean
