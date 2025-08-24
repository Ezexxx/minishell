/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:03:37 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 20:40:46 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include "libft/libft.h"
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <errno.h>
# include <fcntl.h>
# include <signal.h>
# include <stdbool.h>
# include <limits.h>
# include <dirent.h>
# define ERROR -1
# define MAX_LONG 9223372036854775807
# define ABS_MIN_LONG 9223372036854775808UL

typedef enum e_token
{
	DEFAULT,
	WORD,
	PIPE,
	IN_R,
	OUT_R,
	HERE_DOC,
	APPEND,
	T_EOF
}	t_token;

typedef struct s_list	t_list;

struct s_list
{
	void	*content;
	t_list	*next;
};

typedef struct s_tokens
{
	char		*value;
	t_token		type;
}	t_tokens;

typedef struct s_cmd
{
	t_token	type;
	t_list	*words;
	t_list	*redir;
}	t_cmd;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_var
{
	size_t	len;
	size_t	idx;
}	t_var;

int			is_space(char c);
int			save_fd(int fd, int flag);
int			is_operator(char c);
int			lexer(char *s, t_list **tokens);
int			command(t_list **tokens, t_list **cmd);
int			is_redirection(t_token token);
int			*get_exit_status(void);
int			get_abs(int x);
int			save_io_fds(int *io_fds);
int			restore_io_fds(int *io_fds);
int			handle_failure(char *s, int exit_status);
int			handle_redirections(t_list *cmd);
int			create_new_pipe(int *pipedes);
int			*get_fds(void);
int			check_is_builtin(t_list *cmd, int *flag);
int			check_redir_type(t_token type, char *value);
int			is_quote(char c, char m);
int			check_existance(t_env *new, t_env **list, int flag);
int			check_space(char *s);
int			save_exit_status(int fd, int flag);
long		my_atoi(char *s, int *flag);
char		**convert_to_arr(void);
char		*handle_here_doc(char *delimiter);
char		**get_heredoc_line(char *r, int flag);
char		**split_and_check(char **arr, char *mask, t_token type);
char		*get_var_name(char *s);
char		*my_getenv(char *key);
char		**do_expand(char *s, int flag, t_token type);
char		*handle_here_doc_fail(char *s, int exit_status);
char		**get_args(t_list *cmd, int flag);
char		*remove_here_doc_qoutes(char *s);
char		*remove_qoutes(char *s, char *mask);
char		*join_strs(char const *s1, char const *s2);
char		**my_split(char *s, char *sep, char *mask);
char		*my_strdup(const char *s);
void		skip_quoted_str(char *s, char *mask, size_t *i, size_t *flag);
void		set_bit(char **res, char *s, char *mask, int bit);
void		join_it(char *token, t_env **list, int i);
void		create_child(t_list *cmd, char **env, int *pipedes);
void		set_exit_status(int value);
void		free_and_exit(char *s, int exit_status);
void		free_node(t_env *new);
void		track_egal_no_val(t_list *cmd, t_env **list);
void		ft_lstadd_back(t_list **lst, t_list *new);
void		free_garbage(void);
void		handle_exit_status(char *s, int exit_status);
void		free_and_exit(char *s, int exit_status);
void		show_err(t_token t);
void		sig_handler(int sig);
void		here_doc_handler(int sig);
void		my_lstadd_back(t_env **lst, t_env *new);
void		free_env(void);
void		close_fds(void);
void		do_execute(char **args, char **env);
void		create_my_env(char **env);
void		wait_child(pid_t pid);
void		exec_built_in(int args_flag, t_list *cmd, int do_fork, int flag);
void		execute_simple_cmd(char **env, t_list *cmd);
void		delete_env_var(t_env **list, t_env *new);
void		ft_export(t_list *words, t_env **list);
void		print_exported(t_env **list);
void		ft_echo(t_list *words);
void		ft_cd(t_list *words, t_env **list);
void		ft_env(t_env **list);
void		ft_exit(t_list *words, int flag);
void		ft_pwd(void);
void		ft_unset(t_list *words, t_env **list);
void		print_error(char *s, int exit_status);
void		get_signal_msg(int signal);
void		delete_first_node(t_env *lst, t_env **list);
void		*save_old_handler(int flag, void *old_handler, int signal);
t_env		*my_lstnew(char *key, char *value);
t_env		**get_env_ptr(void);
t_env		*ft_getenv(char *key);
t_list		*ft_lstnew(void *content);
t_list		*get_builtin_args(t_list *cmd, int flag);
t_list		**get_args_ptr(void);
t_list		**get_garbage_ptr(void);
size_t		ft_lstsize(t_list *lst);
size_t		my_lstsize(t_env *lst);
t_tokens	*add_new_token(t_token type, char *value, t_list **tokens);

#endif
