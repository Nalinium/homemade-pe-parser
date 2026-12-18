# Compiler
CXX = g++
# Compiler flags
CXXFLAGS = -Wall -Werror

# build folder
BUILDDIR = build
# Target executable
TARGET = $(BUILDDIR)/main
# For deleting the target
TARGET_DEL = $(BUILDDIR)/main
# Object directory
OBJDIR = $(BUILDDIR)/obj

# Source folder
SRCSDIR = src
# Source file
SRCS = main.cpp
# Object files
OBJS = $(SRCS:%.cpp=$(OBJDIR)/%.o)

# Default rule to build the executable
all: $(TARGET)

# syntaxe:
# $@ => cible
# $< => 1ere dependance
# $^ => toutes les dependances
# ---------------------
# cible: dépendance
# 	commande

# Edition de liens
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

# Compilation
$(OBJDIR)/%.o: $(SRCSDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create directory
$(OBJDIR):
	mkdir -p $@

# Clean rule to remove generated files/folders
clean:
	rm -rf $(BUILDDIR)