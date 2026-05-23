CC = gcc
CFLAGS = -Wall
EXEC = jeu.exe
SRC = main.c plateau.c menu.c logique.c score.c

all: $(EXEC)

$(EXEC): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(EXEC)

clean:
	del $(EXEC)