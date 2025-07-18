include ../makefile.inc

# build destination directories
OUTPUTDIR = ../output/$(MACHINE)
OBJDIR = $(OUTPUTDIR)/object

# TARGETS
TARGET_SO = $(OBJDIR)/$(COMPONENT).so

# directories
# source directories
SRCDIR = ./
PROTO_SRCDIR = ../proto/config
INCDIR_PRIV = ../include_priv
INCDIRS = $(INCDIR_PRIV) $(PROTO_SRCDIR) $(if $(STAGINGDIR), $(STAGINGDIR)/include) $(if $(STAGINGDIR), $(STAGINGDIR)/usr/include)
STAGING_LIBDIR = $(if $(STAGINGDIR), -L$(STAGINGDIR)/lib) $(if $(STAGINGDIR), -L$(STAGINGDIR)/usr/lib)

# files
SOURCES = $(wildcard $(SRCDIR)/collectors/*.c) \
          $(wildcard $(SRCDIR)/collectors/wifi/*.c) \
          $(wildcard $(SRCDIR)/event/*.c) \
          $(wildcard $(SRCDIR)/event/format/*.c)

ifeq ($(CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_PROTOBUF),y)
    SOURCES += $(wildcard $(SRCDIR)/protobuf/*.c)
    CFLAGS += -DCONFIG_SAH_DATACOLLECT_COLLECTOR_USE_PROTOBUF
endif

PROTO_SOURCES = $(wildcard $(PROTO_SRCDIR)/*pb-c.c)
OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.c=.o)))
PROTO_OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(PROTO_SOURCES:.c=.o)))

# compilation and linking flags
CFLAGS += -Werror -Wall -Wextra \
          -Wformat=2 -Wshadow \
          -Wwrite-strings -Wredundant-decls \
          -Wmissing-declarations -Wno-attributes \
          -Wno-format-nonliteral \
          -DSAHTRACES_ENABLED -DSAHTRACES_LEVEL=500 \
          -fPIC -g3 $(addprefix -I ,$(INCDIRS))

ifeq ($(CC_NAME),g++)
    CFLAGS += -std=c++2a
else
    CFLAGS += -Wstrict-prototypes -Wold-style-definition -Wnested-externs -std=gnu11
endif

LDFLAGS += -fPIC $(STAGING_LIBDIR) -ldatacollect -lsahtrace -lprotobuf-c -lamxc -lamxj -lamxp -lamxd -lamxb -lamxo -lamxrt

# targets
all: $(TARGET_SO)

$(TARGET_SO): $(OBJECTS) $(PROTO_OBJECTS)
	$(CC) -Wl,-soname,$(COMPONENT).so -o $@ $(OBJECTS) $(PROTO_OBJECTS) $(LDFLAGS)

-include $(OBJECTS:.o=.d)
-include $(PROTO_OBJECTS:.o=.d)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)/
	$(CC) $(CFLAGS) -c -o $@ $<
	@$(CC) $(CFLAGS) -MM -MP -MT '$(@) $(@:.o=.d)' -MF $(@:.o=.d) $(<)

$(OBJDIR)/%.o: $(SRCDIR)/*/%.c | $(OBJDIR)/
	$(CC) $(CFLAGS) -c -o $@ $<
	@$(CC) $(CFLAGS) -MM -MP -MT '$(@) $(@:.o=.d)' -MF $(@:.o=.d) $(<)

$(OBJDIR)/%.o: $(SRCDIR)/*/*/%.c | $(OBJDIR)/
	$(CC) $(CFLAGS) -c -o $@ $<
	@$(CC) $(CFLAGS) -MM -MP -MT '$(@) $(@:.o=.d)' -MF $(@:.o=.d) $(<)

$(OBJDIR)/%.o: $(PROTO_SRCDIR)/%.c
	$(CC) -fPIC -c -o $@ $<
	@$(CC) -fPIC -MM -MP -MT '$(@) $(@:.o=.d)' -MF $(@:.o=.d) $(<)

$(OBJDIR)/:
	$(MKDIR) -p $@

clean:
	rm -rf ../output/ ../$(COMPONENT)-*.* ../$(COMPONENT)_*.*

.PHONY: all clean

