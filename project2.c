#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Global limits */
#define MAX_STUDENTS 255
#define MAX_TEXT     50

/* Data model: Student */
typedef struct {
    int   id;
    char  name[MAX_TEXT];
    char  programme[MAX_TEXT];
    float mark;
} Student;

/* Data model: Database */
typedef struct {
    Student list[MAX_STUDENTS];
    int     count;
    int     isOpen;     /* 0 = not open, 1 = opened successfully */
    char    path[256];  /* last opened file path */
} Database;

/* Global database (keep your style) */
Database db;

/* Remove newline characters from a string (handles \n and \r) */
void trim_newline(char *s) {
    int n = (int)strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) {
        s[--n] = '\0';
    }
}

/* Parse a TAB-separated line into a Student.
   Returns 1 if successful, 0 otherwise. */
int parse_student_line(const char *line, Student *out) {
    if (!line || !out) return 0;

    /* Skip leading whitespace and reject headers/blank lines */
    const unsigned char *p = (const unsigned char *)line;
    while (*p && isspace(*p)) p++;
    if (!*p || !isdigit(*p)) return 0; /* require first non-space to be a digit */

    int   id;
    float mark;
    char  name[MAX_TEXT];
    char  programme[MAX_TEXT];

    /* Match MAX_TEXT=50 -> %49[...] to prevent overflow */
    if (sscanf((const char *)p, "%d\t%49[^\t]\t%49[^\t]\t%f",
               &id, name, programme, &mark) == 4) {
        out->id = id;
        strncpy(out->name, name, MAX_TEXT - 1);
        out->name[MAX_TEXT - 1] = '\0';
        strncpy(out->programme, programme, MAX_TEXT - 1);
        out->programme[MAX_TEXT - 1] = '\0';
        out->mark = mark;
        return 1;
    }
    return 0;
}

/* OPEN command: load data from file */
void cmd_open(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        printf("CMS: Could not open file: %s\n", path);
        return;
    }

    db.count  = 0;
    db.isOpen = 0;
    strncpy(db.path, path, sizeof(db.path) - 1);
    db.path[sizeof(db.path) - 1] = '\0';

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
        /* Non-parsable lines (headers/blank) are ignored */
    }
    fclose(fp);

    db.isOpen = 1;
    printf("CMS: OPEN complete. Loaded %d record(s) from %s\n", db.count, db.path);
}

/* SHOW ALL command: display all records */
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

/* ADDLINE command: add one TSV line directly */
void cmd_addline(const char *line) {
    if (!db.isOpen) {
        /* Allow adding even if no file opened */
        db.count = 0;
        db.isOpen = 1;
        db.path[0] = '\0';
    }

    if (db.count >= MAX_STUDENTS) {
        printf("CMS: Database full (MAX_STUDENTS=%d)\n", MAX_STUDENTS);
        return;
    }

    Student s;
    if (parse_student_line(line, &s)) {
        /* Optional: prevent duplicate IDs by checking existing ones */
        /* for (int i = 0; i < db.count; i++) if (db.list[i].id == s.id) { printf("CMS: ID %d already exists.\n", s.id); return; } */
        db.list[db.count++] = s;
        printf("CMS: Added line. Total records now: %d\n", db.count);
    } else {
        printf("CMS: Could not parse line. Make sure it's in format:\n");
        printf("ID<TAB>Name<TAB>Programme<TAB>Mark\n");
    }
}

/* HELP text */
void print_help(void) {
    printf("\nCommands:\n");
    printf("  OPEN <path>           Load a TAB-separated file into memory.\n");
    printf("                        Line format: ID<TAB>Name<TAB>Programme<TAB>Mark\n");
    printf("  SHOW ALL              Display all loaded records in a table.\n");
    printf("  ADDLINE <full_line>   Add one record by pasting a full TSV line.\n");
    printf("                        Example: ADDLINE 201\tTan Wei Ming\tAI\t88.5\n");
    printf("  HELP                  Show this command list.\n");
    printf("  EXIT                  Quit the program.\n\n");
}

/* Main program loop */
int main(void) {
    db.count = 0;
    db.isOpen = 0;
    db.path[0] = '\0';

    printf("Simple CMS (starter)\n");
    printf("Type HELP to see available commands.\n");

    char input[512];
    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        trim_newline(input);

        if (strncmp(input, "OPEN ", 5) == 0) {
            const char *path = input + 5;   /* everything after "OPEN " */
            if (strlen(path) == 0) {
                printf("CMS: Please provide a file path. Example: OPEN students.txt\n");
            } else {
                cmd_open(path);
            }

        } else if (strcmp(input, "SHOW ALL") == 0) {
            cmd_show_all();

        } else if (strncmp(input, "ADDLINE ", 8) == 0) {
            const char *line = input + 8;   /* the pasted TSV line */
            if (strlen(line) == 0) {
                printf("CMS: Usage: ADDLINE <ID\\tName\\tProgramme\\tMark>\n");
            } else {
                cmd_addline(line);
            }

        } else if (strcmp(input, "HELP") == 0) {
            print_help();

        } else if (strcmp(input, "EXIT") == 0) {
            printf("Goodbye!\n");
            break;

        } else if (strlen(input) == 0) {
            /* ignore empty line */
        } else {
            printf("CMS: Unknown command. Type HELP for a list of commands.\n");
        }
    }
    return 0;
}
