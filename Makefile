NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I. -Ilibft -Ift_dprintf -Iget_next_line

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

PF_DIR		= ft_dprintf
PF_LIB		= $(PF_DIR)/ft_dprintf.a

GNL_DIR		= get_next_line
GNL_LIB		= $(GNL_DIR)/get_next_line.a

SRCS		= push_swap.c \
			  operations/call_op.c \
			  operations/push.c \
			  operations/r_rotate.c \
			  operations/rotate.c \
			  operations/swap.c \
			  algorithm/adaptive.c \
			  algorithm/benchmark.c \
			  algorithm/complex.c \
			  algorithm/complex_helper.c \
			  algorithm/disorder_metric.c \
			  algorithm/medium.c \
			  algorithm/simple.c \
			  utility/call_strategy.c \
			  utility/check_valid_lst.c \
			  utility/check_valid_strategy.c \
			  utility/create_stack.c \
			  utility/del.c \
			  utility/handle_error.c \
			  utility/parse_input.c \
			  utility/print_ops.c

BONUS_SRCS	= bonus/checker_bonus.c \
			  operations/call_op.c \
			  operations/push.c \
			  operations/r_rotate.c \
			  operations/rotate.c \
			  operations/swap.c \
			  utility/check_valid_lst.c \
			  utility/create_stack.c \
			  utility/del.c \
			  utility/handle_error.c \
			  utility/parse_input.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(PF_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(PF_LIB) $(LIBFT) -o $(NAME)

bonus: $(NAME) $(BONUS_NAME)

$(BONUS_NAME): $(LIBFT) $(PF_LIB) $(GNL_LIB) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(PF_LIB) $(GNL_LIB) $(LIBFT) -o $(BONUS_NAME)

bonus/checker_bonus.o: bonus/checker_bonus.h $(GNL_DIR)/get_next_line.h

$(LIBFT): FORCE
	$(MAKE) -C $(LIBFT_DIR)

$(PF_LIB): FORCE
	$(MAKE) -C $(PF_DIR)

$(GNL_LIB): FORCE
	$(MAKE) -C $(GNL_DIR)

FORCE:

%.o: %.c push_swap.h $(PF_DIR)/ft_dprintf.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(PF_DIR) clean
	$(MAKE) -C $(GNL_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(PF_DIR) fclean
	$(MAKE) -C $(GNL_DIR) fclean
	find . -path ./.git -prune -o -type f \
		\( -name '*.o' -o -name '*.a' \) -exec rm -f {} +

re: fclean all

.PHONY: all bonus clean fclean re FORCE
