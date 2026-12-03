# ============================================================
# Configuration
# ============================================================

CMAKE       ?= cmake
GENERATOR   ?= Unix Makefiles
BUILD_DIR   ?= build
BUILD_TYPE  ?= Debug
TARGET      ?= NovaUIExample
JOBS        ?= $(shell nproc 2>/dev/null || echo 2)

APP         := $(BUILD_DIR)/$(TARGET)

.DEFAULT_GOAL := all

.PHONY: all help configure build run hot-run monitor \
        test compiledb clean rebuild rerun

# ============================================================
# Default
# ============================================================

all: build

# ============================================================
# Configure
# ============================================================

configure:
	$(CMAKE) -S . -B $(BUILD_DIR) \
		-G "$(GENERATOR)" \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE)

	@ln -sfn "$(abspath $(BUILD_DIR)/compile_commands.json)" \
		compile_commands.json

# ============================================================
# Build
# ============================================================

build: configure
	$(CMAKE) --build $(BUILD_DIR) --parallel $(JOBS)

# ============================================================
# Run
# ============================================================

run: build
	@echo "Starting NovaUI..."
	@./$(APP)

# ============================================================
# Hot Run
# ============================================================

hot-run: build
	@command -v inotifywait >/dev/null || \
		(echo "Error: inotify-tools is required."; exit 1)

	@echo "Starting NovaUI hot-run..."
	@APP_PID=; \
	cleanup() { \
		if [ -n "$$APP_PID" ]; then \
			kill $$APP_PID 2>/dev/null || true; \
			wait $$APP_PID 2>/dev/null || true; \
			APP_PID=; \
		fi; \
	}; \
	trap 'cleanup; exit 0' INT TERM; \
	while true; do \
		./$(APP) & \
		APP_PID=$$!; \
		echo "NovaUI started (PID: $$APP_PID)"; \
		inotifywait -q -r -e close_write,create,delete,move \
			--exclude '(^|/)(build|\.git)(/|$$)' .; \
		STATUS=$$?; \
		cleanup; \
		if [ $$STATUS -ne 0 ]; then \
			exit $$STATUS; \
		fi; \
		echo "Change detected. Rebuilding..."; \
		while ! $(CMAKE) --build $(BUILD_DIR) --parallel $(JOBS); do \
			echo "Build failed. Waiting for another change..."; \
			inotifywait -q -r -e close_write,create,delete,move \
				--exclude '(^|/)(build|\.git)(/|$$)' . || exit 1; \
		done; \
		echo "Build successful. Restarting NovaUI..."; \
	done


# ============================================================
# Monitor
# ============================================================

monitor: build
	@echo "Starting NovaUI..."
	@./$(APP) & \
	APP_PID=$$!; \
	echo "NovaUI started (PID: $$APP_PID)"; \
	echo ""; \
	echo "=============================================================="; \
	echo "                       NovaUI Monitor"; \
	echo "=============================================================="; \
	echo ""; \
	printf "%-8s %-8s %-8s %-12s %-14s %-14s %-12s\n" \
		"PID" "CPU" "MEM" "RAM(KB)" "RAM(MB)" "VSZ(MB)" "UPTIME"; \
	echo "--------------------------------------------------------------------------"; \
	trap 'kill $$APP_PID 2>/dev/null || true; wait $$APP_PID 2>/dev/null || true; exit 0' INT TERM; \
	while kill -0 $$APP_PID 2>/dev/null; do \
		ps -p $$APP_PID -o pid=,pcpu=,pmem=,rss=,vsz=,etime= | \
		awk '{printf "%-8s %-8s %-8s %-12s %-14.2f %-14.2f %-12s\n", \
			$$1, $$2"%", $$3"%", $$4, $$4/1024, $$5/1024, $$6}'; \
		sleep 1; \
	done; \
	wait $$APP_PID 2>/dev/null || true; \
	echo ""; \
	echo "NovaUI stopped."


# ============================================================
# Tests
# ============================================================

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

# ============================================================
# Compile Commands
# ============================================================

compiledb: configure
	@echo "compile_commands.json regenerated."

# ============================================================
# Clean
# ============================================================

clean:
	rm -rf $(BUILD_DIR) compile_commands.json

# ============================================================
# Rebuild
# ============================================================

rebuild:
	$(MAKE) clean
	$(MAKE) build

rerun:
	$(MAKE) clean
	$(MAKE) run

cloc:
	cloc . --exclude-dir=.git,build,third_party --exclude-lang=Markdown,Text,HTML

# ============================================================
# Help
# ============================================================

help:
	@echo ""
	@echo "NovaUI Makefile"
	@echo "=============================================="
	@echo "  make                  Build"
	@echo "  make configure        Configure CMake"
	@echo "  make build            Build project"
	@echo "  make run              Build and run"
	@echo "  make hot-run          Run with auto-rebuild"
	@echo "  make monitor          Monitor CPU and RAM"
	@echo "  make test             Run tests"
	@echo "  make compiledb        Generate compile_commands.json"
	@echo "  make clean            Remove build files"
	@echo "  make rebuild          Clean and rebuild"
	@echo "  make rerun            Clean, rebuild and run"
	@echo ""
	@echo "Configuration:"
	@echo "  BUILD_TYPE=$(BUILD_TYPE)"
	@echo "  TARGET=$(TARGET)"
	@echo "  JOBS=$(JOBS)"
	@echo "  BUILD_DIR=$(BUILD_DIR)"
	@echo ""
