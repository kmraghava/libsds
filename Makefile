
# Compiler
CC := gcc
CPP := g++

# Build directory
build_dir := build

# Package name
pkg_name := kmrSDS

# Install directory
install_dir := /usr/local

#make install target
install: all
	mkdir -p $(install_dir)/include/$(pkg_name)
	cp  include/* $(install_dir)/include/$(pkg_name)/


######################################################################
#  TESTING
######################################################################

# Libraries to compile with
TLDLIBS := -lkmrSDS

# sources
test_src_dir := test

# Build directory for unit tests
test_build_dir := $(build_dir)/test

# unit test sources
test_sources := $(test_src_dir)/tlist.cpp \
                $(test_src_dir)/unit_test.cpp \
                \

#unit test object files
test_cpp_objs := $(patsubst %.cpp, $(test_build_dir)/%.o, $(filter %.cpp, $(test_sources)))
test_c_objs := $(patsubst %.c, $(test_build_dir)/%.o, $(filter %.c, $(test_sources)))
test_objects := $(test_cpp_objs) $(test_c_objs)

#Test target
test: $(test_build_dir)/unit_test

$(test_build_dir)/unit_test: $(test_objects)
	$(CPP) -o $@ $^ $(TLDLIBS)

$(test_build_dir)/%.o: %.cpp
	mkdir -p $(dir $@)
	$(CPP) -o $@ -c $<

$(test_build_dir)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) -o $@ -c $<

clean:
	rm -rf $(build_dir)

.PHONY: all clean

