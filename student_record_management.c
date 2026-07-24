#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 20
#define NAME_LENGTH 50

//Use pointer arithmetic for all array
void inputRecords(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size);
void displayAll(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size);
void displayHighestScorer(int *ids, char names[][NAME_LENGTH], int *totalMarks, float *averageMarks, int size);
void displayLowestScorer(int *ids, char names[][NAME_LENGTH], int *totalMarks, float *averageMarks, int size);
void displayStatistics(int *totalMarks, float *averageMarks, int size);
void sortStudents(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size);
char calculateGrade(float avg);

// Helper Functions
void inputMarks(int *marks, int size);
int highest(int *marks, int size);
int lowest(int *marks, int size);
float average(int *marks, int size);
void searchStudent(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size);
void updateMarks(int *marks, int size);
int findStudentIndex(int *ids, int size, int targetId);

// Main Function
int main() {
    // Arrays to hold student data
    int ids[MAX_STUDENTS] = {0};
    char names[MAX_STUDENTS][NAME_LENGTH] = {{0}};
    int assignmentMarks[MAX_STUDENTS] = {0};
    int midtermMarks[MAX_STUDENTS] = {0};
    int finalMarks[MAX_STUDENTS] = {0};
    int totalMarks[MAX_STUDENTS] = {0};
    float averageMarks[MAX_STUDENTS] = {0.0f};

    int choice;
    int data_entered = 0;


// Main Menu Loop
    do {
        printf(" STUDENT RECORDS\n");
        printf("===================\n");
        printf("1. Enter Records\n");
        printf("2. Show All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Marks\n");
        printf("5. Highest Scorer\n");
        printf("6. Lowest Scorer\n");
        printf("7. Statistics\n");
        printf("8. Sort by Total\n");
        printf("9. Exit\n");
        printf("Enter choice: ");

        // Input validation for choice
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                inputRecords(ids, names, assignmentMarks, midtermMarks, finalMarks, totalMarks, averageMarks, MAX_STUDENTS);
                data_entered = 1;
                break;
            case 2:
                if (!data_entered) {
                    printf("Please enter student records first (Option 1).\n");
                    break;
                }
                displayAll(ids, names, assignmentMarks, midtermMarks, finalMarks, totalMarks, averageMarks, MAX_STUDENTS);
                break;
            case 3:
                if (!data_entered) {
                    printf("Please enter student records first (Option 1).\n");
                    break;
                }
                searchStudent(ids, names, assignmentMarks, midtermMarks, finalMarks, totalMarks, averageMarks, MAX_STUDENTS);
                break;
            case 4:
                if (!data_entered) {
                    printf("Please enter student records first (Option 1).\n");
                    break;
                }
                {
                    int search_id;
                    int target = -1;
                    printf("\nEnter Student ID to update marks: ");
                    scanf("%d", &search_id);
                    target = findStudentIndex(ids, MAX_STUDENTS, search_id);
                    if (target != -1) {
                        printf("Modifying marks for: %s\n", *(names + target));
                        printf("Updating Assignment Mark -> ");
                        updateMarks(assignmentMarks + target, 1);
                        printf("Updating Midterm Mark -> ");
                        updateMarks(midtermMarks + target, 1);
                        printf("Updating Final Exam Mark -> ");
                        updateMarks(finalMarks + target, 1);


                        *(totalMarks + target) = *(assignmentMarks + target) + *(midtermMarks + target) + *(finalMarks + target);
                        *(averageMarks + target) = *(totalMarks + target) / 3.0f;
                        printf("Marks updated and metrics re-calculated successfully!\n");
                    } else {
                        printf("Student with ID %d not found.\n", search_id);
                    }
                }
                break;
            case 5:
                if (!data_entered) {
                    printf("Please enter student records first (Option 1).\n");
                    break;
                }
                displayHighestScorer(ids, names, totalMarks, averageMarks, MAX_STUDENTS);
                break;
            case 6:
                if (!data_entered) {
                    printf("Please enter student records first (Option 1).\n");
                    break;
                }
                displayLowestScorer(ids, names, totalMarks, averageMarks, MAX_STUDENTS);
                break;
            case 7:
                if (!data_entered) {
                    printf("Please enter student records first (Option 1).\n");
                    break;
                }
                displayStatistics(totalMarks, averageMarks, MAX_STUDENTS);
                break;
            case 8:
                if (!data_entered) {
                    printf("Please enter student records first (Option 1).\n");
                    break;
                }
                sortStudents(ids, names, assignmentMarks, midtermMarks, finalMarks, totalMarks, averageMarks, MAX_STUDENTS);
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


// Helper function to find the index of a student by ID
int findStudentIndex(int *ids, int size, int targetId) {
    for (int i = 0; i < size; ++i) {
        if (*(ids + i) == targetId) {
            return i;
        }
    }
    return -1;
}

// Helper function to retrieve input for a student
void inputMarks(int *marks, int size) {
    for (int i = 0; i < size; ++i) {
        scanf("%d", marks + i);
    }
}

// Helper function to search for highest and lowest marks
int highest(int *marks, int size) {
    int max_val = *(marks + 0);
    for (int i = 1; i < size; ++i) {
        if (*(marks + i) > max_val) {
            max_val = *(marks + i);
        }
    }
    return max_val;
}

int lowest(int *marks, int size) {
    int min_val = *(marks + 0);
    for (int i = 1; i < size; ++i) {
        if (*(marks + i) < min_val) {
            min_val = *(marks + i);
        }
    }
    return min_val;
}

// Helper function to calculate average marks
float average(int *marks, int size) {
    float total_sum = 0.0f;
    for (int i = 0; i < size; ++i) {
        total_sum += *(marks + i);
    }
    return (size > 0) ? (total_sum / size) : 0.0f;
}

// Function to search for a student by ID and display their details
void searchStudent(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size) {
    int search_id;
    int target_index = -1;

    printf("\nEnter Student ID to search: ");
    scanf("%d", &search_id);

    target_index = findStudentIndex(ids, size, search_id);
    if (target_index == -1) {
        printf("Student with ID %d not found.\n", search_id);
        return;
    }

    printf("\nStudent found\n");
    printf("Name: %s\n", *(names + target_index));
    printf("Assignment Mark: %d\n", *(assignmentMarks + target_index));
    printf("Midterm Mark: %d\n", *(midtermMarks + target_index));
    printf("Final Exam Mark: %d\n", *(finalExamMarks + target_index));
    printf("Total Marks: %d\n", *(totalMarks + target_index));
    printf("Average Mark: %.2f\n", *(averageMarks + target_index));
    printf("Status: %s | Grade: %c\n", (*(averageMarks + target_index) >= 50.0f) ? "PASS" : "FAIL", calculateGrade(*(averageMarks + target_index)));
}


// Helper function to update marks 
void updateMarks(int *marks, int size) {
    for (int i = 0; i < size; ++i) {
        printf("Enter Mark: ");
        scanf("%d", marks + i);
    }
}

// Helper function to calculate grade based on average marks
char calculateGrade(float avg) {
    if (avg >= 80.0f) return 'A';
    if (avg >= 70.0f) return 'B';
    if (avg >= 60.0f) return 'C';
    if (avg >= 50.0f) return 'D';
    return 'F';
}


// Function to input student records
void inputRecords(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size) {
    for (int i = 0; i < size; ++i) {
        printf("\nStudent %d\n", i + 1);
        printf("Enter Student ID: ");
        scanf("%d", ids + i);

        printf("Enter Student Name: ");
        scanf(" %49[^\n]", *(names + i));

        printf("Enter Assignment Mark: ");
        inputMarks(assignmentMarks + i, 1);
        printf("Enter Midterm Mark: ");
        inputMarks(midtermMarks + i, 1);
        printf("Enter Final Exam Mark: ");
        inputMarks(finalExamMarks + i, 1);

        *(totalMarks + i) = *(assignmentMarks + i) + *(midtermMarks + i) + *(finalExamMarks + i);
        *(averageMarks + i) = *(totalMarks + i) / 3.0f;
    }

    printf("\nAll %d records entered\n", size);
}


// Function to display all student records
void displayAll(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size) {
    printf("\n%-5s %-15s %-5s %-5s %-5s %-5s %-7s %-5s %-5s\n", "ID", "Name", "Asgn", "Mid", "Fin", "Total", "Average", "Stat", "Grad");
    printf("-------------------------------------------------------------------------\n");

    for (int i = 0; i < size; ++i) {
        float avg = *(averageMarks + i);
        printf("%-5d %-15s %-5d %-5d %-5d %-5d %-7.2f %-5s %-5c\n",
               *(ids + i),
               *(names + i),
               *(assignmentMarks + i),
               *(midtermMarks + i),
               *(finalExamMarks + i),
               *(totalMarks + i),
               avg,
               (avg >= 50.0f) ? "PASS" : "FAIL",
               calculateGrade(avg));
    }
}

// Function to display the highest scorer based on total and average marks
void displayHighestScorer(int *ids, char names[][NAME_LENGTH], int *totalMarks, float *averageMarks, int size) {
    int high_total_idx = 0;
    int high_avg_idx = 0;
    int max_total = *(totalMarks + 0);
    float max_avg = *(averageMarks + 0);

    for (int i = 1; i < size; ++i) {
        if (*(totalMarks + i) > max_total) {
            max_total = *(totalMarks + i);
            high_total_idx = i;
        }
        if (*(averageMarks + i) > max_avg) {
            max_avg = *(averageMarks + i);
            high_avg_idx = i;
        }
    }

    printf("\n--- Highest Total Scorer ---\n");
    printf("ID: %d | Name: %s | Total: %d | Average: %.2f\n",
           *(ids + high_total_idx),
           *(names + high_total_idx),
           *(totalMarks + high_total_idx),
           *(averageMarks + high_total_idx));

    printf("\n--- Highest Average Scorer ---\n");
    printf("ID: %d | Name: %s | Total: %d | Average: %.2f\n",
           *(ids + high_avg_idx),
           *(names + high_avg_idx),
           *(totalMarks + high_avg_idx),
           *(averageMarks + high_avg_idx));
}

// Function to display the lowest scorer based on total and average marks
void displayLowestScorer(int *ids, char names[][NAME_LENGTH], int *totalMarks, float *averageMarks, int size) {
    int low_total_idx = 0;
    int low_avg_idx = 0;
    int min_total = *(totalMarks + 0);
    float min_avg = *(averageMarks + 0);

    for (int i = 1; i < size; ++i) {
        if (*(totalMarks + i) < min_total) {
            min_total = *(totalMarks + i);
            low_total_idx = i;
        }
        if (*(averageMarks + i) < min_avg) {
            min_avg = *(averageMarks + i);
            low_avg_idx = i;
        }
    }

    printf("\n--- Lowest Total Scorer ---\n");
    printf("ID: %d | Name: %s | Total: %d | Average: %.2f\n",
           *(ids + low_total_idx),
           *(names + low_total_idx),
           *(totalMarks + low_total_idx),
           *(averageMarks + low_total_idx));

    printf("\n--- Lowest Average Scorer ---\n");
    printf("ID: %d | Name: %s | Total: %d | Average: %.2f\n",
           *(ids + low_avg_idx),
           *(names + low_avg_idx),
           *(totalMarks + low_avg_idx),
           *(averageMarks + low_avg_idx));
}

// Function to display class statistics including pass/fail counts and grade distribution
void displayStatistics(int *totalMarks, float *averageMarks, int size) {
    int passed = 0;
    int failed = 0;
    int a_count = 0, b_count = 0, c_count = 0, d_count = 0, f_count = 0;
    float cumulative_avg_sum = 0.0f;

    for (int i = 0; i < size; ++i) {
        float current_avg = *(averageMarks + i);
        cumulative_avg_sum += current_avg;
        if (current_avg >= 50.0f) {
            passed++;
        } else {
            failed++;
        }

        char grade = calculateGrade(current_avg);
        if (grade == 'A') {
            a_count++;
        } else if (grade == 'B') {
            b_count++;
        } else if (grade == 'C') {
            c_count++;
        } else if (grade == 'D') {
            d_count++;
        } else {
            f_count++;
        }
    }

    printf("\nCLASS STATISTICS\n");
    printf("Class Average Mark: %.2f\n", (size > 0) ? (cumulative_avg_sum / size) : 0.0f);
    printf("Highest Total Mark: %d\n", highest(totalMarks, size));
    printf("Lowest Total Mark:  %d\n", lowest(totalMarks, size));
    printf("Total Students Passed: %d\n", passed);
    printf("Total Students Failed: %d\n", failed);
    printf("Grade Distribution: A:%d, B:%d, C:%d, D:%d, F:%d\n", a_count, b_count, c_count, d_count, f_count);
}

// Function to sort students based on total marks in descending order
void sortStudents(int *ids, char names[][NAME_LENGTH], int *assignmentMarks, int *midtermMarks, int *finalExamMarks, int *totalMarks, float *averageMarks, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (*(totalMarks + j) < *(totalMarks + j + 1)) {
                int temp_id = *(ids + j);
                *(ids + j) = *(ids + j + 1);
                *(ids + j + 1) = temp_id;

                int temp_asgn = *(assignmentMarks + j);
                *(assignmentMarks + j) = *(assignmentMarks + j + 1);
                *(assignmentMarks + j + 1) = temp_asgn;

                int temp_mid = *(midtermMarks + j);
                *(midtermMarks + j) = *(midtermMarks + j + 1);
                *(midtermMarks + j + 1) = temp_mid;

                int temp_fin = *(finalExamMarks + j);
                *(finalExamMarks + j) = *(finalExamMarks + j + 1);
                *(finalExamMarks + j + 1) = temp_fin;

                int temp_total = *(totalMarks + j);
                *(totalMarks + j) = *(totalMarks + j + 1);
                *(totalMarks + j + 1) = temp_total;

                float temp_avg = *(averageMarks + j);
                *(averageMarks + j) = *(averageMarks + j + 1);
                *(averageMarks + j + 1) = temp_avg;

                char temp_name[NAME_LENGTH];
                strcpy(temp_name, *(names + j));
                strcpy(*(names + j), *(names + j + 1));
                strcpy(*(names + j + 1), temp_name);
            }
        }
    }

    printf("\nStudents sorted descending by total score successfully! Check option 2 to view details.\n");
}