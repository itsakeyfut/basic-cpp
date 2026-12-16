CXX      := clang++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic

# make run 01_types/ の 2 番目の引数をディレクトリとして受け取る
ifeq (run,$(firstword $(MAKECMDGOALS)))
  TARGET_DIR := $(patsubst %/,%,$(word 2,$(MAKECMDGOALS)))
  $(eval .PHONY: $(word 2,$(MAKECMDGOALS)))
  $(eval $(word 2,$(MAKECMDGOALS)):;@:)
endif

.PHONY: run
run:
	@test -n "$(TARGET_DIR)" || (echo "usage: make run 01_types/" && exit 1)
	$(CXX) $(CXXFLAGS) $(TARGET_DIR)/main.cpp -o $(TARGET_DIR)/main.exe
	./$(TARGET_DIR)/main.exe