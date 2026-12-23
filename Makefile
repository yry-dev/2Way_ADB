# Build and flash the 2Way ADB firmware with arduino-cli.
# Run "make setup" once on each machine, then "make build".
#
# arduino-cli.yaml sets the user folder to .arduino/ in this repo, so setup
# does not change the libraries of other Arduino projects on the machine.
# Setup installs "Pico PIO USB" with no dependencies. The build then uses
# the Adafruit TinyUSB copy that the core includes.

CONFIG_FILE = arduino-cli.yaml
CORE = rp2040:rp2040@5.7.0
FQBN = rp2040:rp2040:seeed_xiao_rp2350:usbstack=tinyusb,freq=120,dbgport=Serial1
SKETCH = firmware/twoway-adb
LIBRARIES = firmware/libraries
DIST = dist
PORT =

.PHONY: help setup build upload clean

help:
	@echo "Targets:"
	@echo "  make setup              Install the arduino-pico core and the libraries."
	@echo "  make build              Compile the firmware into $(DIST)/."
	@echo "  make upload PORT=<port> Build, then flash the XIAO RP2350 on <port>."
	@echo "  make clean              Remove $(DIST)/."
	@echo ""
	@echo "To find the port, run: arduino-cli board list"

setup:
	arduino-cli core update-index --config-file $(CONFIG_FILE)
	arduino-cli core install $(CORE) --config-file $(CONFIG_FILE)
	arduino-cli lib install --no-deps "Pico PIO USB@0.7.3" --config-file $(CONFIG_FILE)

build:
	mkdir -p $(DIST)
	arduino-cli compile \
		--config-file $(CONFIG_FILE) \
		--fqbn $(FQBN) \
		--libraries $(LIBRARIES) \
		--output-dir $(DIST) \
		--warnings all \
		$(SKETCH)

upload: build
	@if [ -z "$(PORT)" ]; then \
		echo "Error: set PORT, for example: make upload PORT=/dev/ttyACM0"; \
		echo "To find the port, run: arduino-cli board list"; \
		exit 1; \
	fi
	arduino-cli upload \
		--config-file $(CONFIG_FILE) \
		--fqbn $(FQBN) \
		--port "$(PORT)" \
		--input-dir $(DIST) \
		$(SKETCH)

clean:
	rm -rf $(DIST)
