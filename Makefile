BUILD_DIR := build
BIN := $(BUILD_DIR)/farmacia
BIN_GUI := $(BUILD_DIR)/farmacia_gui

.PHONY: all roda roda-gui verifica limpa

all:
	cmake -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)

roda: all
	./$(BIN)

roda-gui: all
	./$(BIN_GUI)

verifica: all
	@ultimo=$$(./$(BIN) | tail -n 1 | tr -d '\r'); \
	echo "Ultima linha obtida: $$ultimo"; \
	test "$$ultimo" = "vivos=0"

limpa:
	rm -rf $(BUILD_DIR)