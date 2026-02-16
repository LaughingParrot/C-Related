#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEXT_FILE "io_text_demo.txt"
#define BIN_FILE "io_binary_demo.bin"
#define UPDATE_FILE "io_update_demo.txt"
#define RENAMED_FILE "io_text_demo_renamed.txt"

typedef struct {
    int id;
    double score;
    char name[16];
} Student;

static void print_pos(FILE *fp, const char *label) {
    long pos = ftell(fp);
    if (pos == -1L) {
        printf("%s: ftell failed\n", label);
    } else {
        printf("%s: file pointer = %ld\n", label, pos);
    }
}

static void print_separator(const char *title) {
    printf("\n================ %s ================\n", title);
}

static void print_quick_reference(void) {
    print_separator("Quick Reference");
    printf("fopen/fclose   : Open/close a file with mode (r, w, a, r+, w+, a+, rb, wb, ab...).\n");
    printf("fgetc/fputc    : Read/write one character.\n");
    printf("fgets/fputs    : Read/write one line/string (text).\n");
    printf("fprintf/fscanf : Formatted file output/input.\n");
    printf("fread/fwrite   : Binary block I/O (structs, arrays, raw bytes).\n");
    printf("fseek/ftell    : Move/query file pointer.\n");
    printf("rewind         : Move pointer to beginning and clear EOF/error flags.\n");
    printf("feof/ferror    : Check EOF vs read/write error after an operation fails.\n");
    printf("fflush         : Force buffered output to be written.\n");
    printf("remove/rename  : Delete/rename files.\n");
}

static void demo_open_modes_and_text_write(void) {
    FILE *fp;

    print_separator("1) Open Modes + Text Write");

    fp = fopen("missing_file.txt", "r");
    if (!fp) {
        printf("Opening non-existing file in 'r' failed as expected: %s\n", strerror(errno));
    } else {
        fclose(fp);
    }

    fp = fopen(TEXT_FILE, "w");
    if (!fp) {
        perror("fopen(TEXT_FILE, \"w\")");
        exit(EXIT_FAILURE);
    }

    print_pos(fp, "After opening in w");
    fputs("Line 1: Hello file I/O\n", fp);
    print_pos(fp, "After fputs(line1)");

    fputc('X', fp);
    fputc('\n', fp);
    print_pos(fp, "After fputc('X') + newline");

    fprintf(fp, "Line 3: number=%d, float=%.2f\n", 42, 3.14159);
    print_pos(fp, "After fprintf(line3)");

    fclose(fp);

    fp = fopen(TEXT_FILE, "a");
    if (!fp) {
        perror("fopen(TEXT_FILE, \"a\")");
        exit(EXIT_FAILURE);
    }

    print_pos(fp, "After opening in a (typically end)");
    fprintf(fp, "Line 4: appended text\n");
    print_pos(fp, "After append write");
    fclose(fp);
}

static void demo_pointer_movement(void) {
    FILE *fp;
    int c;

    print_separator("2) Pointer Movement (fseek, ftell, rewind)");

    fp = fopen(TEXT_FILE, "r");
    if (!fp) {
        perror("fopen(TEXT_FILE, \"r\")");
        exit(EXIT_FAILURE);
    }

    print_pos(fp, "Initially");

    c = fgetc(fp);
    printf("Read char: '%c'\n", c);
    print_pos(fp, "After first fgetc");

    c = fgetc(fp);
    printf("Read char: '%c'\n", c);
    print_pos(fp, "After second fgetc");

    if (fseek(fp, 0, SEEK_SET) == 0) {
        print_pos(fp, "After fseek(0, SEEK_SET)");
    }

    if (fseek(fp, 5, SEEK_CUR) == 0) {
        print_pos(fp, "After fseek(+5, SEEK_CUR)");
        c = fgetc(fp);
        printf("Char at this location: '%c'\n", c);
        print_pos(fp, "After reading that char");
    }

    if (fseek(fp, -10, SEEK_END) == 0) {
        print_pos(fp, "After fseek(-10, SEEK_END)");
        c = fgetc(fp);
        printf("Char near end: '%c'\n", c);
        print_pos(fp, "After reading near end");
    }

    rewind(fp);
    print_pos(fp, "After rewind");

    fclose(fp);
}

static void demo_line_and_formatted_read(void) {
    FILE *fp;
    char line[64];
    int line_no = 1;

    print_separator("3) Text Reading (fgets + fscanf)");

    fp = fopen(TEXT_FILE, "r");
    if (!fp) {
        perror("fopen(TEXT_FILE, \"r\")");
        exit(EXIT_FAILURE);
    }

    printf("Reading line-by-line with fgets:\n");
    while (fgets(line, sizeof(line), fp)) {
        print_pos(fp, "  Position after fgets");
        printf("  Line %d: %s", line_no++, line);
    }

    if (feof(fp)) {
        printf("Reached EOF while using fgets.\n");
    }
    if (ferror(fp)) {
        printf("Read error while using fgets.\n");
    }

    rewind(fp);
    print_pos(fp, "After rewind for fscanf demo");

    /* Width limits prevent buffer overflow in token reads. */
    {
        char w1[32], w2[32], w3[32];
        int matched = fscanf(fp, "%31s %31s %31s", w1, w2, w3);
        printf("fscanf token read matched=%d -> '%s' '%s' '%s'\n", matched, w1, w2, w3);
        print_pos(fp, "After fscanf of 3 tokens");
    }

    fclose(fp);
}

