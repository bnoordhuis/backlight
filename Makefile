CFLAGS = -Wall -Wextra

backlight: backlight.c
	$(CC) -o $@ $^

.PHONY: clean
clean:
	$(RM) backlight
