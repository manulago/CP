CC=gcc
CFLAGS=-Wall -pthread -g
LIBS=
OBJS=test_rec_mutex.o rec_mutex.o

PROGS=test_rec_mutex

all: $(PROGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

test_rec_mutex: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBS)

clean:
	rm -f $(PROGS) *.o *~
