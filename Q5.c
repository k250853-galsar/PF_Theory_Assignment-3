#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_BATCH_LENGTH 20
#define MAX_MEMBERSHIP_LENGTH 10
#define DATE_LENGTH 11
#define INITIAL_CAPACITY 10

typedef struct {
    int studentID;
    char name[MAX_NAME_LENGTH];
    char batch[MAX_BATCH_LENGTH];
    char membershipType[MAX_MEMBERSHIP_LENGTH];
    char registrationDate[DATE_LENGTH];
    char dateOfBirth[DATE_LENGTH];
    char interest[MAX_MEMBERSHIP_LENGTH];
} Student;

typedef struct {
    Student *students;
    int count;
    int capacity;
} Database;

void initializeDatabase(Database *db);
int loadDatabase(Database *db, const char *filename);
int saveDatabase(Database *db, const char *filename);
int addStudent(Database *db, Student s, const char *filename);
int updateStudent(Database *db, int studentID);
int deleteStudent(Database *db, int studentID, const char *filename);
void displayAllStudents(Database *db);
void generateBatchReport(Database *db, const char *batch);
int isStudentIDUnique(Database *db, int studentID);
void expandDatabase(Database *db);

void initializeDatabase(Database *db) {
    db->capacity = INITIAL_CAPACITY;
    db->count = 0;
    db->students = malloc(db->capacity * sizeof(Student));
    
    if (db->students == NULL) {
        fprintf(stderr, "Memory allocation failed for database\n");
        exit(EXIT_FAILURE);
    }
}

void expandDatabase(Database *db) {
    int newCapacity = db->capacity * 2;
    Student *newStudents = realloc(db->students, newCapacity * sizeof(Student));
    
    if (newStudents == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        return;
    }
    
    db->students = newStudents;
    db->capacity = newCapacity;
    printf("Database capacity expanded to %d\n", newCapacity);
}

int loadDatabase(Database *db, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("No existing database file found. Starting with empty database.\n");
        return 0;
    }
    
    db->count = 0;
    
    Student student;
    while (fread(&student, sizeof(Student), 1, file) == 1) {
        if (db->count >= db->capacity) {
            expandDatabase(db);
        }
        db->students[db->count++] = student;
    }
    
    fclose(file);
    printf("Loaded %d student records from %s\n", db->count, filename);
    return 1;
}

int saveDatabase(Database *db, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: Cannot open file %s for writing\n", filename);
        return 0;
    }
    
    int written = fwrite(db->students, sizeof(Student), db->count, file);
    fclose(file);
    
    if (written != db->count) {
        fprintf(stderr, "Error: Failed to write all records to file\n");
        return 0;
    }
    
    printf("Saved %d student records to %s\n", db->count, filename);
    return 1;
}

int isStudentIDUnique(Database *db, int studentID) {
    for (int i = 0; i < db->count; i++) {
        if (db->students[i].studentID == studentID) {
            return 0;
        }
    }
    return 1;
}

int addStudent(Database *db, Student s, const char *filename) {
    if (!isStudentIDUnique(db, s.studentID)) {
        printf("Error: Student ID %d already exists!\n", s.studentID);
        return 0;
    }
    
    if (db->count >= db->capacity) {
        expandDatabase(db);
    }
    
    db->students[db->count++] = s;
    
    return saveDatabase(db, filename);
}

int updateStudent(Database *db, int studentID) {
    for (int i = 0; i < db->count; i++) {
        if (db->students[i].studentID == studentID) {
            printf("Updating student with ID %d\n", studentID);
            printf("Current batch: %s\n", db->students[i].batch);
            printf("Current membership: %s\n", db->students[i].membershipType);
            
            printf("Enter new batch (CS/SE/Cyber Security/AI): ");
            fgets(db->students[i].batch, MAX_BATCH_LENGTH, stdin);
            db->students[i].batch[strcspn(db->students[i].batch, "\n")] = 0;
            
            printf("Enter new membership type (IEEE/ACM/Both): ");
            fgets(db->students[i].membershipType, MAX_MEMBERSHIP_LENGTH, stdin);
            db->students[i].membershipType[strcspn(db->students[i].membershipType, "\n")] = 0;
            
            printf("Student record updated successfully!\n");
            return 1;
        }
    }
    
    printf("Error: Student with ID %d not found!\n", studentID);
    return 0;
}

int deleteStudent(Database *db, int studentID, const char *filename) {
    for (int i = 0; i < db->count; i++) {
        if (db->students[i].studentID == studentID) {
            for (int j = i; j < db->count - 1; j++) {
                db->students[j] = db->students[j + 1];
            }
            db->count--;
            
            saveDatabase(db, filename);
            printf("Student with ID %d deleted successfully!\n", studentID);
            return 1;
        }
    }
    
    printf("Error: Student with ID %d not found!\n", studentID);
    return 0;
}

