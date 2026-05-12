# Compiler 
CXX      = g++

# Options
# -w : hide warnings
# -Iinclude : include 폴더를 헤더 검색 경로에 추가
CXXFLAGS = -w -O2 -std=c++17 -Iinclude

# Directory Variables
SRC_DIR  = src
BIN_DIR  = bin
DEP_DIR  = .deps
LIB_DIR  = include
LIB_OBJ  = .lib

# Variables collecting source files
SRCS    = $(shell find $(SRC_DIR) -name "*.cpp")
TARGETS = $(patsubst $(SRC_DIR)/%.cpp, $(BIN_DIR)/%, $(SRCS))
DEPS    = $(patsubst $(SRC_DIR)/%.cpp, $(DEP_DIR)/%.d, $(SRCS))
LIB_SRCS = $(shell find $(LIB_DIR) -name "*.cpp")
LIB_OBJS = $(patsubst $(LIB_DIR)/%.cpp, $(LIB_OBJ)/%.o, $(LIB_SRCS))

# Default target. The first target in a Makefile is selected when no target is specified.
# Builds all binaries listed in TARGETS via the pattern rule $(BIN_DIR)/%.
all: $(TARGETS)

# Rebuild if the source or any tracked header (via .d) is newer than the binary.
# The recipe runs only after all prerequisites are ready; fails if any prerequisite fails.
# $@  : the target (e.g. bin/array/spiral)
# $<  : the first prerequisite (e.g. src/array/spiral.cpp)
$(BIN_DIR)/%: $(SRC_DIR)/%.cpp $(LIB_OBJS)
	@mkdir -p $(dir $@) $(dir $(patsubst $(BIN_DIR)/%, $(DEP_DIR)/%.d, $@))
	@printf "  \033[34mCC\033[0m  %s\n" "$<"

	# -MMD: generate a .d dependency file listing the source and all included headers
	# -MP : add a phony target for each header to prevent errors when headers are deleted
	# -MF : specify the output path for the .d file
	@$(CXX) $(CXXFLAGS) -MMD -MP -MF $(patsubst $(BIN_DIR)/%, $(DEP_DIR)/%.d, $@) $< $(LIB_OBJS) -o $@
	@printf "  \033[32mOK\033[0m  %s\n" "$@"

$(LIB_OBJ)/%.o: $(LIB_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@printf "  \033[35mLIB\033[0m %s\n" "$<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

# Declare .d files with an empty recipe so they are never passed to the catch-all rule below.
# If a .d file is missing, Make treats it as already handled (no-op) instead of trying to build it.
$(DEP_DIR)/%.d: ;

# Inject all .d files into the Makefile so Make tracks header dependencies.
# The leading '-' suppresses errors when .d files don't exist yet (e.g. on first build).
# Must come before the catch-all rule (%:) so .d targets don't fall through to it.
-include $(DEPS)

# make <subdir>/<name> — compile only
# $(MAKE) : the current make binary; propagates flags (e.g. -j4) to the sub-make invocation.
# @        : suppresses echoing the command itself to the terminal.
%:
	@$(MAKE) --no-print-directory $(BIN_DIR)/$@

clean:
	rm -rf $(BIN_DIR) $(DEP_DIR) $(LIB_OBJ)

# make run <subdir>/<name> — compile and run
# MAKECMDGOALS : all targets passed to make (e.g. "run array/spiral")
# firstword    : extracts the first word from a list (e.g. "run")
# ifeq (A, B)  : evaluated at parse time, not at recipe time; activates the block only when the first target is "run"
ifeq (run,$(firstword $(MAKECMDGOALS)))
  # words    : returns the number of words in a list (e.g. "run array/spiral" → 2)
  # wordlist : extracts words from s to e (e.g. wordlist 2,2,"run array/spiral" → "array/spiral")
  # extracts everything after "run" as RUN_TARGET
  RUN_TARGET := $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
  ifneq ($(RUN_TARGET),)
    # "make run array/spiral" passes both "run" and "array/spiral" as targets to Make.
    # Intercept array/spiral with an empty recipe so it doesn't fall through to the catch-all rule.
    # Compilation and execution are handled entirely by the run: recipe below.
    $(RUN_TARGET):
		@:
  endif
endif

run:
	@if [ -z "$(RUN_TARGET)" ]; then \
		echo "Usage: make run <subdir>/<name>"; \
		exit 1; \
	fi; \
	src="$(SRC_DIR)/$(RUN_TARGET).cpp"; \
	bin="$(BIN_DIR)/$(RUN_TARGET)"; \
	if [ ! -f "$$src" ]; then \
		printf "\033[31mError:\033[0m %s not found\n" "$$src"; exit 1; \
	fi; \
	$(MAKE) --no-print-directory $(BIN_DIR)/$(RUN_TARGET) || exit 1; \
	printf "\033[33m%s\033[0m\n" "────────────────────────────────"; \
	printf "\033[33m Run:\033[0m %s\n" "$(RUN_TARGET)"; \
	printf "\033[33m%s\033[0m\n" "────────────────────────────────"; \
	./$$bin; \
	printf "\033[33m%s\033[0m\n" "────────────────────────────────"

.PHONY: all clean run
