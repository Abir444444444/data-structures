
SRC = main.c \
      file_validation.c \
      create_database.c \
      insert_last.c \
      display_database.c \
      search.c \
      save_database.c \
      update_database.c

OBJ = $(patsubst %.c,%.o,$(SRC))

HEADER = inverted_Search.h

all: $(OBJ)
	gcc $(OBJ) -o a.out

%.o: %.c $(HEADER)
	gcc -c $< -o $@

clean:
	rm -f *.o a.out

