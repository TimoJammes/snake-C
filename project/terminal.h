#ifndef SNAKE_TERMINAL_H_INCLUDED
#define SNAKE_TERMINAL_H_INCLUDED


typedef enum { KEY_NONE, KEY_UP, KEY_DOWN, KEY_RIGHT, KEY_LEFT, KEY_QUIT, KEY_OTHER } Key;
void raw_on(void);

void raw_off(void);

// returns 'U','D','L','R', or 0 if no arrow pressed
Key read_input(void);
int is_arrow_key(Key key);
void raw_terminal_setup(void);
#endif
