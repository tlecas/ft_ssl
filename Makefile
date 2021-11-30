# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2017/01/12 21:13:30 by tlecas            #+#    #+#              #
#    Updated: 2021/11/30 15:33:40 by tlecas           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME := ft_ssl
SRC_PATH := ./src/
SRC_NAME := main.c \
			md5.c \
			sha256.c \
			base64.c \
			des.c \
			read.c \
			write.c \
			hash.c \
			print_errors.c \
			array_tools.c \
			bitwise_operations.c
SRC := $(addprefix $(SRC_PATH),$(SRC_NAME))
OBJ_PATH := ./obj/
OBJ_NAME := $(SRC_NAME:.c=.o)
OBJ := $(addprefix $(OBJ_PATH),$(OBJ_NAME))
DEP := $(OBJ:.o=.d)
CC = clang
CFLAGS ?= -Wall -Wextra -Werror
CPPFLAGS ?= -Iinclude
LDFLAGS ?= -lm

.PHONY: all, clean, fclean, re

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

-include $(DEP)

$(OBJ_PATH)%.o: $(SRC_PATH)%.c
	@mkdir -p $(OBJ_PATH)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -c $< -o $@

clean:
	rm -fv $(OBJ) $(DEP)
	@rmdir $(OBJ_PATH) 2> /dev/null || true

fclean: clean
	rm -fv $(NAME)

re: fclean all
