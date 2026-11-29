#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PATIENTS 100
#define MAX_NAME 50
#define MAX_DISEASE 50
#define MAX_DOCTOR 50

#define FILE_NAME "hospital_records.dat"

typedef struct {
    int id;
    char name[MAX_NAME];
    int age;
    char disease[MAX_DISEASE];
    char doctor[MAX_DOCTOR];
    int severity;
    float treatment_cost;
} Patient;

int read_int(char message[], int min, int max) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error!\n");
            exit(1);
        }

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end == input || *end != '\0' ||
            value < min || value > max) {
            printf("Invalid input! Enter a value between %d and %d.\n",
                   min, max);
        } else {
            return (int)value;
        }
    }
}

void read_text(char message[], char text[], int size) {
    while (1) {
        printf("%s", message);

        if (fgets(text, size, stdin) == NULL) {
            printf("Input error!\n");
            exit(1);
        }

        text[strcspn(text, "\n")] = '\0';

        if (strlen(text) > 0) {
            return;
        }

        printf("Input cannot be empty!\n");
    }
}

float calculate_cost(int severity) {
    float cost;

    if (severity == 1) {
        cost = 500.0;
    }
    else if (severity == 2) {
        cost = 1500.0;
    }
    else {
        cost = 3000.0;
    }

    return cost;
}

const char *get_severity(int severity) {
    if (severity == 1)
        return "Mild";
    else if (severity == 2)
        return "Moderate";
    else
        return "Critical";
}

Patient *search_by_id(Patient patients[], int count, int id) {
    int i;

    for (i = 0; i < count; i++) {
        if (patients[i].id == id) {
            return &patients[i];
        }
    }

    return NULL;
}

int compare_names(char name1[], char name2[]) {
    int i = 0;

    while (name1[i] != '\0' && name2[i] != '\0') {
        if (tolower((unsigned char)name1[i]) !=
            tolower((unsigned char)name2[i])) {
            return 0;
        }
        i++;
    }

    return name1[i] == '\0' && name2[i] == '\0';
}

void enter_patient(Patient *p) {

    p->id = read_int("Enter Patient ID: ", 1, 1000000);

    read_text("Enter Patient Name: ",
              p->name, MAX_NAME);

    p->age = read_int("Enter Patient Age: ", 1, 120);

    read_text("Enter Disease: ",
              p->disease, MAX_DISEASE);

    read_text("Enter Doctor Name: ",
              p->doctor, MAX_DOCTOR);

    printf("\nSelect Patient Severity:\n");
    printf("1. Mild\n");
    printf("2. Moderate\n");
    printf("3. Critical\n");

    p->severity = read_int("Enter choice: ", 1, 3);

    p->treatment_cost = calculate_cost(p->severity);
}

void register_patient(Patient patients[], int *count) {
    int id;

    if (*count >= MAX_PATIENTS) {
        printf("Hospital record limit reached!\n");
        return;
    }

    printf("\n========== PATIENT REGISTRATION ==========\n");

    id = read_int("Enter Patient ID: ", 1, 1000000);

    if (search_by_id(patients, *count, id) != NULL) {
        printf("Patient ID already exists!\n");
        return;
    }

    patients[*count].id = id;

    read_text("Enter Patient Name: ",
              patients[*count].name, MAX_NAME);

    patients[*count].age =
        read_int("Enter Patient Age: ", 1, 120);

    read_text("Enter Disease: ",
              patients[*count].disease, MAX_DISEASE);

    read_text("Enter Doctor Name: ",
              patients[*count].doctor, MAX_DOCTOR);

    printf("\nSelect Patient Severity:\n");
    printf("1. Mild\n");
    printf("2. Moderate\n");
    printf("3. Critical\n");

    patients[*count].severity =
        read_int("Enter choice: ", 1, 3);

    patients[*count].treatment_cost =
        calculate_cost(patients[*count].severity);

    (*count)++;

    printf("\nPatient registered successfully!\n");
    printf("Treatment Cost: Rs. %.2f\n",
           patients[*count - 1].treatment_cost);
}

void display_patient(const Patient *p) {
    printf("\n========== PATIENT RECORD ==========\n");

    printf("Patient ID    : %d\n", p->id);
    printf("Patient Name  : %s\n", p->name);
    printf("Age           : %d\n", p->age);
    printf("Disease       : %s\n", p->disease);
    printf("Doctor        : %s\n", p->doctor);
    printf("Severity      : %s\n",
           get_severity(p->severity));
    printf("Treatment Cost: Rs. %.2f\n",
           p->treatment_cost);

    printf("====================================\n");
}

void display_all(Patient patients[], int count) {
    int i;

    if (count == 0) {
        printf("\nNo patient records available.\n");
        return;
    }

    printf("\n========== HOSPITAL PATIENT LIST ==========\n");

    printf("%-6s %-20s %-6s %-15s %-12s %-10s\n",
           "ID", "Name", "Age", "Disease",
           "Severity", "Cost");

    printf("---------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-6d %-20s %-6d %-15s %-12s Rs.%-7.2f\n",
               patients[i].id,
               patients[i].name,
               patients[i].age,
               patients[i].disease,
               get_severity(patients[i].severity),
               patients[i].treatment_cost);
    }

    printf("===============================================================\n");
}

