# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/16 14:02:18 by cabarrou          #+#    #+#              #
#    Updated: 2025/06/16 21:11:44 by awarlamo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc

CFLAGS = -Wall -Wextra -Werror -g
LDFLAGS = -lreadline -lncurses

SRC =	./parsing/tokenization.c				\
		./parsing/token_mini_utils.c			\
		./parsing/token_big_utils.c				\
		./parsing/init_lists.c 					\
		./parsing/mini_utils.c 					\
		./parsing/ft_calloc.c 					\
		./parsing/parsing.c						\
		./parsing/expand.c						\
		./parsing/syntax.c						\
 		main.c					 				\
		./parsing/free.c 						\
		./parsing/init.c 						\
		./parsing/ft_echo.c						\
		./parsing/env.c							\
		./parsing/pwd.c							\
		./parsing/lst_utile.c					\
		./parsing/change_d.c					\
		./parsing/itoa.c						\
		./parsing/ft_split.c					\
		./parsing/free_parsing.c 				\
		./parsing/basic_utils.c					\
		./parsing/addbacks.c					\
		./parsing/export.c						\
		./parsing/unset.c						\
		./parsing/get_value_key.c				\
		./exec/exec.c							\
		./exec/utils.c							\
		./exec/utils_sec.c						\
		./exec/open_utils.c						\
		./exec/heredoc_utils.c					\
		./exec/open_file.c						\
		./exec/heredoc_handle.c					\
		./exec/cmd_utils.c						\
		./exec/built_in_cmd_exec.c				\
		./exec/utils_three.c					\
		./exec/signal_and_exit.c				\
		./exec/utils_four.c						\
		./exec/cmd_utils_2.c					\
		./parsing/heredoc_parsing.c				\


OFILES = $(SRC:.c=.o)

NAME = minishell

all : $(NAME)

$(NAME) : $(OFILES)
		$(CC) $(CFLAGS) -o $(NAME) $(OFILES) $(LDFLAGS)

clean :
		rm -f $(OFILES)

fclean : clean
		rm -f $(NAME)

re : fclean all
