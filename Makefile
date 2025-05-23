##
## EPITECH PROJECT, 2024
## makefile my hunter
## File description:
## .
##

NAME	= 	wolf3d

SRCS	=	$(wildcard ./src/*.c)
SRCS	+=	$(wildcard ./src/map_generation/*.c)
SRCS	+=	$(wildcard ./src/initialisation/*.c)
SRCS	+=	$(wildcard ./src/display/*.c)
SRCS	+=	$(wildcard ./src/scenario/*.c)
SRCS	+=	$(wildcard ./src/utils/*.c)
SRCS	+=	$(wildcard ./src/user_interactions/*.c)
SRCS	+=	$(wildcard ./src/my_malloc/*.c)
SRCS	+=	$(wildcard ./src/destroy/*.c)
SRCS	+=	$(wildcard ./src/sound/*.c)
SRCS	+=	$(wildcard ./src/screen_msg/*.c)
SRCS	+=  $(wildcard ./src/save_sys/*.c)
SRCS	+=	$(wildcard ./src/narrative_sys/*.c)
SRCS	+=	$(wildcard ./src/inv_manager/*.c)
SRCS	+=	$(wildcard ./src/display/rendering/*.c)
SRCS	+=	$(wildcard ./src/weapons/*.c)
SRCS	+=	$(wildcard ./src/enemies/*.c)
# SRCS	=	$(wildcard ./src/tests/*.c)
# SRCS	+=	$(wildcard ./src/map_generation/*.c)

OBJS	=	$(SRCS:.c=.o)

CFLAGS  =	-Wall -Wextra -Wno-unused -Wno-unused-result -lcsfml-graphics -lcsfml-window \
		-lcsfml-system -lcsfml-audio -lm -I ./include -O3

$(NAME)	:	$(OBJS)
			gcc $(OBJS) $(CFLAGS) -o $(NAME)

all		:	$(NAME)

clean	:
			rm -rf $(OBJS)

fclean	:	clean
			rm -rf $(NAME)

re		:	fclean all

val		:
			gcc $(SRCS) $(CFLAGS) -o $(NAME) -g3
			valgrind ./$(NAME)
			rm -rf $(NAME)

.PHONY	:	all clean fclean re