void displayAllStudents(Database *db) {
    if (db->count == 0) {
        printf("No student records found.\n");
        return;
    }
    
    printf("\n=== ALL STUDENT RECORDS (%d students) ===\n", db->count);
    printf("+-----+----------+----------------------+-------------+-------------+-------------+-------------+\n");
    printf("| No. |    ID    | Name                 | Batch       | Membership  | Reg Date    | DOB         |\n");
    printf("+-----+----------+----------------------+-------------+-------------+-------------+-------------+\n");
    
    for (int i = 0; i < db->count; i++) {
        printf("| %-3d | %-8d | %-20s | %-11s | %-11s | %-11s | %-11s |\n", 
               i + 1, db->students[i].studentID, db->students[i].name, 
               db->students[i].batch, db->students[i].membershipType,
               db->students[i].registrationDate, db->students[i].dateOfBirth);
    }
    printf("+-----+----------+----------------------+-------------+-------------+-------------+-------------+\n");
}

void generateBatchReport(Database *db, const char *batch) {
    printf("\n=== BATCH REPORT: %s ===\n", batch);
    printf("+-----+----------+----------------------+-------------+-------------+\n");
    printf("| No. |    ID    | Name                 | Membership  | Interest    |\n");
    printf("+-----+----------+----------------------+-------------+-------------+\n");
    
    int count = 0;
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->students[i].batch, batch) == 0) {
            printf("| %-3d | %-8d | %-20s | %-11s | %-11s |\n", 
                   ++count, db->students[i].studentID, db->students[i].name,
                   db->students[i].membershipType, db->students[i].interest);
        }
    }
    
    if (count == 0) {
        printf("| No students found in batch %-30s |\n", batch);
    }
    printf("+-----+----------+----------------------+-------------+-------------+\n");
    printf("Total students in %s batch: %d\n", batch, count);
}

void freeDatabase(Database *db) {
    free(db->students);
    db->students = NULL;
    db->count = 0;
    db->capacity = 0;
}

Student getStudentInput() {
    Student s;
    
    printf("Enter Student ID: ");
    scanf("%d", &s.studentID);
    getchar();
    
    printf("Enter Full Name: ");
    fgets(s.name, MAX_NAME_LENGTH, stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    fgets(s.batch, MAX_BATCH_LENGTH, stdin);
    s.batch[strcspn(s.batch, "\n")] = 0;
    
    printf("Enter Membership Type (IEEE/ACM/Both): ");
    fgets(s.membershipType, MAX_MEMBERSHIP_LENGTH, stdin);
    s.membershipType[strcspn(s.membershipType, "\n")] = 0;
    
    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets(s.registrationDate, DATE_LENGTH, stdin);
    s.registrationDate[strcspn(s.registrationDate, "\n")] = 0;
    
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    getchar();
    fgets(s.dateOfBirth, DATE_LENGTH, stdin);
    s.dateOfBirth[strcspn(s.dateOfBirth, "\n")] = 0;
    
    printf("Enter Interest (IEEE/ACM/Both): ");
    getchar();
    fgets(s.interest, MAX_MEMBERSHIP_LENGTH, stdin);
    s.interest[strcspn(s.interest, "\n")] = 0;
    
    return s;
}

int main() {
    Database db;
    const char *filename = "members.dat";
    
    initializeDatabase(&db);
    loadDatabase(&db, filename);
    
    int choice;
    int studentID;
    char batch[MAX_BATCH_LENGTH];
    
    printf("=== IEEE/ACM MEMBERSHIP REGISTRATION MANAGER ===\n");
    
    do {
        printf("\nMenu:\n");
        printf("1. Register new student\n");
        printf("2. Update student information\n");
        printf("3. Delete student registration\n");
        printf("4. View all registrations\n");
        printf("5. Generate batch-wise report\n");
        printf("6. Save database\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1: {
                Student newStudent = getStudentInput();
                if (addStudent(&db, newStudent, filename)) {
                    printf("Student registered successfully!\n");
                } else {
                    printf("Failed to register student!\n");
                }
                break;
            }
                
            case 2:
                printf("Enter Student ID to update: ");
                scanf("%d", &studentID);
                getchar();
                updateStudent(&db, studentID);
                break;
                
            case 3:
                printf("Enter Student ID to delete: ");
                scanf("%d", &studentID);
                getchar();
                deleteStudent(&db, studentID, filename);
                break;
                
            case 4:
                displayAllStudents(&db);
                break;
                
            case 5:
                printf("Enter batch (CS/SE/Cyber Security/AI): ");
                fgets(batch, MAX_BATCH_LENGTH, stdin);
                batch[strcspn(batch, "\n")] = 0;
                generateBatchReport(&db, batch);
                break;
                
            case 6:
                saveDatabase(&db, filename);
                break;
                
            case 0:
                printf("Exiting...\n");
                saveDatabase(&db, filename);
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);
    
    freeDatabase(&db);
    return 0;
}
