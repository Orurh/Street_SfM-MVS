# ====== Config (override from CLI: make release USE_CUDA=OFF) ======
CMAKE  ?= cmake
CTEST  ?= ctest
MAKE   ?= make
NPROCS ?= $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

BUILD_DIR_RELEASE := build-release
BUILD_DIR_DEBUG   := build-debug
BUILD_DIR_ASAN    := build-asan
PREFIX            ?= /usr/local

# Project options passed to CMake
USE_CUDA          ?= ON          # ON/OFF
WITH_TESTS        ?= OFF         # ON/OFF (пока плейсхолдер)
CMAKE_EXTRA_FLAGS ?=             # сюда можно дописать свои -Dключи

# ====== Default ======
.PHONY: all
all: release

# ====== Release ======
.PHONY: release
release:
	mkdir -p $(BUILD_DIR_RELEASE)
	cd $(BUILD_DIR_RELEASE) && \
		$(CMAKE) .. \
		  -DCMAKE_BUILD_TYPE=Release \
		  -DCMAKE_INSTALL_PREFIX=$(PREFIX) \
		  -DUSE_CUDA=$(USE_CUDA) \
		  -DBUILD_TESTS=$(WITH_TESTS) \
		  $(CMAKE_EXTRA_FLAGS)
	$(MAKE) -C $(BUILD_DIR_RELEASE) -j$(NPROCS)

# ====== Debug ======
.PHONY: debug
debug:
	mkdir -p $(BUILD_DIR_DEBUG)
	cd $(BUILD_DIR_DEBUG) && \
		$(CMAKE) .. \
		  -DCMAKE_BUILD_TYPE=Debug \
		  -DCMAKE_INSTALL_PREFIX=$(PREFIX) \
		  -DUSE_CUDA=$(USE_CUDA) \
		  -DBUILD_TESTS=$(WITH_TESTS) \
		  $(CMAKE_EXTRA_FLAGS)
	$(MAKE) -C $(BUILD_DIR_DEBUG) -j$(NPROCS)

# ====== AddressSanitizer (clang/gcc) ======
.PHONY: asan
asan:
	mkdir -p $(BUILD_DIR_ASAN)
	cd $(BUILD_DIR_ASAN) && \
		$(CMAKE) .. \
		  -DCMAKE_BUILD_TYPE=RelWithDebInfo \
		  -DCMAKE_INSTALL_PREFIX=$(PREFIX) \
		  -DUSE_CUDA=$(USE_CUDA) \
		  -DBUILD_TESTS=$(WITH_TESTS) \
		  -DCMAKE_CXX_FLAGS_RELWITHDEBINFO="-O2 -g -fsanitize=address,undefined -fno-omit-frame-pointer" \
		  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined" \
		  -DCMAKE_SHARED_LINKER_FLAGS="-fsanitize=address,undefined" \
		  $(CMAKE_EXTRA_FLAGS)
	$(MAKE) -C $(BUILD_DIR_ASAN) -j$(NPROCS)

# ====== Install (from release dir) ======
.PHONY: install
install: release
	$(MAKE) -C $(BUILD_DIR_RELEASE) install

# ====== Clean ======
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR_RELEASE) $(BUILD_DIR_DEBUG) $(BUILD_DIR_ASAN)

# ====== Rebuild (Release) ======
.PHONY: rebuild
rebuild:
	rm -rf $(BUILD_DIR_RELEASE)
	$(MAKE) release

# ====== Run helper (Release): run two_view with args ======
# Usage:
#   make run APP=two_view ARGS="../data/intrinsics/cam_0.yaml img1.jpg img2.jpg out.ply"
APP  ?= two_view
ARGS ?=
.PHONY: run
run: release
	@bin_path="$(BUILD_DIR_RELEASE)/$(APP)"; \
	if [ ! -x $$bin_path ]; then \
	  echo "Binary not found: $$bin_path"; exit 1; \
	fi; \
	echo "[RUN] $$bin_path $(ARGS)"; \
	"$$bin_path" $(ARGS)

# ====== Tests (placeholder) ======
.PHONY: test
test: release
	@echo "No tests wired yet. Set WITH_TESTS=ON and add targets in CMake."
	@# Пример (когда появятся тесты):
	@# $(CTEST) --test-dir $(BUILD_DIR_RELEASE) --output-on-failure -j$(NPROCS)

# ====== Help ======
.PHONY: help
help:
	@echo "Targets:"
	@echo "  make release       - Configure & build Release (default)"
	@echo "  make debug         - Configure & build Debug"
	@echo "  make asan          - Build with Address/UB Sanitizers"
	@echo "  make install       - Install (from Release) to PREFIX=$(PREFIX)"
	@echo "  make run APP=two_view ARGS='...'"
	@echo "  make test          - Run tests (if wired in CMake)"
	@echo "  make rebuild       - Clean Release build dir and rebuild"
	@echo "  make clean         - Remove all build dirs"
	@echo ""
	@echo "Variables (override on CLI):"
	@echo "  USE_CUDA=ON|OFF, WITH_TESTS=ON|OFF, PREFIX=/usr/local"
	@echo "  CMAKE_EXTRA_FLAGS='-DFOO=BAR', APP, ARGS, NPROCS"
