#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 20
#define NAME_LENGTH 50

// Function Prototypes
void inputRecords(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size);
void displayAll(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size);
void searchStudent(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size);
void updateMarks(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size);
void displayHighestScorer(int *ids, char names[][NAME_LENGTH], int *totals, float *averages, int size);
void displayLowestScorer(int *ids, char names[][NAME_LENGTH], int *totals, float *averages, int size);
void displayStatistics(int *totals, float *averages, int size);
void sortStudents(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size);

// Required Helper Functions using Pointer Arithmetic
int highest(int *marks, int size);
int lowest(int *marks, int size);
float class_average(int *marks, int size);
char calculateGrade(float avg);

int main() {
    // One-dimensional arrays to hold the student data
    int ids[MAX_STUDENTS] = {0};
    char names[MAX_STUDENTS][NAME_LENGTH] = {""};
    int assign_marks[MAX_STUDENTS] = {0};
    int midterm_marks[MAX_STUDENTS] = {0};
    int final_marks[MAX_STUDENTS] = {0};
    int total_marks[MAX_STUDENTS] = {0};
    float average_marks[MAX_STUDENTS] = {0.0f};

    int choice;
    int data_entered = 0; // Flag to ensure data is populated before operations

    do {
        printf("\n=========================================\n");
        printf("        STUDENT RECORD MANAGEMENT        \n");
        printf("=========================================\n");
        printf("1. Enter Student Records\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Marks\n");
        printf("5. Display Highest Scorer\n");
        printf("6. Display Lowest Scorer\n");
        printf("7. Display Statistics\n");
        printf("8. Sort Students by Total\n");
        printf("9. Exit\n");
        printf("Enter Choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                inputRecords(ids, names, assign_marks, midterm_marks, final_marks, total_marks, average_marks, MAX_STUDENTS);
                data_entered = 1;
                break;
            case 2:
                if (!data_entered) { printf("Please enter student records first (Option 1).\n"); break; }
                displayAll(ids, names, assign_marks, midterm_marks, final_marks, total_marks, average_marks, MAX_STUDENTS);
                break;
            case 3:
                if (!data_entered) { printf("Please enter student records first (Option 1).\n"); break; }
                searchStudent(ids, names, assign_marks, midterm_marks, final_marks, total_marks, average_marks, MAX_STUDENTS);
                break;
            case 4:
                if (!data_entered) { printf("Please enter student records first (Option 1).\n"); break; }
                updateMarks(ids, names, assign_marks, midterm_marks, final_marks, total_marks, average_marks, MAX_STUDENTS);
                break;
            case 5:
                if (!data_entered) { printf("Please enter student records first (Option 1).\n"); break; }
                displayHighestScorer(ids, names, total_marks, average_marks, MAX_STUDENTS);
                break;
            case 6:
                if (!data_entered) { printf("Please enter student records first (Option 1).\n"); break; }
                displayLowestScorer(ids, names, total_marks, average_marks, MAX_STUDENTS);
                break;
            case 7:
                if (!data_entered) { printf("Please enter student records first (Option 1).\n"); break; }
                displayStatistics(total_marks, average_marks, MAX_STUDENTS);
                break;
            case 8:
                if (!data_entered) { printf("Please enter student records first (Option 1).\n"); break; }
                sortStudents(ids, names, assign_marks, midterm_marks, final_marks, total_marks, average_marks, MAX_STUDENTS);
                break;
            case 9:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please pick a choice between 1 and 9.\n");
        }
    } while (choice != 9);

    return 0;
}

// Helper to deduce alphabetical grades
char calculateGrade(float avg) {
    if (avg >= 80.0f) return 'A';
    if (avg >= 70.0f) return 'B';
    if (avg >= 60.0f) return 'C';
    if (avg >= 50.0f) return 'D';
    return 'F';
}

