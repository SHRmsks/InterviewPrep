# InterviewPrep build commands
#
#   make cli        command-line tool, build/interviewprep
#   make test       rule tests under memory and undefined-behavior checks, then the MCP server
#   make sim        run made-up learners through the queue, to see what a rule change does
#   make resources  data/resources.json from the labels and the Top Interview 150 list
#   make wasm       the C++ core for the website, web/core.wasm
#   make web        the website, one self-contained file, dist/interviewprep.html
#   make mac        the Mac app, dist/InterviewPrep.app. Checks this Mac first.
#   make mac-check  only that check: what this Mac is missing for `make mac`
#   make dmg        a disk image to hand to other people, dist/InterviewPrep.dmg
#   make all        everything above
#
#   make save-progress   your practice record on this Mac, committed and pushed
#   make load-progress   the newest practice record on GitHub, onto this Mac

CXX      ?= clang++
NO_MOVE_WARNING := -Wno-unqualified-std-cast-call
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra $(NO_MOVE_WARNING)
WASI_SDK ?= .tools/wasi-sdk

CORE_SRC := core/json.cpp core/schedule.cpp core/resources.cpp core/profile.cpp \
            core/recommend.cpp core/engine.cpp core/coach.cpp
CORE_HDR := $(wildcard core/*.hpp) core/capi.h
CLI_SRC  := cli/main.cpp cli/mcp.cpp
CLI_HDR  := $(wildcard cli/*.hpp)

.PHONY: all cli test sim resources wasm web mac mac-check dmg clean save-progress load-progress

all: test cli resources web mac

cli: build/interviewprep

build/interviewprep: $(CORE_SRC) $(CLI_SRC) $(CORE_HDR) $(CLI_HDR)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRC) $(CLI_SRC) -o $@

build/test_engine: $(CORE_SRC) tests/test_engine.cpp $(CORE_HDR)
	@mkdir -p build
	$(CXX) -std=c++17 -g -O1 -Wall -Wextra $(NO_MOVE_WARNING) -fsanitize=address,undefined \
	    $(CORE_SRC) tests/test_engine.cpp -o $@

test: build/test_engine build/interviewprep
	./build/test_engine
	python3 -I tests/test_mcp.py
	python3 -I tests/test_progress.py

build/sim_recommender: $(CORE_SRC) tests/sim_recommender.cpp $(CORE_HDR)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRC) tests/sim_recommender.cpp -o $@

sim: build/sim_recommender data/resources.json
	./build/sim_recommender

resources: data/resources.json

data/resources.json: scripts/build_resources.py data/top_interview_150.json data/curated.json $(wildcard data/problem_notes.json) \
                    $(wildcard data/topics.json data/topic_labels.json)
	python3 -I scripts/build_resources.py

# The core for the browser: a reactor module with no JavaScript glue, so the
# same seven functions in capi.h are all the page ever sees.
wasm: web/core.wasm

web/core.wasm: $(CORE_SRC) core/capi.cpp $(CORE_HDR)
	@test -x $(WASI_SDK)/bin/clang++ || { echo "The WebAssembly compiler is missing. Run scripts/get_toolchain.sh once, then try again."; exit 1; }
	$(WASI_SDK)/bin/clang++ --target=wasm32-wasip1 --sysroot=$(WASI_SDK)/share/wasi-sysroot \
	    -std=c++17 -O2 $(NO_MOVE_WARNING) -fno-exceptions -fno-rtti -flto -mexec-model=reactor \
	    -Wl,--strip-all -Wl,--gc-sections -Wl,-z,stack-size=1048576 -Wl,--max-memory=268435456 \
	    $(CORE_SRC) core/capi.cpp -o $@

web: dist/interviewprep.html

dist/interviewprep.html: web/index.html web/style.css web/app.js web/core.wasm data/resources.json scripts/build_web.py
	@mkdir -p dist
	python3 -I scripts/build_web.py

# What this Mac is missing for `make mac`, and how to get it. Builds nothing.
mac-check:
	./scripts/check_mac_build.sh

# The check goes first, so a missing tool is named before anything is built or
# rebuilt. These are steps and not prerequisites, so they always run in this order.
mac:
	./scripts/check_mac_build.sh
	@$(MAKE) -s resources
	./scripts/build_mac.sh

dmg: mac
	./scripts/build_dmg.sh

# Pulling first means the script compares against the newest copy, and that the
# push can't be turned away. REPLACE=1 says which side to keep; see the script.
save-progress:
	git pull --quiet --ff-only origin main
	python3 -I scripts/progress.py save $(if $(REPLACE),--replace)
	git push --quiet origin HEAD:main

load-progress:
	git pull --quiet --ff-only origin main
	python3 -I scripts/progress.py load $(if $(REPLACE),--replace)

clean:
	rm -rf build dist mac/.build web/core.wasm
