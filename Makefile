
CC = clang

SDKROOT = $(shell xcrun --sdk macosx --show-sdk-path)

CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -Iinclude -isysroot $(SDKROOT)
DEPFLAGS = -MMD -MP

PKG_CONFIG_PATH := /opt/homebrew/opt/sdl3_image/lib/pkgconfig:$(PKG_CONFIG_PATH)
SDL_CFLAGS = $(shell pkg-config --cflags sdl3)
SDL_LIBS = $(shell pkg-config --libs sdl3)
SDL_IMAGE_CFLAGS = $(shell pkg-config --cflags sdl3-image)
SDL_IMAGE_LIBS = $(shell pkg-config --libs sdl3-image)

SRC = src/
TEST_SRC = tests/
INCL = include/
BUILD_DIR = build

GAME_SOURCES = $(SRC)main.c \
               $(SRC)world.c \
               $(SRC)input.c \
               $(SRC)input_sdl.c \
               $(SRC)game.c \
               $(SRC)collision.c \
			   $(SRC)avatar.c \
			   $(SRC)interactable.c \
			   $(SRC)combat.c \
			   $(SRC)creature.c \
			   $(SRC)data.c \
			   $(SRC)gym.c \
			   $(SRC)items.c \
			   $(SRC)player.c \
			   $(SRC)save.c \
			   $(SRC)types.c \
			   $(SRC)zone.c \
			   $(SRC)graphics.c
			   

GAME_OBJECTS = $(GAME_SOURCES:$(SRC)%.c=$(BUILD_DIR)/%.o)

TEST_SOURCES = $(TEST_SRC)test_world.c \
               $(TEST_SRC)test_collision.c \
			   $(TEST_SRC)test_avatar.c \
			   $(TEST_SRC)test_interactable.c


TEST_OBJECTS = $(TEST_SOURCES:$(TEST_SRC)%.c=$(BUILD_DIR)/%.o)

.PHONY: all clean test

all: $(BUILD_DIR)/oathwyn

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Application compilation
$(BUILD_DIR)/main.o: $(SRC)main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(SDL_IMAGE_CFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD_DIR)/input_sdl.o: $(SRC)input_sdl.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(SDL_IMAGE_LIBS) $(DEPFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC)%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SDL_IMAGE_LIBS) $(DEPFLAGS) -c $< -o $@

# Test compilation
$(BUILD_DIR)/%.o: $(TEST_SRC)%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SDL_IMAGE_LIBS) $(DEPFLAGS) -c $< -o $@

# Application linking
$(BUILD_DIR)/oathwyn: $(GAME_OBJECTS)
	$(CC) $^ $(SDL_IMAGE_LIBS) $(SDL_LIBS) -o $@

$(BUILD_DIR)/graphics.o: $(SRC)graphics.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(SDL_IMAGE_CFLAGS) $(DEPFLAGS) -c $< -o $@

# World test
$(BUILD_DIR)/test_world: $(BUILD_DIR)/test_world.o $(BUILD_DIR)/world.o
	$(CC) $(SDL_IMAGE_LIBS) $^ -o $@

# Collision test
$(BUILD_DIR)/test_collision: $(BUILD_DIR)/test_collision.o \
                             $(BUILD_DIR)/collision.o \
                             $(BUILD_DIR)/world.o
	$(CC) $(SDL_IMAGE_LIBS) $^ -o $@

$(BUILD_DIR)/test_avatar: $(BUILD_DIR)/test_avatar.o \
                             $(BUILD_DIR)/avatar.o \
							 $(BUILD_DIR)/collision.o \
                             $(BUILD_DIR)/world.o \
							 $(BUILD_DIR)/interactable.o
	$(CC) $(SDL_IMAGE_LIBS) $^ -o $@

$(BUILD_DIR)/test_interactable: $(BUILD_DIR)/test_interactable.o \
                             $(BUILD_DIR)/interactable.o \
                             $(BUILD_DIR)/world.o
	$(CC) $(SDL_IMAGE_LIBS) $^ -o $@

# Run all tests
test: $(BUILD_DIR)/test_world $(BUILD_DIR)/test_collision $(BUILD_DIR)/test_avatar $(BUILD_DIR)/test_interactable
	./$(BUILD_DIR)/test_world
	./$(BUILD_DIR)/test_collision
	./$(BUILD_DIR)/test_avatar
	./$(BUILD_DIR)/test_interactable

clean:
	rm -rf $(BUILD_DIR)

-include $(wildcard $(BUILD_DIR)/*.d)
