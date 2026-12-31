all: build/unari.wasm docs/unari.wasm docs/try/index.html docs/index.html
build/unari.wasm: $(wildcard src/*)
	mkdir -p build && clang --target=wasm32 -O2 -std=gnu11 -Wall -Wextra -Wno-unused-parameter -fno-builtin -nostdlib -ffreestanding -ffp-contract=off -Isrc -Wl,--no-entry -Wl,-z,stack-size=32768 -o $@ src/unari.c
docs/unari.wasm: build/unari.wasm
	cp build/unari.wasm docs/unari.wasm
docs/try/index.html: build/unari.wasm web/page.html web/shell.js web/mk.py web/tm.woff
	python3 web/mk.py
docs/index.html: $(wildcard web/pages/*) tools/pages.py
	python3 tools/pages.py
test: build/unari.wasm
	node tests/test.mjs
