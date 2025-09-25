CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET_APP = matrix_app
TARGET_TEST = test_app
SRC_DIR = src

SOURCES_APP = $(SRC_DIR)/matrix.cpp $(SRC_DIR)/main.cpp
SOURCES_TEST = $(SRC_DIR)/matrix.cpp $(SRC_DIR)/test.cpp

all: $(TARGET_APP) $(TARGET_TEST)

$(TARGET_APP): $(SOURCES_APP)
	$(CXX) $(CXXFLAGS) -o $(TARGET_APP) $(SOURCES_APP)

$(TARGET_TEST): $(SOURCES_TEST)
	$(CXX) $(CXXFLAGS) -o $(TARGET_TEST) $(SOURCES_TEST)

clean:
	rm -f $(TARGET_APP) $(TARGET_TEST)

run: $(TARGET_APP)
	./$(TARGET_APP)

test: $(TARGET_TEST)
	./$(TARGET_TEST)

.PHONY: all clean run test