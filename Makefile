CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -ICore/Inc -O2
SRC = Core/Src/main.c Core/Src/rtos_ipc.c Core/Src/sensor_task.c Core/Src/display_task.c
TARGET = sensor_hub_demo

all: $(TARGET)
	./$(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o *.exe
