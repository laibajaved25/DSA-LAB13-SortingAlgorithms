
#include <iostream>
#include <string>
using namespace std;

// Structure to store student information
struct Student {
    string name;
    int marks;
};

// Function to display students
void display(Student arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i].name << "\t" << arr[i].marks << endl;
    }
}

// Bubble Sort
void bubbleSort(Student arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;

            if (arr[j].marks < arr[j + 1].marks) {
                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }

    cout << "\nBubble Sort:\n";
    display(arr, n);
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

// Selection Sort
void selectionSort(Student arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;

        for (int j = i + 1; j < n; j++) {
            comparisons++;

            if (arr[j].marks > arr[maxIndex].marks) {
                maxIndex = j;
            }
        }

        if (maxIndex != i) {
            swap(arr[i], arr[maxIndex]);
            swaps++;
        }
    }

    cout << "\nSelection Sort:\n";
    display(arr, n);
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

// Insertion Sort
void insertionSort(Student arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int i = 1; i < n; i++) {
        int j = i;

        while (j > 0) {
            comparisons++;

            if (arr[j - 1].marks < arr[j].marks) {
                swap(arr[j - 1], arr[j]);
                swaps++;
                j--;
            }
            else {
                break;
            }
        }
    }

    cout << "\nInsertion Sort:\n";
    display(arr, n);
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

int main() {
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    Student original[100];
    Student bubble[100];
    Student selection[100];
    Student insertion[100];

    cout << "\nEnter student names and marks:\n";

    for (int i = 0; i < n; i++) {
        cin >> original[i].name >> original[i].marks;
    }

    // Create three separate copies
    for (int i = 0; i < n; i++) {
        bubble[i] = original[i];
        selection[i] = original[i];
        insertion[i] = original[i];
    }

    cout << "\nOriginal Student List:\n";
    display(original, n);

    bubbleSort(bubble, n);
    selectionSort(selection, n);
    insertionSort(insertion, n);

    cout << "\nConclusion:\n";
    cout << "All three algorithms sort students in descending order.\n";
    cout << "Selection Sort generally performs the least swaps.\n";
    cout << "Bubble Sort and Selection Sort perform the same number\n";
    cout << "of comparisons in this implementation.\n";
    cout << "Insertion Sort is preferred for small or nearly sorted data.\n";

    return 0;
}

