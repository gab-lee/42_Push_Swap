NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I. -Ilibft

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

BONUS		= checker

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

OBJS		= $(SRCS:.c=.o)

BONUS_SRCS	= checker_bonus.c

BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

SHARED_OBJS	= $(filter-out push_swap.o, $(OBJS))

all: $(NAME) $(BONUS)

bonus: $(NAME) $(BONUS)

$(NAME): $(LIBFT) $(OBJS) 
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(BONUS): $(LIBFT) $(SHARED_OBJS) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(SHARED_OBJS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c push_swap.h checker_bonus.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re
