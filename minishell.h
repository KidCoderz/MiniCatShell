/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 14:49:47 by awarlamo          #+#    #+#             */
/*   Updated: 2026/12/03 16:53:50 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# ifndef MALLOC_ERROR
#  define MALLOC_ERROR -1
# endif

# ifndef ERROR
#  define ERROR -2
# endif

# ifndef OPEN_ERROR
#  define OPEN_ERROR -3
# endif

# ifndef DUP_ERROR
#  define DUP_ERROR -4
# endif

# include <fcntl.h>
# include <stdio.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdarg.h>
# include <stdbool.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

extern int	g_pid;

typedef struct s_exec_utils
{
	int					fd[4];
	int					nb_of_heredoc;
	int					*heredoc_fd;
	char				**heredoc_name;
}						t_exec_utils;

typedef struct s_env
{
	char				*value;
	char				*key;
	struct s_env		*next;
}						t_env;

typedef struct s_in_outputs
{
	char				*name;
	int					mode;
	int					quotes;
	struct s_in_outputs	*next;
}						t_in_outputs;

typedef struct s_cmd
{
	char				*name;
	bool				built_in;
	struct s_cmd		*next;
}						t_cmd;

typedef struct s_chunks
{
	t_in_outputs		*input;
	t_in_outputs		*output;
	int					priority;
	t_cmd				*cmd;
	struct s_chunks		*next;
}						t_chunks;

typedef struct s_data
{
	char				**line;
	t_env				*env;
	t_chunks			*chunks;
	t_chunks			*last_chunk;
	t_chunks			*first_chunk;
	long long			last_code;
	long long			error_code;
}						t_data;

void					signal_put(t_data *data);
int						error_cmd(t_cmd *cmd, t_data *data);
int						change_d(t_cmd *first, t_env *env, t_data *data);
int						exit_check_arg(t_chunks *chunks, t_data *data);
int						multiple_close(t_exec_utils *utils);
void					free_multiple_split(char **dir, char **envp, char *cmd);
int						write_error(char *directory, t_cmd *dir, t_data *data);
int						check_exist_input(t_data *data, t_chunks *new);
int						input_deal(t_chunks *chunk, t_exec_utils *utils,
							t_data *data);
void					put_in_pipe(t_exec_utils *utils);
int						output_deal(t_chunks *chunk, t_exec_utils *utils);
void					read_in_pipe(t_exec_utils *utils);
int						get_right_output(t_in_outputs *chunk, bool output,
							t_chunks *cpy);
int						close_and_zero(int fd);
int						open_error(char *s);
char					*cherche_path(char *cmd, t_env *env, t_data *data);
int						get_cmd_f(char *cmd, char **envp, t_data *data);
char					*find_executable(char *cmd, char **directories,
							t_data *data);
char					**get_path_directories(char **envp);
char					**get_arg(t_chunks *minilist);
int						return_and_free(int return_nb, char *need_to_free);
int						lst_size_chunk(t_chunks *first);
int						heredoc_generator(t_chunks *chunk, t_exec_utils *utils);
int						calc_heredoc(t_chunks *chunk);
int						close_heredoc(t_exec_utils *utils, int ret);
int						start_exec(t_chunks *chunk, t_exec_utils *utils,
							t_data *data);
int						built_parent(int pid_initial, t_chunks *chunk,
							t_data *data, t_exec_utils *utils);
int						exec_cmd(t_data *data, t_chunks *chunk,
							t_exec_utils *utils);
int						exec_line(t_chunks *chunk, t_data *data,
							t_exec_utils *utils);
int						built_in_exec(t_chunks *lst, t_data **data,
							t_exec_utils *utils);
int						ft_isalpha(char *c);
int						ft_atoi(const char *str);
int						check_all(char *cmd, char *cp, char *path,
							t_data *data);
int						is_char(char *c);
int						signe(t_chunks *chunk);
int						is_file(char *cmd, t_data *data);
int						heredoc_open(t_in_outputs *cpy, t_exec_utils *utils,
							int i, t_data *data);
int						heredoc_maker(t_exec_utils *utils, int nb_of_heredoc);
int						check_no_path(t_data *data, int pid_initial,
							t_chunks *chunk, t_exec_utils *utils);
int						exec_loop(t_data *data, t_chunks *new,
							t_exec_utils *utils);
int						wait_sys(int nb, t_data *data);
int						write_return(t_data *data, t_cmd *cmd);
void					exit_child_signal(int signum);
int						minicat(t_data *data, t_chunks *chunk,
							t_exec_utils *utils);
void					finish_heredoc(t_exec_utils *utils, t_chunks *chunk,
							t_data *data);
int						cmd_exist(t_cmd *com, t_data *data);
void					exit_all(t_chunks *chunks, t_data *data);
void					free_exit_built(t_data *data, int nb);
int						dup_fd(t_exec_utils *utils, t_chunks *chunks);
int						open_and_check(t_chunks *chunk, t_exec_utils *utils,
							t_data *data);
char					**list_to_char(t_env *env);
void					print_cat(void);
char					*get_pwd(t_data *data);
int						pwd(t_cmd *cmd, t_data *data);
int						unset(t_env **debut, t_chunks *minilst);
int						addback_env(t_env **front, t_cmd *cmd);
void					addback_env_know(t_env **front, t_env *new);
int						export(t_env **env, t_chunks *minilst, t_data *data);
int						ft_echo(t_chunks *arg);
int						lst_size_cmd(t_cmd *cpy);
char					*get_malloc_pwd(int j, int i);
void					ft_print_env(t_env *env, int j);
int						lst_size_env(t_env *list);
int						is_heredoc(t_in_outputs *chunk, t_exec_utils *utils,
							int i, t_data *data);
void					ft_lstdelone(t_env *lst);
char					*ft_itoa(int n);
void					*ft_calloc(size_t n, size_t size);
void					ft_lstclear(t_env **lst);
char					*ft_strjoin_free(char *strs, char *sep, int p);
size_t					ft_strlen(const char *str);
void					free_env(t_env **front);
char					*ft_strjoin(char *strs, char *sep);
char					*ft_env(char **envp);
char					**ft_split(char const *s, char c);
int						ft_strncmp(const char *s1, const char *s2, size_t n);
int						ft_strcmp(char *s1, char *s2);
void					free_split(char **arr);
int						parsing(char *av, t_data *data);
void					free_return(t_data *data, int i);
void					clear_lst(t_chunks **front);
int						check_cmd(char *name);
int						init_data(char **env, t_data **data);
int						all_spaces(char *str);
int						tokenization(char *av, t_data **data);
int						new_in_out(char *av, int i, t_data *data);
int						fill_name(char *av, int i, t_data **data,
							t_in_outputs **puts);
int						guillemets(char *av, int i);
int						guillemets_tmp(char *av, int i, char **tmp,
							t_data **data);
int						new_arg(t_data **data, char **tmp);
int						init_chunk(t_data *data);
int						init_cmd(t_chunks *chunk, char *content);
t_in_outputs			*init_puts(void);
t_env					*init_env(char *key, char *value);
int						stop_char(char *av, int i);
void					addback_cmd(t_cmd **front, t_cmd *new);
void					addback_chunk(t_chunks **front, t_chunks *new);
void					addback_puts(t_in_outputs **front, t_in_outputs *new);
void					restart(char **s);
char					*cpy_malloc(char *src);
char					*join_char(char *s1, char l);
void					free_chunks(t_chunks **front);
int						nb_col(char **txt);
char					*ft_strlcpy(char *dest, const char *src, size_t size);
int						empty(char *str);
int						expand_vars(char *av, int i, t_data **data, char **tmp);
int						syntax_check(char *av, t_data *data);
int						check_char(char *l, int i);
char					*copy_name(char *av, int i, char *res, int start);
int						new_env_arg(t_data **data, char **tmp_key,
							char **tmp_value);
int						copy_env_lst(char **env, t_data **data);
int						quotes_expand(char *av, int i, t_data **data,
							char **tmp);
int						add_new(t_chunks *chunk, int in_or_out,
							t_in_outputs *new);
int						exec_init(t_data *data);
bool					check_arg_no_equal(char *name);
int						tokens(char *av, t_data **data, int i, char **tmp);
char					*get_key(char *str);
char					*get_value(char *str);
void					ft_putstr(char *str, int i);
char					*parse_heredoc(char *line, t_in_outputs *chunk,
							t_data **data);

#endif
