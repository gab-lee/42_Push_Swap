NAME = libft.a
PF_DIR = ../ft_printf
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
ft_lstmap.c

PF_SRCS = $(PF_DIR)/ft_printf.c \
$(PF_DIR)/handles/handle_c.c \
$(PF_DIR)/handles/handle_d_or_i.c \
$(PF_DIR)/handles/handle_p.c \
$(PF_DIR)/handles/handle_percent.c \
$(PF_DIR)/handles/handle_s.c \
$(PF_DIR)/handles/handle_u.c \
$(PF_DIR)/handles/handle_upper_x.c \
$(PF_DIR)/handles/handle_x.c \
$(PF_DIR)/handles/get_hexadecimal.c \
$(PF_DIR)/parse/call_handle.c \
$(PF_DIR)/parse/call_mandatory.c \
$(PF_DIR)/utility/put_and_count.c \
$(PF_DIR)/utility/safe_call.c \
$(PF_DIR)/utility/ft_strcat_char.c \
$(PF_DIR)/utility/str_shrink.c

OBJS = $(SRCS:.c=.o) $(PF_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
