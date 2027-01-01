CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -std=c11 -pedantic
TARGET  := train_booking
SRC     := train_booking.c

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	@echo "Running full booking & waitlist promotion test..."
	./$(TARGET) < tests/demo_input.txt > /tmp/demo_out.txt
	@echo "Running empty-queue cancellation & validation test..."
	./$(TARGET) < tests/empty_queue_input.txt > /tmp/empty_out.txt
	@echo "Both test scenarios exited with code 0."

clean:
	rm -f $(TARGET) /tmp/demo_out.txt /tmp/empty_out.txt
