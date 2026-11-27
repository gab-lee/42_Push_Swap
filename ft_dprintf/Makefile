NAME = ft_dprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror -I. -I../libft
AR = ar rcs
RM = rm -f
SRCS = ft_dprintf.c \
	handles/handle_nbr.c \
	handles/handle_s.c \
	utility/put_and_count.c \
	utility/safe_call.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(RM) $(NAME)
	$(AR) $(NAME) $(OBJS)

%.o: %.c ft_dprintf.h ../libft/libft.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
