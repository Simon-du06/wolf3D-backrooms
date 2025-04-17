##
## EPITECH PROJECT, 2024
## makefile my hunter
## File description:
## .
##

NAME	= 	wolf3d

SRCS	=	$(wildcard ./src/*.c)
SRCS	+=	$(wildcard ./src/map_generation/*.c)
# SRCS	=	$(wildcard ./src/tests/*.c)
# SRCS	+=	$(wildcard ./src/map_generation/*.c)

OBJS	=	$(SRCS:.c=.o)

CFLAGS  =	-Wall -Wextra -Wno-unused -lcsfml-graphics -lcsfml-window \
		-lcsfml-system -lcsfml-audio -lm -I ./include -g3

$(NAME)	:	$(OBJS)
			gcc $(OBJS) $(CFLAGS) -o $(NAME)

all		:	$(NAME)

clean	:
			rm -rf $(OBJS)

fclean	:	clean
			rm -rf $(NAME)

re		:	fclean all

.PHONY	:	all clean fclean re
