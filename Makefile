CC := gcc

PROJECT_NAME := rgbw_test

SRC_DIR := driverCode/src
INC_DIR := driverCode/include
BUILD_DIR := build

CFLAGS := -std=c99 -Wall -Wextra -Werror -I$(INC_DIR)

SRCS := \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/i2c_driver.c \
	$(SRC_DIR)/rgbw_driver.c

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

TARGET := $(BUILD_DIR)/$(PROJECT_NAME)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