void search_patient(Patient patients[], int count) {
    int id;
    Patient *found;

    id = read_int("Enter Patient ID to search: ", 1, 1000000);

    found = search_by_id(patients, count, id);

    if (found != NULL) {
        display_patient(found);
    }
    else {
        printf("Patient record not found!\n");
    }
}

void search_by_name(Patient patients[], int count) {
    char name[MAX_NAME];
    int i, found = 0;

    read_text("Enter Patient Name to search: ",
              name, MAX_NAME);

    for (i = 0; i < count; i++) {
        if (compare_names(patients[i].name, name)) {
            display_patient(&patients[i]);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Patient not found!\n");
    }
}

void update_patient(Patient patients[], int count) {
    int id;
    Patient *p;

    id = read_int("Enter Patient ID to update: ", 1, 1000000);

    p = search_by_id(patients, count, id);

    if (p == NULL) {
        printf("Patient record not found!\n");
        return;
    }

    printf("\nEnter Updated Details:\n");

    read_text("Enter Patient Name: ",
              p->name, MAX_NAME);

    p->age = read_int("Enter Patient Age: ", 1, 120);

    read_text("Enter Disease: ",
              p->disease, MAX_DISEASE);

    read_text("Enter Doctor Name: ",
              p->doctor, MAX_DOCTOR);

    printf("\nSelect Updated Severity:\n");
    printf("1. Mild\n");
    printf("2. Moderate\n");
    printf("3. Critical\n");

    p->severity = read_int("Enter choice: ", 1, 3);

    p->treatment_cost = calculate_cost(p->severity);

    printf("\nPatient record updated successfully!\n");
}

void hospital_report(Patient patients[], int count) {
    int i;
    int mild = 0, moderate = 0, critical = 0;
    float total_cost = 0.0;

    if (count == 0) {
        printf("\nNo records available for report.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        total_cost += patients[i].treatment_cost;

        if (patients[i].severity == 1)
            mild++;
        else if (patients[i].severity == 2)
            moderate++;
        else
            critical++;
    }

    printf("\n========== HOSPITAL SUMMARY REPORT ==========\n");

    printf("Total Patients       : %d\n", count);
    printf("Mild Cases           : %d\n", mild);
    printf("Moderate Cases       : %d\n", moderate);
    printf("Critical Cases       : %d\n", critical);

    printf("Total Treatment Cost : Rs. %.2f\n", total_cost);

    printf("==============================================\n");
}

void save_to_file(Patient patients[], int count) {
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("Unable to open file for saving!\n");
        return;
    }

    if (fwrite(&count, sizeof(int), 1, fp) != 1) {
        printf("Error saving patient count!\n");
        fclose(fp);
        return;
    }

    if (count > 0 &&
        fwrite(patients, sizeof(Patient), count, fp)
        != (size_t)count) {
        printf("Error saving patient records!\n");
        fclose(fp);
        return;
    }

    fclose(fp);

    printf("Patient records saved successfully!\n");
}

void load_from_file(Patient patients[], int *count) {
    FILE *fp = fopen(FILE_NAME, "rb");
    int stored_count;

    *count = 0;

    if (fp == NULL) {
        printf("No previous records found. Starting fresh.\n");
        return;
    }

    if (fread(&stored_count, sizeof(int), 1, fp) != 1) {
        printf("Invalid file. Starting with empty records.\n");
        fclose(fp);
        return;
    }

    if (stored_count < 0 || stored_count > MAX_PATIENTS) {
        printf("Invalid patient count in file!\n");
        fclose(fp);
        return;
    }

    if (stored_count > 0 &&
        fread(patients, sizeof(Patient), stored_count, fp)
        != (size_t)stored_count) {
        printf("Incomplete patient records!\n");
        fclose(fp);
        return;
    }

    *count = stored_count;

    fclose(fp);

    printf("%d patient record(s) loaded successfully!\n", *count);
}

int main(void) {
    Patient *patients;
    int count = 0;
    int choice;

    patients = malloc(MAX_PATIENTS * sizeof(Patient));

    if (patients == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    load_from_file(patients, &count);

    do {
        printf("\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n");

        printf("1. Register Patient\n");
        printf("2. View All Patients\n");
        printf("3. Search Patient by ID\n");
        printf("4. Search Patient by Name\n");
        printf("5. Update Patient Record\n");
        printf("6. Hospital Summary Report\n");
        printf("7. Save Records\n");
        printf("8. Exit\n");

        printf("================================================\n");

        choice = read_int("Enter your choice: ", 1, 8);

        switch (choice) {
            case 1:
                register_patient(patients, &count);
                break;

            case 2:
                display_all(patients, count);
                break;

            case 3:
                search_patient(patients, count);
                break;

            case 4:
                search_by_name(patients, count);
                break;

            case 5:
                update_patient(patients, count);
                break;

            case 6:
                hospital_report(patients, count);
                break;

            case 7:
                save_to_file(patients, count);
                break;

            case 8:
                save_to_file(patients, count);
                printf("\nThank you for using Hospital Management System!\n");
                break;
        }

    } while (choice != 8);

    free(patients);
    patients = NULL;

    printf("Memory freed successfully.\n");

    return 0;
}