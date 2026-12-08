CXX	    := g++
TARGET	:= bishop
SRCS    := main.cpp bishopAlgo/bishop.cpp hasher/hasher.cpp

BUILD   ?= debug
OBJDIR  := build/$(BUILD)
OBJS    := $(SRCS:%.cpp=$(OBJDIR)/%.o)
DEPS    := $(OBJS:.o=.d)

SHARED_FLAGS := -std=c++23 -Wall -Wextra -Wpedantic -IbishopAlgo -Ihasher -Ierrors
DEBUG        := -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer
RELEASE      := -O2 -DNDEBUG -flto -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fPIE -Wformat -Wformat-security

LDDEBUG  := -fsanitize=address,undefined
LDREL    := -flto -pie -s -Wl,-z,relro,-z,now
LDLIBS   := -lblake3

ifeq ($(BUILD), release)
	CXXFLAGS := $(SHARED_FLAGS) $(RELEASE)
	LDFLAGS  := $(LDREL)
else
	CXXFLAGS := $(SHARED_FLAGS) $(DEBUG)
	LDFLAGS  := $(LDDEBUG)
endif

all: $(OBJDIR)/$(TARGET)

$(OBJDIR)/$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build

run: all
	./$(OBJDIR)/$(TARGET)

asm: all
	gdb -q \
		-ex "break main" \
		-ex "run" \
		-ex "layout split" \
		./$(OBJDIR)/$(TARGET)

-include $(DEPS)
.PHONY: all clean run asm