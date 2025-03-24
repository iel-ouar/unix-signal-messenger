NAME = client
NAME_2 = server
CC = cc 
CFLAGS = -Wall -Wextra -Werror
RM = rm -rf

CFILES_PRINTF = ./ft_printf/ft_check_type.c	\
	./ft_printf/ft_print_char.c	\
	./ft_printf/ft_print_hexa.c	\
	./ft_printf/ft_print_p.c	\
	./ft_printf/ft_print_base16_low.c	\
	./ft_printf/ft_printf.c	\
	./ft_printf/ft_print_nmbr.c	\
	./ft_printf/ft_print_str.c	\
	./ft_printf/ft_print_base16_up.c	\
	./ft_printf/ft_print_nmbr_u.c

CFILES_CLIENT = client.c
CFILES_SERVER = server.c

OBJ_PRINTF = $(CFILES_PRINTF:.c=.o)
OBJ_CLIENT = $(CFILES_CLIENT:.c=.o)
OBJ_SERVER = $(CFILES_SERVER:.c=.o)

all : $(NAME) $(NAME_2)

$(NAME) : $(OBJ_CLIENT)
	$(CC) $(CFLAGS) $(OBJ_CLIENT) -o $(NAME)

$(NAME_2) : $(OBJ_PRINTF) $(OBJ_SERVER)
	$(CC) $(CFLAGS) $(OBJ_PRINTF) $(OBJ_SERVER) -o $(NAME_2)

clean :
	$(RM) $(OBJ_CLIENT) $(OBJ_SERVER) $(OBJ_PRINTF)
fclean : clean
	$(RM) $(NAME) $(NAME_2)
re : fclean all

.SECONDARY: $(OBJ_CLIENT) $(OBJ_SERVER) $(OBJ_PRINTF)
.PHONY : clean