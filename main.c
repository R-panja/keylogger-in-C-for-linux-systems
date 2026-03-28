#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <linux/input.h>
#include <linux/input-event-codes.h>
#include <unistd.h>

int shift = 0;
int caps = 0;

char get_char(int code) {

    // Letters
    switch(code) {
        case KEY_A: return (shift ^ caps) ? 'A' : 'a';
        case KEY_S: return (shift ^ caps) ? 'S' : 's';
        case KEY_D: return (shift ^ caps) ? 'D' : 'd';
        case KEY_F: return (shift ^ caps) ? 'F' : 'f';
        case KEY_G: return (shift ^ caps) ? 'G' : 'g';
        case KEY_H: return (shift ^ caps) ? 'H' : 'h';
        case KEY_J: return (shift ^ caps) ? 'J' : 'j';
        case KEY_K: return (shift ^ caps) ? 'K' : 'k';
        case KEY_L: return (shift ^ caps) ? 'L' : 'l';

        case KEY_Q: return (shift ^ caps) ? 'Q' : 'q';
        case KEY_W: return (shift ^ caps) ? 'W' : 'w';
        case KEY_E: return (shift ^ caps) ? 'E' : 'e';
        case KEY_R: return (shift ^ caps) ? 'R' : 'r';
        case KEY_T: return (shift ^ caps) ? 'T' : 't';
        case KEY_Y: return (shift ^ caps) ? 'Y' : 'y';
        case KEY_U: return (shift ^ caps) ? 'U' : 'u';
        case KEY_I: return (shift ^ caps) ? 'I' : 'i';
        case KEY_O: return (shift ^ caps) ? 'O' : 'o';
        case KEY_P: return (shift ^ caps) ? 'P' : 'p';

        case KEY_Z: return (shift ^ caps) ? 'Z' : 'z';
        case KEY_X: return (shift ^ caps) ? 'X' : 'x';
        case KEY_C: return (shift ^ caps) ? 'C' : 'c';
        case KEY_V: return (shift ^ caps) ? 'V' : 'v';
        case KEY_B: return (shift ^ caps) ? 'B' : 'b';
        case KEY_N: return (shift ^ caps) ? 'N' : 'n';
        case KEY_M: return (shift ^ caps) ? 'M' : 'm';
    }

    // Numbers row
    switch(code) {
        case KEY_1: return shift ? '!' : '1';
        case KEY_2: return shift ? '@' : '2';
        case KEY_3: return shift ? '#' : '3';
        case KEY_4: return shift ? '$' : '4';
        case KEY_5: return shift ? '%' : '5';
        case KEY_6: return shift ? '^' : '6';
        case KEY_7: return shift ? '&' : '7';
        case KEY_8: return shift ? '*' : '8';
        case KEY_9: return shift ? '(' : '9';
        case KEY_0: return shift ? ')' : '0';
    }

    // Symbols
    switch(code) {
        case KEY_MINUS: return shift ? '_' : '-';
        case KEY_EQUAL: return shift ? '+' : '=';
        case KEY_LEFTBRACE: return shift ? '{' : '[';
        case KEY_RIGHTBRACE: return shift ? '}' : ']';
        case KEY_SEMICOLON: return shift ? ':' : ';';
        case KEY_APOSTROPHE: return shift ? '"' : '\'';
        case KEY_GRAVE: return shift ? '~' : '`';
        case KEY_BACKSLASH: return shift ? '|' : '\\';
        case KEY_COMMA: return shift ? '<' : ',';
        case KEY_DOT: return shift ? '>' : '.';
        case KEY_SLASH: return shift ? '?' : '/';
    }

    // Special keys
    if (code == KEY_SPACE) return ' ';
    if (code == KEY_ENTER) return '\n';

    return 0;
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <event-file>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    struct input_event ie;

    while (1) {
        if (read(fd, &ie, sizeof(ie)) != sizeof(ie))
            continue;

        if (ie.type == EV_KEY) {

            // SHIFT handling
            if (ie.code == KEY_LEFTSHIFT || ie.code == KEY_RIGHTSHIFT) {
                shift = (ie.value != 0);
            }

            // CAPS LOCK toggle
            else if (ie.code == KEY_CAPSLOCK && ie.value == 1) {
                caps = !caps;
            }

            // Key press only
            else if (ie.value == 1) {

                // Backspace handling
                if (ie.code == KEY_BACKSPACE) {
                    printf("\b \b");
                    fflush(stdout);
                    continue;
                }

                char ch = get_char(ie.code);

                if (ch) {
                    printf("%c", ch);
                    fflush(stdout);
                }
            }
        }
    }

    close(fd);
    return 0;
}

