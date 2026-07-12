# ==============================================================
# Makefile -- Library Management System
# IN 1111 | Faculty of IT | University of Moratuwa
# ==============================================================

CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic
TARGET = library_system
SRCS   = main.c \
         member1_singly_linked_list.c \
         member2_doubly_linked_list.c \
         member3_queue.c \
         member4_stack.c \
         member5_linear_search.c \
         member6_bubble_sort.c \
         member7_selection_sort.c
OBJS   = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build complete: ./$(TARGET)"

%.o: %.c library.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: all
	./$(TARGET)

.PHONY: all clean run
