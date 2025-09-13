# Adapted from Job Vranish's Makefile
# (https://spin.atomicobject.com/2016/08/26/makefile-c-projects/)

BIN_TARGET := meld

BUILD_DIR := ./build
SRC_DIRS := ./src

CXX := g++
CXXFLAGS := -std=c++17 -g

# Find all the C++ files we want to compile
# Note the single quotes around the * expressions. The shell will incorrectly
# expand these otherwise, but we want to send the * directly to the find
# command.
SRCS := $(shell find $(SRC_DIRS) -name '*.cpp')

# Prepends BUILD_DIR and appends .o to every src file
# As an example, ./your_dir/hello.cpp turns into ./build/./your_dir/hello.o
OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

# Add special object data.o
OBJS += $(BUILD_DIR)/data.o

# String substitution (suffix version without %).
# As an example, ./build/hello.o turns into ./build/hello.d
DEPS := $(OBJS:.o=.d)

# Every folder in ./src will need to be passed to GCC so that it can find header
# files
INC_DIRS := $(shell find $(SRC_DIRS) -type d)

# Add a prefix to INC_DIRS. So moduleA would become -ImoduleA. GCC understands
# this -I flag
INC_FLAGS = $(addprefix -I,$(INC_DIRS))

# The -MMD and -MP flags together generate Makefiles for us!
# These files will have .d instead of .o as the output. The .o files will also
# be generated.
CPPFLAGS = $(INC_FLAGS) -MMD -MP -DJSON_DIAGNOSTICS=1

TEST_TARGET := test-runner
TEST_SRCS := $(shell find test -name '*.cpp')
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD_DIR)/%.o)
TEST_DEPS := $(TEST_OBJS:.o=.d)

.PHONY: all
all: $(BUILD_DIR)/$(BIN_TARGET) $(BUILD_DIR)/$(TEST_TARGET)

.PHONY: install
install: $(BUILD_DIR)/$(BIN_TARGET)
	@mkdir -p $(HOME)/bin
	cp $(BUILD_DIR)/$(BIN_TARGET) $(HOME)/bin

.PHONY: uninstall
uninstall:
	rm -f $(HOME)/bin/$(BIN_TARGET)

# Special object that contains the data
$(BUILD_DIR)/data.o: src/data.json src/data.h
	@mkdir -p $(dir $@)
	echo '#include "data.h"' > $(BUILD_DIR)/data.cpp
	echo 'namespace ccm::meld {' >> $(BUILD_DIR)/data.cpp
	xxd -i -n meldData src/data.json \
		| sed 's/unsigned/const unsigned/' >> $(BUILD_DIR)/data.cpp
	echo '}' >> $(BUILD_DIR)/data.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $(BUILD_DIR)/data.cpp -o $@

# Build step for C++ source
$(BUILD_DIR)/test/%.o: INC_FLAGS += -Itest
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

# Build step for the executable
$(BUILD_DIR)/$(BIN_TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Build step for the tests
$(BUILD_DIR)/$(TEST_TARGET): $(TEST_OBJS) $(filter-out %/src/main.o,$(OBJS))
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: test
test: $(BUILD_DIR)/$(TEST_TARGET)
	cd $(BUILD_DIR); ./$(TEST_TARGET)

# Include the .d makefiles. The - at the front suppresses the errors of missing
# Makefiles. Initially, all the .d files will be missing, and we don't want
# those errors to show up.
-include $(DEPS) $(TEST_DEPS)