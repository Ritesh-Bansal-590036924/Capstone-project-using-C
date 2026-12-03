CC = gcc
CFLAGS = -std=c99 -Wall

TARGET = parking
UTILITY_LIB = libutilities.a
SOURCES = main.c vehicles.c billing.c reports.c dashboard.c file_handler.c

all: $(TARGET)

utilities.o: utilities.c utilities.h
	$(CC) $(CFLAGS) -c utilities.c -o utilities.o

$(UTILITY_LIB): utilities.o
	ar rcs $(UTILITY_LIB) utilities.o

$(TARGET): $(SOURCES) parking.h utilities.h $(UTILITY_LIB)
	$(CC) $(CFLAGS) $(SOURCES) -L. -lutilities -o $(TARGET)

clean:
	rm -f $(TARGET) utilities.o $(UTILITY_LIB)

.PHONY: all clean
