#  Copyright 2022-2025 Herb Sutter
#  SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#  
#  Part of the Cppfront Project, under the Apache License v2.0 with LLVM Exceptions.
#  See https://github.com/hsutter/cppfront/blob/main/LICENSE for license information.
#
#  This Makefile is strictly optional and is just a convenience for building cppfront.
#  You can also build cppfront by running the cppfront.cpp source file through your 
#  C++ compiler in the normal manner.

all: cppfront.exe source/reflect.h include/cpp2regex.h

CXX ?= g++
CPPFRONT ?= ./cppfront.exe
CFLAGS ?=
REGRESS_LABEL ?= regress
REGRESS_STD ?= c++2b

AFL_CXX ?= afl-clang-fast++
FUZZ_MODE ?= -p -include-std
FUZZ_CORPUS ?= fuzz-corpus
FUZZ_OUT ?= fuzz-findings

CFLAGS += -Wall -Werror -Wextra -Wpedantic

ifeq (${DEBUG},1)
CFLAGS += -g
endif
ifeq (${RELEASE},1)
CFLAGS += -O3
endif
ifeq (${PROFILE},1)
CFLAGS += -pg
endif
ifeq (${SANITIZE},1)
CFLAGS += -fsanitize=address -fsanitize=undefined
endif
ifeq (${COVERAGE},1)
CFLAGS += --coverage
endif

cppfront.exe: source/cppfront.cpp source/common.h source/cpp2regex.h include/cpp2regex.h source/cpp2util.h include/cpp2util.h source/io.h source/lex.h source/parse.h source/reflect.h source/sema.h source/to_cpp1.h
	${CXX} -std=c++20 -o cppfront.exe -Iinclude ${CFLAGS} source/cppfront.cpp

include/cpp2regex.h: include/cpp2regex.h2
	${CPPFRONT} include/cpp2regex.h2 -o include/cpp2regex.h

source/reflect.h: source/reflect.h2
	${CPPFRONT} source/reflect.h2 -o source/reflect.h

regress: cppfront.exe
	cd regression-tests && \
	bash ./run-tests.sh -e ../cppfront.exe -c ${CXX} -l ${REGRESS_LABEL} -s ${REGRESS_STD}

#  Build cppfront with AFL++'s instrumenting compiler. Keep -Werror off here:
#  it's a dev-only binary and the instrumentation pass can trip warnings the
#  normal compiler doesn't.
cppfront-afl.exe: source/cppfront.cpp source/common.h source/cpp2regex.h include/cpp2regex.h source/cpp2util.h include/cpp2util.h source/io.h source/lex.h source/parse.h source/reflect.h source/sema.h source/to_cpp1.h
	${AFL_CXX} -std=c++20 -o cppfront-afl.exe -Iinclude -Wall -Wextra -Wpedantic source/cppfront.cpp

#  Same, but with ASan/UBSan - slower, so use it to re-run and triage
#  whatever cppfront-afl.exe finds rather than as the main fuzzing binary.
cppfront-afl-asan.exe: source/cppfront.cpp source/common.h source/cpp2regex.h include/cpp2regex.h source/cpp2util.h include/cpp2util.h source/io.h source/lex.h source/parse.h source/reflect.h source/sema.h source/to_cpp1.h
	AFL_USE_ASAN=1 AFL_USE_UBSAN=1 ${AFL_CXX} -std=c++20 -o cppfront-afl-asan.exe -Iinclude -Wall -Wextra -Wpedantic source/cppfront.cpp

#  Seed corpus: every regression-tests/*.cpp2 file, both the pure2- and
#  mixed- ones. The mixed- seeds that actually use Cpp1 passthrough syntax
#  will immediately hit "pure-cpp2 switch disables Cpp1 syntax" under the
#  default FUZZ_MODE below and contribute little - that's fine, AFL just
#  won't get much mileage out of those specific seeds. For mixed-mode
#  (non -p) coverage of the Cpp1-passthrough lexer/parser paths, run a
#  separate campaign: `make fuzz FUZZ_MODE= FUZZ_OUT=fuzz-findings-mixed`.
${FUZZ_CORPUS}:
	mkdir -p ${FUZZ_CORPUS}
	cp regression-tests/*.cpp2 ${FUZZ_CORPUS}/

#  cppfront reads from its literal "stdin" argument specially (see
#  source/io.h), which sidesteps its "source filename must end with .cpp2
#  or .h2" check - so afl-fuzz can feed mutated input over the target's
#  actual stdin with no @@ file-naming workaround needed.
fuzz: cppfront-afl.exe ${FUZZ_CORPUS}
	afl-fuzz -i ${FUZZ_CORPUS} -o ${FUZZ_OUT} -- ./cppfront-afl.exe stdin ${FUZZ_MODE} -o /dev/null

#  Resume a previously interrupted session instead of starting over.
fuzz-resume: cppfront-afl.exe
	afl-fuzz -i - -o ${FUZZ_OUT} -- ./cppfront-afl.exe stdin ${FUZZ_MODE} -o /dev/null

clean:
	rm -f cppfront.exe cppfront-afl.exe cppfront-afl-asan.exe
