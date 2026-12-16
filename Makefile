CMD = gcc
SRC = main.c util.c world.c cli.c
OBJ = $(SRC:.c=.o)
OUT = trace
WRN = -Wall -Wpedantic -Wextra

all : ${OBJ}
	${CMD} $^ ${WRN} -o ${OUT}
${OBJ} : %.o: %.c
	${CMD} ${WRN} -c $^ -o $@

clean :
	@find . -type f -name '*.o' -delete
	@rm ${OUT}
