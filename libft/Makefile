NAME = libft.a
PF_DIR = ft_printf
CC = cc
CFLAGS = -Wall -Wextra -Werror -I. -I$(PF_DIR)
AR = ar rcs
RM = rm -f

SRCS = ft_isalpha.c \
ft_isdigit.c \
ft_isalnum.c \
ft_isascii.c \
ft_isprint.c \
ft_strlen.c \
ft_memset.c \
ft_bzero.c \
ft_memcpy.c \
ft_memmove.c \
ft_strlcpy.c \
ft_strlcat.c \
ft_toupper.c \
ft_tolower.c \
ft_strchr.c \
ft_strrchr.c \
ft_strncmp.c \
ft_memchr.c \
ft_memcmp.c \
ft_strnstr.c \
ft_atoi.c \
ft_calloc.c \
ft_strdup.c \
ft_substr.c \
ft_strjoin.c \
ft_strtrim.c \
ft_split.c \
ft_itoa.c \
ft_strmapi.c \
ft_striteri.c \
ft_putchar_fd.c \
ft_putstr_fd.c \
ft_putendl_fd.c \
ft_putnbr_fd.c \
ft_lstnew.c \
ft_lstadd_front.c \
ft_lstsize.c \
ft_lstlast.c \
ft_lstadd_back.c \
ft_lstdelone.c \
ft_lstclear.c \
ft_lstiter.c \
ft_lstmap.c \
get_next_line.c \
get_next_line_utils.c

OBJS = $(SRCS:.c=.o)
PF_LIB = $(PF_DIR)/libftprintf.a

all: $(NAME)

bonus: $(NAME)

$(NAME): $(OBJS) $(PF_LIB)
	$(RM) $(NAME)
	$(AR) $(NAME) $(OBJS)
	mkdir -p .pf_tmp
	cd .pf_tmp && ar x ../$(PF_LIB) && $(AR) ../$(NAME) *.o
	rm -rf .pf_tmp

# always ask ft_printf's own Makefile; the archive only changes (and triggers
# a relink here) when one of its sources actually changed.
$(PF_LIB): FORCE
	@$(MAKE) -C $(PF_DIR)

FORCE:

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(PF_DIR) clean
	$(RM) $(OBJS)

fclean: clean
	$(MAKE) -C $(PF_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re FORCE
