#include "font.h"
#include <raylib.h>
#include <stdlib.h>
#include <string.h>

static Font current_font;
static char *curr_path;

Font *get_current_font()
{
    return &current_font;
}

void set_current_font(const char *path)
{
    if (curr_path && strcmp(curr_path, path) != 0) {
        UnloadFont(current_font);
        current_font = LoadFont(path);
        free(curr_path);
        curr_path = malloc(strlen(path) + 1);
        strcpy(curr_path, path);
    }
}

void destroy_font()
{
    UnloadFont(current_font);
}