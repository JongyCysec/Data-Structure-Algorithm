CXX      = g++
CXXFLAGS = -w -O2 -std=c++17 -Iinclude
SRC_DIR  = src
BIN_DIR  = bin
DEP_DIR  = .deps
LIB_DIR  = include
LIB_OBJ  = .lib

SRCS    = $(shell find $(SRC_DIR) -name "*.cpp")
TARGETS = $(patsubst $(SRC_DIR)/%.cpp, $(BIN_DIR)/%, $(SRCS))
DEPS    = $(patsubst $(SRC_DIR)/%.cpp, $(DEP_DIR)/%.d, $(SRCS))

LIB_SRCS = $(shell find $(LIB_DIR) -name "*.cpp")
LIB_OBJS = $(patsubst $(LIB_DIR)/%.cpp, $(LIB_OBJ)/%.o, $(LIB_SRCS))

all: $(TARGETS)

$(LIB_OBJ)/%.o: $(LIB_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@printf "  \033[35mLIB\033[0m %s\n" "$<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(BIN_DIR)/%: $(SRC_DIR)/%.cpp $(LIB_OBJS)
	@mkdir -p $(dir $@) $(dir $(patsubst $(BIN_DIR)/%, $(DEP_DIR)/%.d, $@))
	@printf "  \033[34mCC\033[0m  %s\n" "$<"
	@$(CXX) $(CXXFLAGS) -MMD -MP -MF $(patsubst $(BIN_DIR)/%, $(DEP_DIR)/%.d, $@) $< $(LIB_OBJS) -o $@
	@printf "  \033[32mOK\033[0m  %s\n" "$@"

# Prevent .d files from matching the %: catch-all rule
$(DEP_DIR)/%.d: ;

-include $(DEPS)

# make <subdir>/<name> — compile only
%:
	@$(MAKE) --no-print-directory $(BIN_DIR)/$@

clean:
	rm -rf $(BIN_DIR) $(DEP_DIR) $(LIB_OBJ)

# make run <subdir>/<name> — compile and run
ifeq (run,$(firstword $(MAKECMDGOALS)))
  RUN_TARGET := $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
  ifneq ($(RUN_TARGET),)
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
