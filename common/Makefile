CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
COMMON = common/graph.c

all: airports transport social disciplines

airports: $(COMMON) airports/airports.c
	$(CC) $(CFLAGS) -o airports airports/airports.c common/graph.c

transport: $(COMMON) transport/transport.c
	$(CC) $(CFLAGS) -o transport transport/transport.c common/graph.c

social: $(COMMON) social/social.c
	$(CC) $(CFLAGS) -o social social/social.c common/graph.c

disciplines: $(COMMON) disciplines/disciplines.c
	$(CC) $(CFLAGS) -o disciplines disciplines/disciplines.c common/graph.c

clean:
	rm -f airports transport social disciplines
