#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

static const uint8_t parcels[] = {
    0x5b, 0x39, 0x69, 0x44, 0x00, 0x1d, 0x1b, 0x6c,
    0x2b, 0x6e, 0x02, 0xe6, 0xab, 0x76, 0xd6
};
static const char *const sled[] = {
    "          __                 \\  /",
    "       .-`  \\               _\\/_/",
    "      * /____\\             ( oo )",
    "  .---. (o o )              \\_  \\@",
    " /+ +  \\{ ~ }_/   __     __ / `-\"",
    " \\______\\___/____/ /----/  V  /",
    "  \\______________/      \\____/",
    "  _|__________|__J      / / \\ \\"
};
static const char *const tree[] = {
    "   *   ", "  /_\\  ", " /o_*\\ ", "/_o__o\\", "   |   "
};
static volatile sig_atomic_t stopped;
static int width, left, top;

static void stop(int sig) {
    stopped = sig;
}

static void delay(unsigned ms) {
    nanosleep(&(struct timespec){0, ms * 1000000L}, NULL);
}

static int resize(void) {
    struct winsize size;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size))
        return 0;
    int cols = size.ws_col, rows = size.ws_row;
    if (cols < 44 || rows < 21)
        return 0;
    width = cols > 100 ? 100 : cols;
    left = (cols - width) / 2;
    top = (rows - 21) / 2;
    return 1;
}

static void draw(int x, int y, int color, const char *text) {
    if (x >= width || x + (int)strlen(text) <= 0)
        return;
    if (x < 0) {
        text -= x;
        x = 0;
    }
    printf("\033[%d;%dH\033[%dm%.*s", top+y+1, left+x+1, color, width-x, text);
}

static void background(unsigned tick) {
    char ground[101];
    memset(ground, '_', width);
    ground[width] = '\0';
    fputs("\033[H\033[J", stdout);
    for (unsigned i = 0; i < 32; ++i)
        draw((i*37 + tick/5 + i*i) % width, (i*13 + tick/2) % 19, 37, ".");
    for (int i = 0; i < 5; ++i) {
        draw(1, 14+i, 92, tree[i]);
        draw(width-8, 14+i, 92, tree[i]);
    }
    draw(0, 19, 96, ground);
}

static void gift(int x, int age, unsigned index, uint16_t *key) {
    if (age >= 9) {
        draw(x-1, 18, 37, " ' * ' ");
        return;
    }
    char box[] = "| ? |";
    uint8_t value = parcels[(7*index + 4) % sizeof parcels] ^ *key ^ (*key >> 8);
    box[2] = (char)value;
    draw(x, 8+age, 93, "+---+");
    draw(x, 9+age, 93, box);
    draw(x, 10+age, 93, "+---+");
    // Advance the key once, after the last visible frame.
    if (age == 8) {
        *key = ((*key << 5) | (*key >> 11)) + value + 0x9e37;
    }
}

int main(void) {
    static char buffer[8192];
    setvbuf(stdout, buffer, _IOFBF, sizeof buffer);
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
    signal(SIGHUP, stop);
    if (!resize()) {
        fputs("Use a terminal of at least 44 x 21.\n", stderr);
        return 1;
    }
    fputs("\033[?1049h\033[?25l", stdout);
    unsigned tick = 0;
    while (!stopped) {
        uint16_t key = 0xace1;
        for (unsigned base = 0; base < sizeof parcels && !stopped; base += 3) {
            for (int t = -(35*39/width+1); t < 42 && !stopped; ++t) {
                if (!resize()) {
                    stopped = 1;
                    break;
                }
                background(tick++);
                for (int i = 0; i < 8; ++i)
                    draw(t*width/39, i, 91, sled[i]);
                if (t >= 0 && t < 39)
                    gift(t/13*width/3 + 4, t%13, base+t/13, &key);
                fflush(stdout);
                delay(80);
            }
        }
        if (!stopped) {
            background(tick);
            draw((width-10)/2, 9, 93, "*  *  *  *");
            fflush(stdout);
            for (int i = 0; i < 20 && !stopped; ++i)
                delay(100);
        }
    }
    fputs("\033[0m\033[?25h\033[?1049l", stdout);
    fflush(stdout);
    return 0;
}
