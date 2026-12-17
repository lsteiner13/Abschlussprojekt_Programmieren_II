# -------- User-configurable --------
TARGET       ?= abschlussprojekt_programmieren_2
BUILD        ?= release

# -------- Tools --------
CXX          ?= g++

# -------- Third-party paths --------
EIGEN_DIR    := thirdparty/eigen-5.0.1
MCIGRAPH_DIR := thirdparty/MCIGraph
RAYLIB_DIR   := $(MCIGRAPH_DIR)/thirdparty/raylib-5.0/src

# -------- Windows vs POSIX shell helpers --------
ifeq ($(OS),Windows_NT)
  SHELL        := cmd.exe
  .SHELLFLAGS  := /C
  EXE          := .exe
  MKDIR        = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
  RMDIR        := rmdir /S /Q
  PLATFORM_LIBS := -lraylib -lgdi32 -lwinmm -lopengl32 -lpthread
  STATIC_FLAGS := -static -static-libgcc -static-libstdc++
else
  EXE          :=
  MKDIR        = mkdir -p "$(1)"
  RMDIR        := rm -rf
  PLATFORM_LIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
  STATIC_FLAGS :=
endif

# -------- Sources / Outputs --------
rwildcard    = $(wildcard $1$2) $(foreach d,$(wildcard $1*),$(call rwildcard,$d/,$2))
SRCS         := $(call rwildcard,src/,*.cpp)
BUILD_DIR    := build/$(BUILD)
OBJ_DIR      := $(BUILD_DIR)/obj
OBJS         := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS         := $(OBJS:.o=.d)
OUT          := $(BUILD_DIR)/$(TARGET)$(EXE)

# -------- Flags --------
ifeq ($(BUILD),debug)
  OPT_FLAGS  := -O0 -g -DDEBUG
else ifeq ($(BUILD),release)
  OPT_FLAGS  := -O2
else
  $(error Unknown BUILD=$(BUILD). Use BUILD=debug or BUILD=release)
endif

INCLUDES     := -isystem $(EIGEN_DIR) -isystem $(MCIGRAPH_DIR) -isystem $(RAYLIB_DIR) -Isrc
CXXFLAGS     := -Wall -Werror -Wno-error=sign-compare -Wno-error=narrowing -std=c++17 $(OPT_FLAGS) $(INCLUDES)
LDFLAGS      := -L$(RAYLIB_DIR) $(STATIC_FLAGS)
LDLIBS       := $(PLATFORM_LIBS)

# -------- Default target --------
.PHONY: all release debug run clean
all: $(OUT)

$(OUT): $(OBJS) | $(BUILD_DIR)
	$(CXX) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: src/%.cpp | $(OBJ_DIR)
	@$(call MKDIR,$(patsubst %/,%,$(dir $@)))
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR) $(OBJ_DIR):
	$(call MKDIR,$@)

-include $(DEPS)

# -------- Convenience targets --------
release:
	"$(MAKE)" BUILD=release

debug:
	"$(MAKE)" BUILD=debug

run: all
	"$(OUT)"

clean:
	-$(RMDIR) build
