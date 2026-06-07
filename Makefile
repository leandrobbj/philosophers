# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/18 19:46:58 by lbraga            #+#    #+#              #
#    Updated: 2026/06/07 01:39:54 by lbraga           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	=	philo
HEADER	=	src/philo.h
CC		=	cc
CFLAGS	=	-Wall -Wextra -Werror -I.
LDFLAGS	=	-pthread
RM		=	rm -rf
OBJDIR	=	obj
OBJ		=	$(SRC:src/%.c=$(OBJDIR)/%.o)

SRC		=	src/0_main.c src/1_parse.c src/2_simulation.c src/3_actions.c \
			src/4_exit.c src/5_utils.c 

all: $(NAME)
$(NAME): $(OBJDIR) $(OBJ) 
	@$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(NAME)
	@echo "$(NAME) compiled"

$(OBJDIR):
	@mkdir -p $(OBJDIR)
	
$(OBJDIR)/%.o: src/%.c $(HEADER)
	@echo "Compiling $<"
	@$(CC) $(CFLAGS) -c -o $@ $<

clean:
	@$(RM) $(OBJ) $(OBJDIR)
	@echo "$(NAME) objects removed"

fclean:
	@$(RM) $(OBJ) $(OBJDIR) $(NAME)
	@echo "$(NAME) objects removed"
	@echo "$(NAME) removed"

re: fclean all

.PHONY: all clean fclean re