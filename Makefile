CXX = g++
CXXFLAGS = -O2 -Wall -std=c++17
SRCDIR = src
OBJDIR = obj
SRCS = $(wildcard $(SRCDIR)/*.cpp) $(wildcard $(SRCDIR)/algorithms/*.cpp)
OBJS = $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(SRCS))
TARGET = pagewhisper

.PHONY: all clean traces

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -I$(SRCDIR) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)/algorithms

traces:
	python3 scripts/gen_traces.py

clean:
	rm -rf $(OBJDIR) $(TARGET) *.csv
