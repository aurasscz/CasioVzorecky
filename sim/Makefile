# Simulator a testy pro PC (nepotrebuji fxSDK)
#   make test   - test resice na vsech vzorcich
#   make sim    - simulator displeje (viz sim.c)

CC ?= gcc
CFLAGS = -O2 -Wall -Wextra -I.
CORE = ../src/formulas.c ../src/solver.c ../src/units.c ../src/numfmt.c

all: test sim

test_solver: ../test/test_solver.c $(CORE)
	$(CC) $(CFLAGS) -o $@ $^ -lm

test: test_solver
	./test_solver

sim: sim.c ../src/main.c $(CORE)
	$(CC) $(CFLAGS) -Dmain=addin_main -c ../src/main.c -o main_sim.o
	$(CC) $(CFLAGS) -o $@ sim.c main_sim.o $(CORE) -lm
	rm -f main_sim.o

clean:
	rm -f test_solver sim *.pbm

.PHONY: all test clean
