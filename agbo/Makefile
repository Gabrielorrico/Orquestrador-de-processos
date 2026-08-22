#Variaveis Globais (configurar o compilador)
CC = gcc #uso para guardar o compilador e não precisar ficar repetindo gcc
CFLAGS = -Wall -Wextra -g #flags são passadas para o compilador pra encontrar os erros no codigo 
#-g DEBUGAR -Wall warnings do compilador


all: processflow #aponta para o make que o objetivo principal é construir o processflow

processflow: src/main.c
	gcc src/main.c -o processflow

clean: #rm - remove -f -> force,
	rm -f src/*.o processflow
.PHONY: all clean