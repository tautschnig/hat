CC=g++
FLAGS=-O3 -fno-exceptions -Wall -I../../../include -I../../../cursors
ALL=tree is_in dfa_create language minimize astl_copy copy_breadth copy_depth

all: $(ALL)

clean:
	rm -f $(ALL)

tree: tree.cpp
	$(CC) $(FLAGS) tree.cpp -o tree

is_in: is_in.cpp
	$(CC) $(FLAGS) is_in.cpp -o is_in

dfa_create: dfa_create.cpp
	$(CC) $(FLAGS) dfa_create.cpp -o dfa_create

language: language.cpp
	$(CC) $(FLAGS) language.cpp -o language

minimize: minimize.cpp
	$(CC) $(FLAGS) minimize.cpp -o minimize

astl_copy: astl_copy.cpp
	$(CC) $(FLAGS) astl_copy.cpp -o astl_copy

copy_breadth: copy_breadth.cpp
	$(CC) $(FLAGS) copy_breadth.cpp -o copy_breadth

copy_depth: copy_depth.cpp
	$(CC) $(FLAGS) copy_depth.cpp -o copy_depth

