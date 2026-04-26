CC=gcc
CFLAGS=-Wall -pthread -g
LIBS=
OBJS=test_prio_mutex.o prio_mutex.o

PROGS=test_prio_mutex

all: $(PROGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

test_prio_mutex: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBS)

clean:
	rm -f $(PROGS) *.o *~