// Part 1 & Part 2: Data Entry & Math Calculations
void inputRecords(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size) {
    for (int i = 0; i < size; i++) {
        printf("\n--- Entering Details for Student %d ---\n", i + 1);
        printf("Enter Student ID: ");
        scanf("%d", (ids + i));
        
        printf("Enter Student Name: ");
        scanf(" %49[^\n]", *(names + i)); // Reads strings with spaces safely via pointers

        printf("Enter Assignment Mark: ");
        scanf("%d", (assign + i));

        printf("Enter Midterm Mark: ");
        scanf("%d", (mid + i));

        printf("Enter Final Exam Mark: ");
        scanf("%d", (final_exam + i));

        // Automatic updates via pointer arithmetic
        *(totals + i) = *(assign + i) + *(mid + i) + *(final_exam + i);
        *(averages + i) = *(totals + i) / 3.0f;
    }
    printf("\nAll %d records registered successfully!\n", size);
}

// Part 2, 6, & 7: Print Manifest
void displayAll(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size) {
    printf("\n%-5s %-15s %-5s %-5s %-5s %-5s %-7s %-5s %-5s\n", 
           "ID", "Name", "Asgn", "Mid", "Fin", "Total", "Average", "Stat", "Grad");
    printf("-------------------------------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        float avg = *(averages + i);
        printf("%-5d %-15s %-5d %-5d %-5d %-5d %-7.2f %-5s %-5c\n",
               *(ids + i),
               *(names + i),
               *(assign + i),
               *(mid + i),
               *(final_exam + i),
               *(totals + i),
               avg,
               (avg >= 50.0f) ? "PASS" : "FAIL",
               calculateGrade(avg));
    }
}

// Part 4: Search Records via Pointers
void searchStudent(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size) {
    int search_id, found = 0;
    printf("\nEnter Student ID to search: ");
    scanf("%d", &search_id);

    for (int i = 0; i < size; i++) {
        if (*(ids + i) == search_id) {
            printf("\n--- Record Found ---\n");
            printf("Name: %s\n", *(names + i));
            printf("Assignment Mark: %d\n", *(assign + i));
            printf("Midterm Mark: %d\n", *(mid + i));
            printf("Final Exam Mark: %d\n", *(final_exam + i));
            printf("Total Marks: %d\n", *(totals + i));
            printf("Average Mark: %.2f\n", *(averages + i));
            printf("Status: %s | Grade: %c\n", (*(averages + i) >= 50.0f) ? "PASS" : "FAIL", calculateGrade(*(averages + i)));
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Student with ID %d not found.\n", search_id);
    }
}

// Part 5: Update Marks & Automatically Recalculate
void updateMarks(int *ids, char names[][NAME_LENGTH], int *assign, int *mid, int *final_exam, int *totals, float *averages, int size) {
    int search_id, found = 0;
    printf("\nEnter Student ID to update marks: ");
    scanf("%d", &search_id);

    for (int i = 0; i < size; i++) {
        if (*(ids + i) == search_id) {
            printf("Modifying marks for: %s\n", *(names + i));
            
            printf("Enter New Assignment Mark: ");
            scanf("%d", (assign + i));

            printf("Enter New Midterm Mark: ");
            scanf("%d", (mid + i));

            printf("Enter New Final Mark: ");
            scanf("%d", (final_exam + i));

            // Recalculations
            *(totals + i) = *(assign + i) + *(mid + i) + *(final_exam + i);
            *(averages + i) = *(totals + i) / 3.0f;

            printf("Marks updated and metrics re-calculated successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Student with ID %d not found.\n", search_id);
    }
}

// Part 3: Highlight Highest Scorer
void displayHighestScorer(int *ids, char names[][NAME_LENGTH], int *totals, float *averages, int size) {
    int high_idx = 0;
    int max_val = *totals;

    for (int i = 1; i < size; i++) {
        if (*(totals + i) > max_val) {
            max_val = *(totals + i);
            high_idx = i;
        }
    }
    printf("\n--- Highest Total Scorer ---\n");
    printf("ID: %d | Name: %s | Total: %d | Average: %.2f\n", 
           *(ids + high_idx), *(names + high_idx), *(totals + high_idx), *(averages + high_idx));
}

// Part 3: Highlight Lowest Scorer
void displayLowestScorer(int *ids, char names[][NAME_LENGTH], int *totals, float *averages, int size) {
    int low_idx = 0;
    int min_val = *totals;

    for (int i = 1; i < size; i++) {
        if (*(totals + i) < min_val) {
            min_val = *(totals + i);
            low_idx = i;
        }
    }
    printf("\n--- Lowest Total Scorer ---\n");
}