static void demo_binary_io(void) {
    FILE *fp;
    Student out[] = {
        {1, 91.5, "Ava"},
        {2, 88.0, "Noah"},
        {3, 95.2, "Liam"}
    };
    Student in[3];
    size_t written, read_count;
    size_t i;

    print_separator("4) Binary I/O (fwrite + fread)");

    fp = fopen(BIN_FILE, "wb");
    if (!fp) {
        perror("fopen(BIN_FILE, \"wb\")");
        exit(EXIT_FAILURE);
    }

    written = fwrite(out, sizeof(Student), 3, fp);
    printf("fwrite wrote %zu records of size %zu bytes\n", written, sizeof(Student));
    print_pos(fp, "After fwrite");
    fclose(fp);

    fp = fopen(BIN_FILE, "rb");
    if (!fp) {
        perror("fopen(BIN_FILE, \"rb\")");
        exit(EXIT_FAILURE);
    }

    read_count = fread(in, sizeof(Student), 3, fp);
    printf("fread read %zu records\n", read_count);
    print_pos(fp, "After fread");

    for (i = 0; i < read_count; i++) {
        printf("  Record %zu -> id=%d, score=%.1f, name=%s\n",
               i + 1, in[i].id, in[i].score, in[i].name);
    }

    fclose(fp);
}

static void demo_eof_and_error_flags(void) {
    FILE *fp;
    int ch;
    int count = 0;

    print_separator("5) EOF vs Error Flags");

    fp = fopen(TEXT_FILE, "r");
    if (!fp) {
        perror("fopen(TEXT_FILE, \"r\")");
        exit(EXIT_FAILURE);
    }

    while ((ch = fgetc(fp)) != EOF) {
        count++;
    }

    printf("Read %d chars until fgetc returned EOF\n", count);
    printf("feof(fp)=%d, ferror(fp)=%d\n", feof(fp), ferror(fp));

    clearerr(fp);
    printf("After clearerr -> feof(fp)=%d, ferror(fp)=%d\n", feof(fp), ferror(fp));

    if (fseek(fp, 0, SEEK_SET) == 0) {
        ch = fgetc(fp);
        printf("After reset and one read, char='%c'\n", ch);
        print_pos(fp, "Position now");
    }

    fclose(fp);
}

static void demo_update_mode_edge_case(void) {
    FILE *fp;
    char buffer[32];

    print_separator("6) Update Modes (r+, w+, a+) and Edge Cases");

    fp = fopen(UPDATE_FILE, "w+");
    if (!fp) {
        perror("fopen(UPDATE_FILE, \"w+\")");
        exit(EXIT_FAILURE);
    }

    fputs("ABCDE", fp);
    print_pos(fp, "After writing 'ABCDE' in w+");

    /*
     * In update modes, switching from write -> read needs fflush/fseek/rewind.
     * We use fseek here to legally sync and keep behavior deterministic.
     */
    if (fseek(fp, 0, SEEK_CUR) != 0) {
        perror("fseek(fp, 0, SEEK_CUR)");
    }
    if (fgets(buffer, sizeof(buffer), fp) == NULL) {
        printf("Read at end returned NULL (EOF at current pointer).\n");
        printf("Use fseek/rewind to move before reading meaningful data.\n");
    }

    if (fseek(fp, 0, SEEK_SET) == 0) {
        if (fgets(buffer, sizeof(buffer), fp)) {
            printf("After fseek to start, read string='%s'\n", buffer);
        }
    }

    if (fseek(fp, 2, SEEK_SET) == 0) {
        fputc('Z', fp); /* Overwrites C -> ABZDE */
        print_pos(fp, "After overwriting 3rd char with Z");
    }

    fflush(fp);
    rewind(fp);
    if (fgets(buffer, sizeof(buffer), fp)) {
        printf("Final content in update file='%s'\n", buffer);
    }

    fclose(fp);

    fp = fopen(UPDATE_FILE, "a+");
    if (!fp) {
        perror("fopen(UPDATE_FILE, \"a+\")");
        exit(EXIT_FAILURE);
    }

    print_pos(fp, "a+ open position (implementation may differ)");
    fputs("_TAIL", fp);
    print_pos(fp, "After append in a+");
    rewind(fp);
    if (fgets(buffer, sizeof(buffer), fp)) {
        printf("a+ full content after rewind='%s'\n", buffer);
    }
    fclose(fp);
}

static void demo_rename_and_remove(void) {
    print_separator("7) rename() and remove()");

    /* On Windows, rename may fail if destination already exists. */
    if (remove(RENAMED_FILE) != 0 && errno != ENOENT) {
        printf("Pre-clean remove('%s') failed: %s\n", RENAMED_FILE, strerror(errno));
    }

    if (rename(TEXT_FILE, RENAMED_FILE) == 0) {
        printf("Renamed '%s' -> '%s'\n", TEXT_FILE, RENAMED_FILE);
    } else {
        printf("Rename failed: %s\n", strerror(errno));
    }

    if (rename(RENAMED_FILE, TEXT_FILE) == 0) {
        printf("Renamed back '%s' -> '%s'\n", RENAMED_FILE, TEXT_FILE);
    } else {
        printf("Rename-back failed: %s\n", strerror(errno));
    }

    if (remove("does_not_exist.tmp") != 0) {
        printf("remove(non-existent file) failed as expected: %s\n", strerror(errno));
    }
}

int main(void) {
    print_quick_reference();
    demo_open_modes_and_text_write();
    demo_pointer_movement();
    demo_line_and_formatted_read();
    demo_binary_io();
    demo_eof_and_error_flags();
    demo_update_mode_edge_case();
    demo_rename_and_remove();

    print_separator("Done");
    printf("Created/used files: %s, %s, %s\n", TEXT_FILE, BIN_FILE, UPDATE_FILE);
    printf("Run multiple times to observe how modes like w, a, w+, a+ behave.\n");
    return 0;
}
