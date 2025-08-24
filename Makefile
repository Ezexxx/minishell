NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -g
RM = rm -f
SRC = 	main.c execution/utils/list_funcs.c execution/utils/split.c \
		execution/utils/helper.c parsing/lexer.c parsing/parser.c \
 		execution/utils/utils.c execution/garbage_collector/garbage_collector.c \
		execution/redirections/redir_funcs.c execution/redirections/here_doc.c \
 		execution/cmd_exec/args_funcs.c execution/cmd_exec/exit_status.c \
		execution/cmd_exec/execution.c execution/cmd_exec/failure_handlers.c \
		execution/cmd_exec/fd_funcs.c execution/cmd_exec/pipe.c \
		execution/env/env.c execution/env/free_env.c \
		execution/utils/split_utils.c execution/signals/signal_handlers.c \
  		execution/expand/expand.c execution/expand/expand_utils.c \
		execution/expand/wildcard.c \
		execution/built-in/cd/cd.c execution/built-in/echo/echo.c \
		execution/built-in/env/env.c execution/built-in/exit/exit.c \
		execution/built-in/export/export.c execution/built-in/export/export_utils.c \
		execution/built-in/pwd/pwd.c \
		execution/built-in/unset/unset.c execution/built-in/built-in.c

OBJ = $(SRC:%.c=%.o)
LIBFT = libft/libft.a

all: $(NAME)

val: $(NAME)
	valgrind -q --track-fds=yes ./$(NAME)

$(NAME): $(OBJ)
	make -C libft
	$(CC) -o $@ $^ $(LIBFT) -lreadline

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	make -C libft $@
	$(RM) $(OBJ)

fclean: clean
	make -C libft $@
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
