#include <iostream>
#include <string>

struct Student {
    std::string lastName;
    std::string group;
    int grades[5];
};

void addStudent(Student*& arr, int& size) {
    Student* newArr = new Student[size + 1];
    for (int i = 0; i < size; ++i) {
        newArr[i] = arr[i];
    }

    std::cout << "Введіть прізвище: ";
    std::cin >> newArr[size].lastName;
    std::cout << "Введіть групу: ";
    std::cin >> newArr[size].group;
    std::cout << "Введіть 5 оцінок: ";
    for (int i = 0; i < 5; ++i) {
        std::cin >> newArr[size].grades[i];
    }

    delete[] arr;
    arr = newArr;
    size++;
}

void printExcellentStudents(const Student* arr, int size) {
    std::cout << "\n--- Список відмінників (>75% оцінок 5) ---\n";
    bool found = false;
    for (int i = 0; i < size; ++i) {
        int count5 = 0;
        for (int j = 0; j < 5; ++j) {
            if (arr[i].grades[j] == 5) {
                count5++;
            }
        }
        if (count5 >= 4) {
            std::cout << arr[i].lastName << " (Група: " << arr[i].group << ")\n";
            found = true;
        }
    }
    if (!found) std::cout << "Відмінників не знайдено.\n";
}

void printFailingStudents(const Student* arr, int size) {
    std::cout << "\n--- Список двієчників (>50% оцінок 2 і 3) ---\n";
    bool found = false;
    for (int i = 0; i < size; ++i) {
        int countBad = 0;
        for (int j = 0; j < 5; ++j) {
            if (arr[i].grades[j] == 2 || arr[i].grades[j] == 3) {
                countBad++;
            }
        }
        if (countBad >= 3) {
            std::cout << arr[i].lastName << " (Група: " << arr[i].group << ")\n";
            found = true;
        }
    }
    if (!found) std::cout << "Двієчників не знайдено.\n";
}

int main() {
    system("chcp 1251>null");

    int size = 0;
    Student* students = nullptr;
    int choice;

    do {
        std::cout << "\n1. Додати студента\n";
        std::cout << "2. Вивести відмінників\n";
        std::cout << "3. Вивести двієчників\n";
        std::cout << "4. Вихід\n";
        std::cout << "Оберіть дію: ";
        std::cin >> choice;

        if (choice == 1) {
            addStudent(students, size);
        }
        else if (choice == 2) {
            printExcellentStudents(students, size);
        }
        else if (choice == 3) {
            printFailingStudents(students, size);
        }
    } while (choice != 4);

    delete[] students;
    return 0;
}
