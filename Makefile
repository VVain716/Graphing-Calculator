# Compiler
CC := gcc

# Directories
SDIR := src
IDIR := include
ODIR := obj


# Flags
CFLAGS := -I$(IDIR)

# Target
TARGET := exec

# Get src and include files
SFILES := $(wildcard $(SDIR)/*.c)
OFILES := $(SFILES:$(SDIR)/%.c=$(ODIR)/%.o)

all : $(TARGET)

$(ODIR):
	mkdir $(ODIR)

# Create .o files
$(ODIR)/%.o : $(SDIR)/%.c | $(ODIR) 
	$(CC) $(CFLAGS) -c $< -o $@
	
$(TARGET) : $(OFILES)
	$(CC) $^ -o $@



clean:
	rm -rf $(ODIR) $(TARGET)

.PHONY: all clean

