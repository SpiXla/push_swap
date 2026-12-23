# Builds push_swap and manages object, clean, and rebuild targets.
NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iinclude

SRC_DIR = src
OBJ_DIR = obj

SRCS = \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/parse.c \
	$(SRC_DIR)/helper.c \
	$(SRC_DIR)/stack.c \
	$(SRC_DIR)/disorder.c \
	$(SRC_DIR)/operations.c \
	$(SRC_DIR)/operation_log.c \
	$(SRC_DIR)/strategy.c \
	$(SRC_DIR)/sort_simple.c \
	$(SRC_DIR)/sort_medium.c \
	$(SRC_DIR)/sort_complex.c \
	$(SRC_DIR)/sort_adaptive.c \
	$(SRC_DIR)/small_sort.c \
	$(SRC_DIR)/benchmark.c

OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c include/push_swap.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all