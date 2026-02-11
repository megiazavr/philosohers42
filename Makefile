NAME := philo
DESCRIPTION := Philosophers with threads and mutexes
CC := cc
CFLAGS = -Wall -Wextra -Werror

R = "\033[31m"
G = "\033[32m"
B = "\033[34m"
X = "\033[0m"

SRC := philos.c \
	helpers.c \
	time.c \
	actions.c \
	schedule.c \

OBJ := $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(CFLAGS) -o $(NAME)
	@echo $(G)☼.☼ Philo compiled successfully! $(X)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)
	@echo $(R)Removed $(X)

fclean: clean
	@rm -f $(NAME)
	@echo $(B)Cleaned $(X)

re: fclean all 

.PHONY: all clean fclean re 