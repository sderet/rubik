# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sderet <sderet@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2017/12/13 15:33:21 by sderet            #+#    #+#              #
#    Updated: 2022/02/24 14:41:21 by sderet           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = rubik

SRC = main.c cube_getset.c cube_turn.c get_turn_direction.c \
	phase1.c phase2.c phase3.c phase4.c phase5.c phase6.c phase7.c \
	f2l.c
SRCS_FOLDER = src/

HEAD_FILES = rubik.h
HEAD_FOLDER = head/
HEAD = $(addprefix $(HEAD_FOLDER),$(HEAD_FILES))

LIBFT_FOLDER = libft/

LIBS = -L./libft -lft

OBJ_FILES = $(SRC:%.c=%.o)
OBJ_FOLDER = obj/
OBJ = $(addprefix $(OBJ_FOLDER),$(OBJ_FILES))

CC = clang
CFLAGS = -Wall -Wextra -Werror -g

all:
	@$(MAKE) $@ -C $(LIBFT_FOLDER)
	@mkdir -p obj
	@$(MAKE) $(NAME)

debug: CFLAGS += -g

debug: all

$(NAME): ./libft/libft.a $(OBJ)
	@$(CC) -o $(NAME) $(OBJ) $(CFLAGS) $(LIBS)
	@echo "Successfully compiled $(NAME)"

$(OBJ_FOLDER)%.o: $(SRCS_FOLDER)%.c $(HEAD)
	@$(CC) $(CFLAGS) -o $@ -c $<
	@echo "Successfully compiled object for $<"

clean:
	@$(MAKE) $@ -C $(LIBFT_FOLDER)
	@rm -rf $(OBJ_FOLDER)
	@echo "$(NAME) clean successful"
	
fclean: clean
	@$(MAKE) $@ -C $(LIBFT_FOLDER)
	@rm -rf $(NAME)
	@echo "$(NAME) fclean successful"

re: fclean all