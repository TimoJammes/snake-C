#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdlib.h>

#include "terminal.h"

static struct termios orig;

void raw_terminal_setup(void) {
	raw_on();
	atexit(raw_off);
}

int is_arrow_key(Key key) {
	switch (key) {
		case KEY_UP:
		case KEY_DOWN:
		case KEY_RIGHT:
		case KEY_LEFT:
			return 1;
		default:
			return 0;
	}
}

void raw_on(void) {
        tcgetattr(STDIN_FILENO, &orig);
        struct termios raw = orig;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0;    // read() returns immediately...
        raw.c_cc[VTIME] = 0;   // ...with 0 if no key is pending
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        fputs("\033[?1049h\033[?25l", stdout);
        fflush(stdout);
}

void raw_off(void) {
        fputs("\033[?25h\033[?1049l", stdout);
        fflush(stdout);
        tcsetattr(STDIN_FILENO, TCSANOW, &orig);
}

// returns 'U','D','L','R', or 0 if no arrow pressed
Key read_input(void) {
        unsigned char buf[32];
        ssize_t n = read(STDIN_FILENO, buf, sizeof buf);
        Key result = KEY_NONE;

        for (ssize_t i = 0; i < n; i++) {
                if (buf[i] == 'x' || buf[i] == 'X'
			|| buf[i] == 'q' || buf[i] == 'Q'
				) {
                        return KEY_QUIT;              // quit wins immediately
                }
                if (buf[i] == 'w' || buf[i] == 'W') {
                        return KEY_UP;              // quit wins immediately
                }
                if (buf[i] == 'a' || buf[i] == 'A') {
                        return KEY_LEFT;              // quit wins immediately
                }
                if (buf[i] == 's' || buf[i] == 'S') {
                        return KEY_DOWN;              // quit wins immediately
                }
                if (buf[i] == 'd' || buf[i] == 'D') {
                        return KEY_RIGHT;              // quit wins immediately
                }
			
                if (buf[i] == 27 && i + 2 < n && buf[i + 1] == '[') {
                        switch (buf[i + 2]) {
                                case 'A': result = KEY_UP;    break;
                                case 'B': result = KEY_DOWN;  break;
                                case 'C': result = KEY_RIGHT; break;
                                case 'D': result = KEY_LEFT;  break;
                        }
                        i += 2;                        // skip the rest of the sequence
                }
        }
        return result;   // last arrow found this frame, else KEY_NONE
}
