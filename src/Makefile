CFLAGS = -std=c++20 -Wall -Wextra -Werror # -pedantic -fsanitize=address -fsanitize=undefined
LDFLAGS = -lgtest -lgtest_main -lpthread
COVARAGE_FLAFS = -Icontainers --coverage -O0 -g


all: test gcov_report

test:
	g++ $(CFLAGS) -c -g tests.cc  $(LDFLAGS) -o tests.o
	g++ $(CFLAGS) tests.o $(LDFLAGS) -o tests_executable
	valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./tests_executable
	rm -rf tests_executable tests.o

gcov_report:
	g++ $(CFLAGS) $(COVARAGE_FLAFS) -c -g tests.cc  $(LDFLAGS) -o tests.o
	g++ $(CFLAGS) $(COVARAGE_FLAFS) tests.o $(LDFLAGS) -o tests_executable
	./tests_executable
	lcov --ignore-errors mismatch --include "*/containers/*.h" --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory report
	open report/index.html
	rm -rf report *.gcno *.gcda *.info
	rm -rf tests_executable tests.o
	
clang:
	clang-format -i tests.cc containers/*.h
	clang-format -n tests.cc containers/*.h

clean:
	rm -rf *.o *.a obj report *.gcda *.gcno *.info
	rm -rf tests_executable

