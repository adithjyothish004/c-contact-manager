#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "contacts.dat"
#define MAX_NAME 50
#define MAX_PHONE 20
#define MAX_EMAIL 50

typedef struct {
    int id;
    char name[MAX_NAME];
    char phone[MAX_PHONE];
    char email[MAX_EMAIL];
} Contact;

void strip_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int get_next_id(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 1;

    Contact c;
    int max_id = 0;
    while (fread(&c, sizeof(Contact), 1, fp) == 1) {
        if (c.id > max_id) max_id = c.id;
    }
    fclose(fp);
    return max_id + 1;
}

void add_contact(void) {
    Contact c;
    c.id = get_next_id();

    printf("\nEnter Name: ");
    fgets(c.name, MAX_NAME, stdin);
    strip_newline(c.name);

    printf("Enter Phone: ");
    fgets(c.phone, MAX_PHONE, stdin);
    strip_newline(c.phone);

    printf("Enter Email: ");
    fgets(c.email, MAX_EMAIL, stdin);
    strip_newline(c.email);

    FILE *fp = fopen(DATA_FILE, "ab");
    if (!fp) {
        perror("Failed to open data file");
        return;
    }

    fwrite(&c, sizeof(Contact), 1, fp);
    fclose(fp);
    printf("\nContact added successfully (ID: %d).\n", c.id);
}

void list_contacts(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("\nNo contacts found yet.\n");
        return;
    }

    Contact c;
    int count = 0;
    printf("\n%-5s %-22s %-18s %-25s\n", "ID", "NAME", "PHONE", "EMAIL");
    printf("----------------------------------------------------------------------\n");
    while (fread(&c, sizeof(Contact), 1, fp) == 1) {
        printf("%-5d %-22s %-18s %-25s\n", c.id, c.name, c.phone, c.email);
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("No contacts saved.\n");
    }
}

void search_contact(void) {
    char query[MAX_NAME];
    printf("\nEnter name to search: ");
    fgets(query, MAX_NAME, stdin);
    strip_newline(query);

    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("\nNo contacts file found.\n");
        return;
    }

    Contact c;
    int found = 0;
    while (fread(&c, sizeof(Contact), 1, fp) == 1) {
        if (strstr(c.name, query) != NULL) {
            printf("\n[ID: %d] %s | %s | %s\n", c.id, c.name, c.phone, c.email);
            found = 1;
        }
    }
    fclose(fp);

    if (!found) {
        printf("\nNo matching contacts found.\n");
    }
}

void delete_contact(void) {
    int target_id;
    printf("\nEnter Contact ID to delete: ");
    if (scanf("%d", &target_id) != 1) {
        clear_input_buffer();
        printf("Invalid ID.\n");
        return;
    }
    clear_input_buffer();

    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("\nNo contacts found.\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (!temp) {
        fclose(fp);
        perror("Failed to create temp file");
        return;
    }

    Contact c;
    int deleted = 0;
    while (fread(&c, sizeof(Contact), 1, fp) == 1) {
        if (c.id == target_id) {
            deleted = 1;
            continue;
        }
        fwrite(&c, sizeof(Contact), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(DATA_FILE);
    rename("temp.dat", DATA_FILE);

    if (deleted) {
        printf("\nContact ID %d deleted.\n", target_id);
    } else {
        printf("\nContact ID %d not found.\n", target_id);
    }
}

int main(void) {
    int choice;

    while (1) {
        printf("\n=== Contact Manager ===\n");
        printf("1. Add Contact\n");
        printf("2. List All Contacts\n");
        printf("3. Search Contact by Name\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Please enter a valid number.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: add_contact(); break;
            case 2: list_contacts(); break;
            case 3: search_contact(); break;
            case 4: delete_contact(); break;
            case 5: printf("Goodbye!\n"); return 0;
            default: printf("Invalid option. Try 1-5.\n");
        }
    }
}