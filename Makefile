NAME        := so_long

CC          := gcc
CFLAGS      := -Wall -Wextra -Werror -g -O3

SRC_DIR     := src
INCLUDE_DIR := include
BUILD_DIR   := build
OBJ_DIR     := $(BUILD_DIR)/obj

MLX_DIR     := lib/minilibx-linux
LIBFT_DIR   := lib/libft
GNL_DIR     := lib/get_next_line

INCLUDES    := -I$(INCLUDE_DIR) -I$(MLX_DIR) -I$(LIBFT_DIR) -I$(GNL_DIR)
LIBS        := -L$(MLX_DIR) -lmlx -L$(LIBFT_DIR) -lft -lXext -lX11 -lm

SRC_FILES   := $(shell find $(SRC_DIR) -type f -name '*.c' | sort)
OBJ_FILES   := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))

GNL_FILES   := $(addprefix $(GNL_DIR)/, get_next_line.c get_next_line_utils.c)
GNL_OBJS    := $(patsubst $(GNL_DIR)/%.c,$(OBJ_DIR)/gnl_%.o,$(GNL_FILES))

HEADERS     := $(INCLUDE_DIR)/so_long.h

BOLD        := \033[1m
DIM         := \033[2m
BLUE        := \033[38;5;39m
GREEN       := \033[38;5;82m
RESET       := \033[0m

define log
	@printf "$(BOLD)%-8s$(RESET) %s\n" "$(1)" "$(2)"
endef

define log_clean
	@printf "$(DIM)%-8s$(RESET) %s\n" "$(1)" "$(2)"
endef

all: $(NAME)

$(NAME): libs $(OBJ_FILES) $(GNL_OBJS)
	$(call log,LD,$@)
	@$(CC) $(CFLAGS) $(OBJ_FILES) $(GNL_OBJS) $(LIBS) -o $@
	@printf "$(GREEN)Ready -> $(NAME)$(RESET)\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(call log,CC,$<)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/gnl_%.o: $(GNL_DIR)/%.c
	@mkdir -p $(dir $@)
	$(call log,CC,$<)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

libs:
	$(call log,LIB,libft)
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory
	$(call log,LIB,mlx)
	@$(MAKE) -C $(MLX_DIR) --no-print-directory || true

clean:
	$(call log_clean,CLEAN,$(BUILD_DIR))
	@rm -rf $(BUILD_DIR)
	$(call log_clean,CLEAN,libft)
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	$(call log_clean,CLEAN,mlx)
	@$(MAKE) -C $(MLX_DIR) clean --no-print-directory || true

fclean: clean
	$(call log_clean,RM,$(NAME))
	@rm -f $(NAME)
	$(call log_clean,CLEAN,libft binaries)
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory

re: fclean all

help:
	@printf "$(BOLD)Available targets$(RESET)\n"
	@printf "  %-10s %s\n" "all" "Compile $(NAME)"
	@printf "  %-10s %s\n" "clean" "Remove objects in $(BUILD_DIR)"
	@printf "  %-10s %s\n" "fclean" "Full clean including $(NAME)"
	@printf "  %-10s %s\n" "re" "Rebuild from scratch"
	@printf "  %-10s %s\n" "help" "Show this message"

.PHONY: all clean fclean re libs help
