#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.txt"

typedef struct {
    int id;
    char name[64];
    char surname[64];
    char major[64];
    float gpa;
} Student;

Student *arr = NULL;
int n = 0;
int cap = 0;
int next_id = 1;

// --- input helpers ---

void clear_buf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void get_str(const char *msg, char *out, int size) {
    printf("%s", msg);
    if (fgets(out, size, stdin)) {
        size_t len = strlen(out);
        if (len > 0 && out[len - 1] == '\n') {
            out[len - 1] = '\0';
        } else {
            clear_buf();
        }
    }
}

int get_int(const char *msg, int *val) {
    char buf[64];
    char *end;
    printf("%s", msg);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;

    long res = strtol(buf, &end, 10);
    if (end == buf || (*end != '\n' && *end != '\0')) return 0;

    *val = (int)res;
    return 1;
}

int get_float(const char *msg, float *val) {
    char buf[64];
    char *end;
    printf("%s", msg);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;

    float res = strtof(buf, &end);
    if (end == buf || (*end != '\n' && *end != '\0')) return 0;

    *val = res;
    return 1;
}

// --- memory & file ---

int grow_arr(void) {
    if (n < cap) return 1;

    int new_cap = (cap == 0) ? 4 : cap * 2;
    Student *tmp = realloc(arr, new_cap * sizeof(Student));
    if (!tmp) {
        printf("Memory error!\n");
        return 0;
    }
    arr = tmp;
    cap = new_cap;
    return 1;
}

void load_file(void) {
    FILE *f = fopen(FILE_NAME, "r");
    if (!f) return;

    char line[256];
    Student s;

    while (fgets(line, sizeof(line), f)) {
        if (sscanf(line, "%d|%63[^|]|%63[^|]|%63[^|]|%f",
                   &s.id, s.name, s.surname, s.major, &s.gpa) == 5) {
            if (!grow_arr()) break;
            arr[n++] = s;
            if (s.id >= next_id) next_id = s.id + 1;
        }
    }
    fclose(f);
}

int save_all(void) {
    FILE *f = fopen(FILE_NAME, "w");
    if (!f) {
        printf("File open error!\n");
        return 0;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d|%s|%s|%s|%.2f\n",
                arr[i].id, arr[i].name, arr[i].surname, arr[i].major, arr[i].gpa);
    }
    fclose(f);
    return 1;
}

int append_one(Student *s) {
    FILE *f = fopen(FILE_NAME, "a");
    if (!f) {
        printf("File open error!\n");
        return 0;
    }
    fprintf(f, "%d|%s|%s|%s|%.2f\n", s->id, s->name, s->surname, s->major, s->gpa);
    fclose(f);
    return 1;
}

int find_id(int id) {
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) return i;
    }
    return -1;
}

// --- actions ---

void add_student(void) {
    if (!grow_arr()) return;

    Student s;
    s.id = next_id;
    while (find_id(s.id) != -1) s.id++;

    printf("\nNew student (ID: %d)\n", s.id);
    get_str("Name: ", s.name, sizeof(s.name));
    get_str("Surname: ", s.surname, sizeof(s.surname));
    get_str("Major: ", s.major, sizeof(s.major));

    while (!get_float("GPA (0.0 - 4.0): ", &s.gpa) || s.gpa < 0.0f || s.gpa > 4.0f) {
        printf("Wrong GPA, try again.\n");
    }

    if (append_one(&s)) {
        arr[n++] = s;
        next_id = s.id + 1;
        printf("Added!\n");
    }
}

void show_students(void) {
    if (n == 0) {
        printf("\nSistemde telebe tapilmadi.\n");
        return;
    }

    printf("\n%-5s | %-15s | %-15s | %-22s | %-5s\n", "ID", "Name", "Surname", "Major", "GPA");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d | %-15s | %-15s | %-22s | %-5.2f\n",
               arr[i].id, arr[i].name, arr[i].surname, arr[i].major, arr[i].gpa);
    }
}

void delete_student(void) {
    if (n == 0) {
        printf("\nSistemde telebe tapilmadi.\n");
        return;
    }

    int id;
    if (!get_int("\nID to delete: ", &id)) {
        printf("Wrong ID!\n");
        return;
    }

    int idx = find_id(id);
    if (idx == -1) {
        printf("Not found.\n");
        return;
    }

    for (int i = idx; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    n--;

    if (save_all()) {
        printf("Deleted!\n");
    }
}

void update_student(void) {
    if (n == 0) {
        printf("\nSistemde telebe tapilmadi.\n");
        return;
    }

    int id;
    if (!get_int("\nID to update: ", &id)) {
        printf("Wrong ID!\n");
        return;
    }

    int idx = find_id(id);
    if (idx == -1) {
        printf("Not found.\n");
        return;
    }

    Student *s = &arr[idx];
    char buf[64];

    printf("\nUpdating ID %d (press Enter to skip)\n", s->id);

    printf("Name [%s] -> ", s->name);
    get_str("New: ", buf, sizeof(buf));
    if (strlen(buf) > 0) strcpy(s->name, buf);

    printf("Surname [%s] -> ", s->surname);
    get_str("New: ", buf, sizeof(buf));
    if (strlen(buf) > 0) strcpy(s->surname, buf);

    printf("Major [%s] -> ", s->major);
    get_str("New: ", buf, sizeof(buf));
    if (strlen(buf) > 0) strcpy(s->major, buf);

    printf("GPA [%.2f] -> ", s->gpa);
    get_str("New: ", buf, sizeof(buf));
    if (strlen(buf) > 0) {
        char *end;
        float g = strtof(buf, &end);
        if (end != buf && *end == '\0' && g >= 0.0f && g <= 4.0f) {
            s->gpa = g;
        } else {
            printf("Wrong GPA, kept old value.\n");
        }
    }

    if (save_all()) {
        printf("Updated!\n");
    }
}

// --- main ---

int main(void) {
    load_file();

    int choice;
    while (1) {
        printf("\n1. Add student\n");
        printf("2. Delete student\n");
        printf("3. Show students\n");
        printf("4. Update student\n");
        printf("5. Exit\n");

        if (!get_int("Choice: ", &choice)) {
            printf("Enter a number 1-5!\n");
            continue;
        }

        if (choice == 1) add_student();
        else if (choice == 2) delete_student();
        else if (choice == 3) show_students();
        else if (choice == 4) update_student();
        else if (choice == 5) {
            free(arr);
            return 0;
        } else {
            printf("Wrong choice!\n");
        }
    }
}
