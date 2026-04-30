# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/27 13:17:51 by joao-vri          #+#    #+#              #
#    Updated: 2025/11/11 11:31:56 by joao-vri         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
CC = cc
CFLAGS = -Wall -Wextra -Werror -fsanitize=thread -pthread -g
LDFLAGS = -pthread

SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include
INCLUDE = -I$(INC_DIR)

SRCS = $(SRC_DIR)/actions.c $(SRC_DIR)/actions_2.c $(SRC_DIR)/algorithm.c \
	$(SRC_DIR)/aux_1.c $(SRC_DIR)/aux_2.c $(SRC_DIR)/cleanup.c \
	$(SRC_DIR)/init.c $(SRC_DIR)/input_validator.c $(SRC_DIR)/main.c \
	$(SRC_DIR)/monitor.c $(SRC_DIR)/parse.c $(SRC_DIR)/status.c

OBJS = $(OBJ_DIR)/actions.o $(OBJ_DIR)/actions_2.o $(OBJ_DIR)/algorithm.o \
	$(OBJ_DIR)/aux_1.o $(OBJ_DIR)/aux_2.o $(OBJ_DIR)/cleanup.o \
	$(OBJ_DIR)/init.o $(OBJ_DIR)/input_validator.o $(OBJ_DIR)/main.o \
	$(OBJ_DIR)/monitor.o $(OBJ_DIR)/parse.o $(OBJ_DIR)/status.o

all: $(NAME)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re