# Makefile simples para compilar qualquer .cpp em src/ e colocar binários em bin/
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Iinclude
SRCDIR := src
BINDIR := bin
INCDIR := include
SOURCES := $(wildcard $(SRCDIR)/*.cpp)
OBJECTS := $(patsubst $(SRCDIR)/%.cpp,$(BINDIR)/%.o,$(SOURCES))
TARGET := $(BINDIR)/project.exe
LIBSTATIC := $(BINDIR)/libproject.a
LIBSHARED := $(BINDIR)/libproject.so
DLL := $(BINDIR)/libproject.dll

# objetos sem o main (para as libs)
LIBOBJECTS := $(filter-out $(BINDIR)/main.o, $(OBJECTS))

.PHONY: all dirs clean test

all: dirs $(TARGET) $(LIBSTATIC) $(LIBSHARED) $(DLL)

dirs:
	mkdir -p $(BINDIR)

# compile each .cpp in src to an object in bin/
$(BINDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# main executable (links all object files)
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJECTS)

# static library (.a)
$(LIBSTATIC): $(LIBOBJECTS)
	ar rcs $@ $(LIBOBJECTS)

# shared library (.so)
$(LIBSHARED): $(LIBOBJECTS)
	$(CXX) -shared -fPIC -o $@ $(LIBOBJECTS)

# optional DLL (for Windows builds)
$(DLL): $(LIBOBJECTS)
	$(CXX) -shared -o $@ $(LIBOBJECTS) || echo "Could not build .dll on this platform."

# Build tests: compiles test/main.cpp and src/bib.cpp into bin/testRegressivo.exe
test: dirs $(BINDIR)/testRegressivo.exe

$(BINDIR)/testRegressivo.exe: $(SRCDIR)/bib.cpp test/main.cpp
	$(CXX) $(CXXFLAGS) -Iinclude -o $@ test/main.cpp $(SRCDIR)/bib.cpp

clean:
	rm -rf $(BINDIR)/*
