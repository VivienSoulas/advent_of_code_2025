NAME = code

ARGS ?=

SOURCES = main.c
GNL_SOURCES = get_next_line.c get_next_line_utils.c

SRC_DIR = sources
OBJ_DIR = objects
GNL_DIR = get_next_line
HEADERS = includes

SRCS = $(addprefix $(SRC_DIR)/, $(SOURCES)) $(addprefix $(GNL_DIR)/, $(GNL_SOURCES))

OBJS = $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRCS))

# LIBFT library
LIBFT = ./libft
LIBFT_LIB = $(LIBFT)/libft.a

CC = cc
CFLAGS = -Werror -Wall -Wextra -I$(HEADERS) -I$(LIBFT) -I$(GNL_DIR)

# ANSI color codes
BLACK = \033[38;2;0;0;0m
RED = \033[38;2;255;0;0m
GREEN = \033[38;2;0;128;0m
YELLOW = \033[38;2;255;255;0m
BLUE = \033[38;2;0;0;255m
LIME = \033[38;2;0;255;0m
RESET = \033[0m

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@


.PHONY: all clean fclean re val

all: $(LIBFT_LIB) $(NAME)

$(NAME): $(OBJS) $(LIBFT_LIB)
	@$(CC) $(OBJS) -L$(LIBFT) -lft -o $(NAME)
	@printf "$(LIME)==========================\nSUCCESS : Program compiled\n==========================\n$(RESET)\n"

$(LIBFT_LIB):
	@$(MAKE) -C $(LIBFT)
	@printf "$(BLUE)libft: libft.a created$(RESET)\n"

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT) clean
	@printf "$(RED)/!\\ Objects files removed /!\\ $(RESET)\n"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT) fclean
	@printf "$(RED)/!\\ Executable removed /!\\ $(RESET)\n"

re: fclean all

val: $(NAME)
	valgrind --leak-check=full ./$(NAME) $(ARGS)
