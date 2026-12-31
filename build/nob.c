// clang -o ./build/nob ./build/nob.c && ./build/nob

#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "nob.h"

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    Cmd cmd = {0};
    cmd_append(&cmd, "clang");
    cmd_append(&cmd, "-std=c99");
    cmd_append(&cmd, "-O2");

    cmd_append(&cmd, "-Wall");
    cmd_append(&cmd, "-Wextra");
    cmd_append(&cmd, "-pedantic");
    cmd_append(&cmd, "-Wshadow");
    cmd_append(&cmd, "-Wformat=2");
    cmd_append(&cmd, "-Wfloat-equal");
    cmd_append(&cmd, "-Wconversion");

    cmd_append(&cmd, "-o", "suki");
    cmd_append(&cmd, "suki.c");

    cmd_append(&cmd, "-lm");

    if (!cmd_run(&cmd)) return 1;

    cmd_append(&cmd, "./suki");

    if (!cmd_run(&cmd)) return 1;

    return 0;
}
