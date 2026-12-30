.PHONY: all compare analyze clean

all: compare

compare:
	python tools/build_rom.py

analyze:
	python tools/analyze_rom.py baserom.gba

clean:
	rm -rf build drilldozer.gba
