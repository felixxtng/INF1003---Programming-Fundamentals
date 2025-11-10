// cms.c — SUPER SIMPLE starter for INF1002 CMS
// Build:   gcc cms.c -o cms
// Run:     ./cms
//
// Features now:
//   - OPEN <path>     : load a tab-separated file into memory
//   - SHOW ALL        : display all loaded records in a table
//   - EXIT            : quit
//
// Expected file format (tab-separated, with a header line):
// ID    Name    Programme    Mark
// 2301234  Joshua Chen    Software Engineering   70.5
// 2201234  Isaac Teo      Computer Science       63.4
// 2304567  John Levoy     Digital Supply Chain   85.9

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 200
#define MAX_TEXT     128

// A single row in StudentRecords
typedef struct {
    int  id;                     // integer
    char name[MAX_TEXT];         // string
    char programme[MAX_TEXT];    // string
    float mark;                  // float
} Student;

// Our "database" in memory (just an array)
typedef struct {
    Student list[MAX_STUDENTS];
    int count;                   // how many students currently loaded
    int isOpen;                  // 0 = not open, 1 = opened successfully
    char path[256];              // last opened file path
} Database;

Database db; // global for simplicity (beginner-friendly)

// Remove trailing newline characters from fgets()
void trim_newline(char *s) {
    int n = (int)strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) {
        s[--n] = '\0';
    }
}

// Try to parse one data line into a Student.
// We expect TABs between columns.
// Returns 1 if parsed ok, 0 if not.
int parse_student_line(const char *line, Student *out) {
    // %d then tab, then up to tab for name/programme, then float
    // [] scans until a tab is seen.
    int id; float mark;
    char name[MAX_TEXT], programme[MAX_TEXT];

    // Make a copy so we can safely modify if needed
    char buf[512];
    strncpy(buf, line, sizeof(buf)-1);
    buf[sizeof(buf)-1] = '\0';

    // If the line starts with a letter (likely header), skip by returning 0
    if (!isdigit((unsigned char)buf[0])) return 0;

    // Try to read: ID \t Name \t Programme \t Mark
    // Note: the spaces in names/programmes are fine; we split on TABs.
    if (sscanf(buf, "%d\t%127[^\t]\t%127[^\t]\t%f", &id, name, programme, &mark) == 4) {
        out->id = id;
        strncpy(out->name, name, MAX_TEXT-1); out->name[MAX_TEXT-1] = '\0';
        strncpy(out->programme, programme, MAX_TEXT-1); out->programme[MAX_TEXT-1] = '\0';
        out->mark = mark;
        return 1;
    }
    return 0;
}

// OPEN command: read file into db.list
void cmd_open(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        printf("CMS: Could not open file: %s\n", path);
        return;
    }

    db.count = 0;
    db.isOpen = 0;
    strncpy(db.path, path, sizeof(db.path)-1);
    db.path[sizeof(db.path)-1] = '\0';

    char line[512];
    while (fgets(line, sizeof(line), fp)) {
        trim_newline(line);
        Student s;
        if (parse_student_line(line, &s)) {
            if (db.count < MAX_STUDENTS) {
                db.list[db.count++] = s;
            } else {
                printf("CMS: Reached MAX_STUDENTS, skipping extra rows.\n");
                break;
            }
        }
        // Lines that don't parse (like the header) are simply ignored.
    }
    fclose(fp);

    db.isOpen = 1;
    printf("CMS: OPEN complete. Loaded %d record(s) from %s\n", db.count, db.path);
}

// SHOW ALL command: print a nice table
void cmd_show_all(void) {
    if (!db.isOpen) {
        printf("CMS: No database opened. Use: OPEN <path>\n");
        return;
    }

    printf("\n%-8s  %-16s  %-24s  %-5s\n", "ID", "Name", "Programme", "Mark");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < db.count; i++) {
        printf("%-8d  %-16s  %-24s  %-5.1f\n",
               db.list[i].id,
               db.list[i].name,
               db.list[i].programme,
               db.list[i].mark);
    }
    printf("\n");
}

int main(void) {
    db.count = 0;
    db.isOpen = 0;
    db.path[0] = '\0';

    printf("Simple CMS (starter) — commands: OPEN <path> | SHOW ALL | EXIT\n");

    char input[512];
    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        trim_newline(input);

        // Parse command
        if (strncmp(input, "OPEN ", 5) == 0) {
            const char *path = input + 5;   // everything after "OPEN "
            if (strlen(path) == 0) {
                printf("CMS: Please provide a file path. Example: OPEN P1_1-CMS.txt\n");
            } else {
                cmd_open(path);
            }
        } else if (strcmp(input, "SHOW ALL") == 0) {
            cmd_show_all();
        } else if (strcmp(input, "EXIT") == 0) {
            printf("Goodbye!\n");
            break;
        } else if (strlen(input) == 0) {
            // ignore empty line
        } else {
            printf("CMS: Unknown command. Use: OPEN <path> | SHOW ALL | EXIT\n");
        }
    }
    return 0;
}
