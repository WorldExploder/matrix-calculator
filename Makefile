CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
SRCDIR = src
BUILDDIR = build

SOURCES = $(SRCDIR)/matrix.cpp $(SRCDIR)/main.cpp
TEST_SOURCES = $(SRCDIR)/matrix.cpp $(SRCDIR)/test.cpp

TARGET = matrix_app
TEST_TARGET = test_app

all: $(TARGET) $(TEST_TARGET)

$(TARGET): $(SOURCES)
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -o $(BUILDDIR)/$(TARGET) $(SOURCES)

$(TEST_TARGET): $(TEST_SOURCES)
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -o $(BUILDDIR)/$(TEST_TARGET) $(TEST_SOURCES)

test: $(TEST_TARGET)
	./$(BUILDDIR)/$(TEST_TARGET)

run: $(TARGET)
	./$(BUILDDIR)/$(TARGET)

clean:
	rm -rf $(BUILDDIR)
	rm -rf docs/html docs/latex

doc:
	doxygen Doxyfile

.PHONY: all test run clean doc