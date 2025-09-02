.DEFAULT_GOAL := all
.PHONY: all clean run

SRCS := main.c listfuncs.c
# OBJS := ${SRCS:c=o}
CFALGS := -Wall -Wextra -Werror -pedantic -std=c17 -g

CC := gcc

all: main

run: all
	./main

# main: $(OBJS)
# 	${CC} $(CFALGS) -o $@ $(OBJS)

main: $(SRCS)
	${CC} $(CFALGS) $(SRCS) -o $@

# %.o: %.c
# 	${CC} $(CFALGS) -c $<

clean:
	@echo "Cleaning up..."
	rm -rvf ${OBJS} main
