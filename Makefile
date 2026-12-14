CXX := g++
AR := ar
CPPFLAGS := -Iinclude
CXXFLAGS := -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -Wextra -Wpedantic -g3 -O0 -MMD -MP
LDFLAGS :=
LDLIBS :=
BUILD := build

ifeq ($(OS),Windows_NT)
CPPFLAGS += -D__USE_MINGW_ANSI_STDIO=1
SHELL := cmd.exe
.SHELLFLAGS := /C
EXE := .exe
define ensure_dir
if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
endef
define run_program
@chcp 65001 >NUL && "$(subst /,\,$(1))"
endef
else
SHELL := /bin/sh
EXE :=
define ensure_dir
mkdir -p "$(1)"
endef
define run_program
./$(1)
endef
endif

SOURCES := $(sort $(wildcard src/*.cpp src/*/*.cpp))
DEMOS := $(sort $(wildcard examples/*_demo.cpp examples/*/*_demo.cpp))
TESTS := $(sort $(wildcard tests/test_*.cpp tests/*/test_*.cpp))
OBJECTS := $(patsubst %.cpp,$(BUILD)/obj/%.o,$(SOURCES))
DEMO_OBJECTS := $(patsubst %.cpp,$(BUILD)/obj/%.o,$(DEMOS))
TEST_OBJECTS := $(patsubst %.cpp,$(BUILD)/obj/%.o,$(TESTS))
DEMO_NAMES := $(patsubst %_demo,%,$(basename $(notdir $(DEMOS))))
TEST_NAMES := $(patsubst test_%,%,$(basename $(notdir $(TESTS))))
DEMO_BINS := $(addprefix $(BUILD)/examples/,$(addsuffix _demo$(EXE),$(DEMO_NAMES)))
LIBRARY := $(BUILD)/lib/libds.a
MODULE ?= environment

ifneq ($(words $(DEMO_NAMES)),$(words $(sort $(DEMO_NAMES))))
$(error Duplicate demo module names)
endif
ifneq ($(words $(TEST_NAMES)),$(words $(sort $(TEST_NAMES))))
$(error Duplicate test module names)
endif

.PHONY: all demo run test clean help check-demo check-test
all: $(LIBRARY) $(DEMO_BINS)

$(BUILD)/obj/%.o: %.cpp
	@$(call ensure_dir,$(@D))
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(LIBRARY): $(OBJECTS) Makefile
	@$(call ensure_dir,$(@D))
	$(AR) rcs $@ $(OBJECTS)

define demo_rule
$(BUILD)/examples/$(1)_demo$(EXE): $(BUILD)/obj/$(patsubst %.cpp,%.o,$(2)) $(LIBRARY)
	@$$(call ensure_dir,$$(@D))
	$$(CXX) $$(LDFLAGS) $$^ $$(LDLIBS) -o $$@
endef
$(foreach source,$(DEMOS),$(eval $(call demo_rule,$(patsubst %_demo,%,$(basename $(notdir $(source)))),$(source))))

define test_rule
$(BUILD)/tests/test_$(1)$(EXE): $(BUILD)/obj/$(patsubst %.cpp,%.o,$(2)) $(LIBRARY)
	@$$(call ensure_dir,$$(@D))
	$$(CXX) $$(LDFLAGS) $$^ $$(LDLIBS) -o $$@
.PHONY: run-test-$(1)
run-test-$(1): $(BUILD)/tests/test_$(1)$(EXE)
	$$(call run_program,$$<)
endef
$(foreach source,$(TESTS),$(eval $(call test_rule,$(patsubst test_%,%,$(basename $(notdir $(source)))),$(source))))

check-demo:
	$(if $(filter $(MODULE),$(DEMO_NAMES)),@echo Building demo: $(MODULE),$(error No demo for MODULE=$(MODULE); add examples/chapter/$(MODULE)_demo.cpp))
demo: check-demo $(if $(filter $(MODULE),$(DEMO_NAMES)),$(BUILD)/examples/$(MODULE)_demo$(EXE))
run: demo
	$(call run_program,$(BUILD)/examples/$(MODULE)_demo$(EXE))

ifeq ($(origin MODULE),command line)
check-test:
	$(if $(filter $(MODULE),$(TEST_NAMES)),@echo Testing module: $(MODULE),$(error No test for MODULE=$(MODULE); add tests/chapter/test_$(MODULE).cpp))
test: check-test $(if $(filter $(MODULE),$(TEST_NAMES)),run-test-$(MODULE))
else
test: $(addprefix run-test-,$(TEST_NAMES))
endif

clean:
ifeq ($(OS),Windows_NT)
	powershell.exe -NoProfile -ExecutionPolicy Bypass -File scripts/clean.ps1
else
	rm -rf -- ./build
endif

help:
	@echo Targets: all, demo MODULE=name, run MODULE=name, test [MODULE=name], clean

-include $(OBJECTS:.o=.d) $(DEMO_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d)
