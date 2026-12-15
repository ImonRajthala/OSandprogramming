#include <stdio.h>

// Define the blueprint for a custom student record
struct Student {
    int id;             // 4 bytes
    char grade;         // 1 byte
    char name[50];      // 50 bytes
    char address[100];  // 100 bytes (1 byte of padding follows)
    float marks;        // 4 bytes
};

int main() {
    // 1. Create and initialize an array of student records
    struct Student students[] = {
        {101, 'A', "Ram Sharma", "Kathmandu, Nepal", 85.50f},
        {102, 'B', "Sita Thapa", "Pokhara, Nepal", 78.00f},
        {103, 'A', "Hari Adhikari", "Lalitpur, Nepal", 88.25f},
        {104, 'C', "Gita Karki", "Bhaktapur, Nepal", 64.50f},
        {105, 'A', "Bikash Gurung", "Butwal, Nepal", 91.00f},
        {106, 'B', "Anita Rai", "Dharan, Nepal", 74.75f},
        {107, 'B', "Suman Shrestha", "Biratnagar, Nepal", 79.50f},
        {108, 'A', "Puja Magar", "Hetauda, Nepal", 86.00f},
        {109, 'C', "Dipak Yadav", "Janakpur, Nepal", 61.25f},
        {110, 'A', "Nisha Tamang", "Chitwan, Nepal", 93.50f},
        {111, 'B', "Rajesh Bhandari", "Nepalgunj, Nepal", 72.00f}
    };
    int count = sizeof(students) / sizeof(students[0]);
    struct Student s1 = students[0];

    // 2. READ & WRITE OPERATIONS (Using the dot operator)
    printf("--- Student Details ---\n");
    printf("%-5s %-18s %-22s %-7s %s\n", "ID", "Name", "Address", "Marks", "Grade");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-18s %-22s %-7.2f %c\n", students[i].id, students[i].name,
               students[i].address, students[i].marks, students[i].grade);
    }
    printf("\n");

    // 3. Memory Architecture Proof
    printf("Size of int id:       %zu bytes\n", sizeof(s1.id));
    printf("Size of char grade:   %zu byte\n", sizeof(s1.grade));
    printf("Size of char name:    %zu bytes\n", sizeof(s1.name));
    printf("Size of char address: %zu bytes\n", sizeof(s1.address));
    printf("Size of float marks:  %zu bytes\n", sizeof(s1.marks));

    // 4 + 1 + 50 + 100 + 4 = 159 bytes, plus 1 byte of padding = 160
    printf("Total Struct Size: %zu bytes\n", sizeof(s1));

    return 0;
}
