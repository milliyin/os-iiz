CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = os_simulator
OBJS = main.o display.o memory.o scheduler.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c os_sim.h
	$(CC) $(CFLAGS) -c main.c

display.o: display.c os_sim.h
	$(CC) $(CFLAGS) -c display.c

memory.o: memory.c os_sim.h
	$(CC) $(CFLAGS) -c memory.c

scheduler.o: scheduler.c os_sim.h
	$(CC) $(CFLAGS) -c scheduler.c

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

rebuild: clean all

.PHONY: all clean run rebuild
