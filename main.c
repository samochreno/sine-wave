#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include <Windows.h>
#include <time.h>
#include <math.h>

#define SIZE_CONSTANT(t_value) ((size_t)t_value) 

#define SCREEN_SIZE_X SIZE_CONSTANT(50) 
#define SCREEN_SIZE_Y SIZE_CONSTANT(50)

#define MOVE_RATE (0.05)

typedef bool *const *const screen_buffer_t;

void draw_sine_wave_point(screen_buffer_t screen_buffer, double time_s) {
    const double normalized_pos_y = sin(time_s) * 0.5 + 0.5;
    const size_t pos_y = (size_t)(normalized_pos_y * SCREEN_SIZE_Y);
    screen_buffer[SCREEN_SIZE_X - 1][pos_y] = true;
}

void draw_move(screen_buffer_t screen_buffer) {
    for (size_t y = 0; y < SCREEN_SIZE_Y; y++) {
        for (size_t x = 1; x < SCREEN_SIZE_X; x++) {
            screen_buffer[x - 1][y] = screen_buffer[x][y];
        }
    }

    for (size_t y = 0; y < SCREEN_SIZE_Y; y++) {
        screen_buffer[SCREEN_SIZE_X - 1][y] = false;
    }
}

void screen_print(screen_buffer_t screen_buffer) {
    printf("\n");

    for (size_t y = 0; y < SCREEN_SIZE_Y; y++) {
        for (size_t x = 0; x < SCREEN_SIZE_X; x++) {
            printf("%s ", (screen_buffer[x][SCREEN_SIZE_Y - 1 - y]) ? "@" : ".");
        }
        printf("\n");
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    bool **screen_buffer = malloc(SCREEN_SIZE_X * sizeof(bool*));
    for (size_t x = 0; x < SCREEN_SIZE_X; x++) {
        screen_buffer[x] = calloc(SCREEN_SIZE_Y, sizeof(bool));
    }

    HANDLE std_handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO console_screen_buffer_info;
    GetConsoleScreenBufferInfo(std_handle, &console_screen_buffer_info);

    clock_t clock_before = clock();
    double time_s = 0.0;
    double move_timer_s = 0.0;

    while (true) {
        SetConsoleCursorPosition(std_handle, console_screen_buffer_info.dwCursorPosition);
        screen_print(screen_buffer);

        const clock_t clock_now = clock();
        const clock_t clock_difference = clock_now - clock_before;
        const int dt_ms = clock_difference * 1000 / CLOCKS_PER_SEC;
        clock_before = clock_now;

        const double dt_s = dt_ms / 1000.0;
        time_s += dt_s;

        draw_sine_wave_point(screen_buffer, time_s);

        move_timer_s += dt_s;
        if (move_timer_s > MOVE_RATE) {
            move_timer_s = 0.0;
            draw_move(screen_buffer);
        }
    }
}
