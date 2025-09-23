CC = gcc
CFLAGS = -std=c11 -g -pg -Wall -Wextra -Wvla -O0
LDFLAGS = 

# define sets of header source files and object files
SRC = main.c csv.c address.c dict.c search.c helper.c ptdict.c
OBJS = $(SRC:.c=.o)

EXE = dict2

$(EXE): $(OBJS) 
	$(CC) $(CFLAGS) -o $(EXE) $(OBJS) $(LDLIBS)

clean:
	rm -f $(OBJS) $(EXE)
