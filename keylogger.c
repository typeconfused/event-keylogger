#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <linux/input.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>
#include <linux/input-event-codes.h>

const char *key_names[KEY_MAX + 1] = {
    /* Letters */
    [KEY_A] = "A", [KEY_B] = "B", [KEY_C] = "C", [KEY_D] = "D",
    [KEY_E] = "E", [KEY_F] = "F", [KEY_G] = "G", [KEY_H] = "H",
    [KEY_I] = "I", [KEY_J] = "J", [KEY_K] = "K", [KEY_L] = "L",
    [KEY_M] = "M", [KEY_N] = "N", [KEY_O] = "O", [KEY_P] = "P",
    [KEY_Q] = "Q", [KEY_R] = "R", [KEY_S] = "S", [KEY_T] = "T",
    [KEY_U] = "U", [KEY_V] = "V", [KEY_W] = "W", [KEY_X] = "X",
    [KEY_Y] = "Y", [KEY_Z] = "Z",

    /* Numbers */
    [KEY_1] = "1", [KEY_2] = "2", [KEY_3] = "3", [KEY_4] = "4",
    [KEY_5] = "5", [KEY_6] = "6", [KEY_7] = "7", [KEY_8] = "8",
    [KEY_9] = "9", [KEY_0] = "0",

    /* Function keys */
    [KEY_F1] = "F1", [KEY_F2] = "F2", [KEY_F3] = "F3", [KEY_F4] = "F4",
    [KEY_F5] = "F5", [KEY_F6] = "F6", [KEY_F7] = "F7", [KEY_F8] = "F8",
    [KEY_F9] = "F9", [KEY_F10] = "F10", [KEY_F11] = "F11", [KEY_F12] = "F12",

    /* Navigation keys */
    [KEY_UP] = "UP", [KEY_DOWN] = "DOWN", [KEY_LEFT] = "LEFT", [KEY_RIGHT] = "RIGHT",
    [KEY_HOME] = "HOME", [KEY_END] = "END", [KEY_PAGEUP] = "PAGEUP", [KEY_PAGEDOWN] = "PAGEDOWN",
    [KEY_INSERT] = "INSERT", [KEY_DELETE] = "DELETE",

    /* Modifiers */
    [KEY_LEFTSHIFT] = "LSHIFT", [KEY_RIGHTSHIFT] = "RSHIFT",
    [KEY_LEFTCTRL] = "LCTRL", [KEY_RIGHTCTRL] = "RCTRL",
    [KEY_LEFTALT] = "LALT", [KEY_RIGHTALT] = "RALT",
    [KEY_CAPSLOCK] = "CAPSLOCK",

    /* Special keys */
    [KEY_ENTER] = "ENTER", [KEY_SPACE] = "SPACE", [KEY_TAB] = "TAB",
    [KEY_ESC] = "ESC", [KEY_BACKSPACE] = "BACKSPACE",
    [KEY_MINUS] = "-", [KEY_EQUAL] = "=", [KEY_LEFTBRACE] = "[",
    [KEY_RIGHTBRACE] = "]", [KEY_SEMICOLON] = ";", [KEY_APOSTROPHE] = "'",
    [KEY_GRAVE] = "`", [KEY_BACKSLASH] = "\\", [KEY_COMMA] = ",",
    [KEY_DOT] = ".", [KEY_SLASH] = "/"
};

int main(int argc, char *argv[]) {
    if(argc != 2) {
        fprintf(stderr, "Usage: %s <event-file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int fd = open(argv[1], O_RDONLY);
    if(fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    FILE *log = fopen("keylog.txt", "a");
    if(!log) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    struct input_event ie;
    while(read(fd, &ie, sizeof(ie)) > 0) {
        if(ie.type == EV_KEY) {
            const char *name = key_names[ie.code];
            if(!name) name = "UNKNOWN";

            struct timeval tv = ie.time;
            char *action;
            if(ie.value == 1) action = "PRESSED";
            else if(ie.value == 0) action = "RELEASED";
            else if(ie.value == 2) action = "REPEAT";
            else action = "OTHER";

            fprintf(log, "[%ld.%06ld] Key %s %s\n",
                    tv.tv_sec, tv.tv_usec, name, action);
            fflush(log);
        }
    }

    fclose(log);
    close(fd);
    return 0;
}
