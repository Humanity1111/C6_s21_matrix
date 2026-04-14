CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
AR = ar
ARFLAGS = rcs
RM = rm -rf

LIB = s21_matrix.a
SRC = s21_matrix.c
OBJ = $(SRC:.c=.o)
TEST_SRC = test_matrix.c
TEST_BIN = test_runner

CHECK_CFLAGS := $(shell pkg-config --cflags check 2>/dev/null)
CHECK_LIBS := $(shell pkg-config --libs check 2>/dev/null)
ifeq ($(CHECK_LIBS),)
CHECK_LIBS = -lcheck -lm -lpthread -lrt -lsubunit
endif

.PHONY: all clean test gcov_report

all: $(LIB)

$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.c s21_matrix.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $(TEST_SRC) $(LIB) $(CHECK_LIBS) -o $(TEST_BIN)
	./$(TEST_BIN)

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(CHECK_CFLAGS) $(SRC) $(TEST_SRC) $(CHECK_LIBS) -o $(TEST_BIN)
	./$(TEST_BIN)
	lcov -t "s21_matrix_report" -o coverage.info -c -d .
	genhtml -o report coverage.info

clean:
	$(RM) *.o *.a *.gcno *.gcda *.info $(TEST_BIN)
	$(RM) report
