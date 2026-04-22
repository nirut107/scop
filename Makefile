NAME        = scop
CC          = clang++
# CFLAGS      = -Wall -Wextra -Werror
CFLAGS =

# สำหรับ Linux ต้องใช้ Flags เหล่านี้
LDFLAGS     = -lglfw -lGLEW -lGL -lm

SRC         = main.cpp parser.cpp matrix.cpp
OBJ         = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re