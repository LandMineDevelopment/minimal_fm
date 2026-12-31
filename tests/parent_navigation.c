#include <assert.h>
#include <string.h>

#include "defs.h"
#include "dir.h"
#include "screen.h"

extern char cwd[], parent_dir[], child_obj[];
extern Cursor nav_cursor, nav_parent_cursor;

static void check_parent(char *path, const char *expected, int changed) {
    assert(go_to_parent_dir(path) == changed);
    assert(strcmp(path, expected) == 0);
}

static void test_paths(void) {
    char path[] = "/tmp/one/two/";
    check_parent(path, "/tmp/one", 1);
    check_parent(path, "/tmp", 1);
    check_parent(path, "/", 1);
    check_parent(path, "/", 0);

    char top[] = "/tmp/";
    check_parent(top, "/", 1);

    char relative[] = "one/two";
    check_parent(relative, "one", 1);
    check_parent(relative, "/", 1);

    char empty[] = "";
    check_parent(empty, "", 0);
    assert(go_to_parent_dir(NULL) == 0);
}

// Start in /fixture with one visible subdirectory named child.
static void test_navigation(void) {
    set_current_dir();
    nav_update(100, 40);
    assert(strcmp(cwd, "/fixture") == 0);
    assert(strcmp(parent_dir, "/") == 0);
    unsigned short fixture_row = nav_parent_cursor.cursor_y;
    assert(fixture_row > 0);
    assert(strcmp(child_obj, "/fixture/child") == 0);

    nav_keybind('l');
    assert(strcmp(cwd, "/fixture/child") == 0);
    nav_keybind('j');
    assert(strcmp(cwd, "/fixture") == 0);
    assert(strcmp(parent_dir, "/") == 0);
    nav_keybind('j');
    assert(strcmp(cwd, "/") == 0);
    assert(strcmp(parent_dir, "/") == 0);
    assert(nav_parent_cursor.cursor_y == 0);
    assert(nav_cursor.cursor_y == fixture_row);
    assert(strcmp(child_obj, "/fixture") == 0);

    nav_keybind('k');
    unsigned short selected = nav_cursor.cursor_y;
    assert(selected != fixture_row);
    nav_keybind('j');
    assert(strcmp(cwd, "/") == 0);
    assert(nav_cursor.cursor_y == selected);
}

int main(void) {
    test_paths();
    test_navigation();
    return 0;
}
