#include <iostream>
#include <string>
using namespace std;

// ============================================================
// TASK 1: CIRCULAR QUEUE - PRINTER JOBS
// ============================================================

const int SIZE1 = 5;
int queue1[SIZE1];
int front1 = -1;
int rear1 = -1;

bool isEmpty1() {
    return front1 == -1;
}

bool isFull1() {
    return (rear1 + 1) % SIZE1 == front1;
}

void displayQueue1() {
    cout << "Index : ";
    for (int i = 0; i < SIZE1; i++) {
        cout << " " << i << "  ";
    }

    cout << "\nSlots : ";
    for (int i = 0; i < SIZE1; i++) {
        bool used = false;

        if (!isEmpty1()) {
            int count = (rear1 - front1 + SIZE1) % SIZE1 + 1;
            if ((i - front1 + SIZE1) % SIZE1 < count) {
                used = true;
            }
        }

        if (used) {
            cout << "[" << queue1[i] << "] ";
        } else {
            cout << "[ ]  ";
        }
    }

    cout << "\n       ";
    for (int i = 0; i < SIZE1; i++) {
        if (i == front1 && i == rear1) {
            cout << "F,R  ";
        } else if (i == front1) {
            cout << "F    ";
        } else if (i == rear1) {
            cout << "R    ";
        } else {
            cout << "     ";
        }
    }

    if (isEmpty1()) {
        cout << "\nQueue is empty.\n";
    } else {
        cout << "\nFront to Rear: ";
        int count = (rear1 - front1 + SIZE1) % SIZE1 + 1;
        for (int i = 0; i < count; i++) {
            cout << queue1[(front1 + i) % SIZE1] << " ";
        }
        cout << "\n";
    }
    cout << "----------------------------------\n";
}

void enqueue1(int value) {
    if (isFull1()) {
        cout << "Queue is FULL. Cannot insert " << value << ".\n";
        return;
    }

    if (isEmpty1()) {
        front1 = 0;
    }

    rear1 = (rear1 + 1) % SIZE1;
    queue1[rear1] = value;
    cout << "Inserted job " << value << " at index " << rear1 << ".\n";
}

void dequeue1() {
    if (isEmpty1()) {
        cout << "Queue is EMPTY. Nothing to delete.\n";
        return;
    }

    cout << "Deleted job " << queue1[front1] << " from index " << front1 << ".\n";

    if (front1 == rear1) {
        front1 = -1;
        rear1 = -1;
    } else {
        front1 = (front1 + 1) % SIZE1;
    }
}

void runTask1() {
    cout << "\nTASK 1: CIRCULAR QUEUE - PRINTER JOBS\n";
    front1 = -1;
    rear1 = -1;

    enqueue1(11); displayQueue1();
    enqueue1(22); displayQueue1();
    enqueue1(33); displayQueue1();
    enqueue1(44); displayQueue1();
    enqueue1(55); displayQueue1();

    dequeue1(); displayQueue1();
    dequeue1(); displayQueue1();

    enqueue1(66);
    cout << "NOTE: Rear wrapped around to index 0.\n";
    displayQueue1();

    enqueue1(77);
    cout << "NOTE: Rear wrapped around to index 1.\n";
    displayQueue1();

    enqueue1(88);
    displayQueue1();
}


// ============================================================
// TASK 2: CHECK WHETHER WORDS ARE PALINDROMES USING A DEQUE
// ============================================================

const int MAX_WORD = 100;
char wordDeque[MAX_WORD];
int wordFront;
int wordRear;

void insertWordRear(char ch) {
    wordDeque[++wordRear] = ch;
}

char deleteWordFront() {
    return wordDeque[wordFront++];
}

char deleteWordRear() {
    return wordDeque[wordRear--];
}

bool isPalindrome(string word) {
    wordFront = 0;
    wordRear = -1;

    // Insert every character at the rear.
    for (int i = 0; i < (int)word.length(); i++) {
        insertWordRear(word[i]);
    }

    // Compare and remove characters from both ends.
    while (wordFront < wordRear) {
        char first = deleteWordFront();
        char last = deleteWordRear();

        if (first != last) {
            return false;
        }
    }

    return true;
}

void runTask2() {
    cout << "\nTASK 2: PALINDROME CHECK USING A DEQUE\n";

    string words[4] = {"madam", "level", "hello", "noon"};

    for (int i = 0; i < 4; i++) {
        cout << words[i] << ": ";
        if (isPalindrome(words[i])) {
            cout << "Palindrome\n";
        } else {
            cout << "Not a palindrome\n";
        }
    }
}


// ============================================================
// TASK 3: PRIORITY QUEUE - PATIENTS
// Smaller priority number means higher priority.
// ============================================================

const int SIZE3 = 6;

struct Patient {
    int id;
    int priority;
};

Patient patients[SIZE3];
int patientCount = 0;

void insertPatient(int id, int priority) {
    if (patientCount == SIZE3) {
        cout << "Priority Queue is FULL.\n";
        return;
    }

    int i = patientCount - 1;

    // Move only lower-priority patients to the right.
    // Equal priorities keep their original arrival order.
    while (i >= 0 && patients[i].priority > priority) {
        patients[i + 1] = patients[i];
        i--;
    }

    patients[i + 1].id = id;
    patients[i + 1].priority = priority;
    patientCount++;
}

void displayPatients() {
    if (patientCount == 0) {
        cout << "Priority Queue is EMPTY.\n";
        return;
    }

    cout << "HIGH -> ";
    for (int i = 0; i < patientCount; i++) {
        cout << "[" << patients[i].id
             << " | P" << patients[i].priority << "] ";
    }
    cout << "<- LOW\n";
}

void treatPatient() {
    if (patientCount == 0) {
        cout << "No patients waiting.\n";
        return;
    }

    cout << "Treated patient " << patients[0].id
         << " (priority " << patients[0].priority << ").\n";

    for (int i = 0; i < patientCount - 1; i++) {
        patients[i] = patients[i + 1];
    }
    patientCount--;
}

void modifyPatientPriority(int id, int newPriority) {
    int position = -1;

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Patient not found.\n";
        return;
    }

    // Remove the patient from the current position.
    for (int i = position; i < patientCount - 1; i++) {
        patients[i] = patients[i + 1];
    }
    patientCount--;

    // Insert again so the queue remains sorted.
    insertPatient(id, newPriority);
    cout << "Priority of patient " << id
         << " changed to " << newPriority << ".\n";
}

void runTask3() {
    cout << "\nTASK 3: PRIORITY QUEUE - PATIENTS\n";
    patientCount = 0;

    insertPatient(101, 2); displayPatients();
    insertPatient(102, 3); displayPatients();
    insertPatient(103, 1); displayPatients();
    insertPatient(104, 2); displayPatients();
    insertPatient(105, 3); displayPatients();
    insertPatient(106, 1); displayPatients();

    cout << "\nTreating three patients:\n";
    treatPatient(); displayPatients();
    treatPatient(); displayPatients();
    treatPatient(); displayPatients();

    cout << "\nPromoting waiting patient 105 from priority 3 to 1:\n";
    modifyPatientPriority(105, 1);
    displayPatients();

    cout << "\nTreating the promoted patient:\n";
    treatPatient();
    displayPatients();

    cout << "NOTE: Patient 105 moved ahead because priority 1 is higher "
         << "than priorities 2 and 3.\n";
}


// ============================================================
// TASK 4: EXTRA FUNCTIONS FOR A CIRCULAR QUEUE
// ============================================================

const int SIZE4 = 5;
int queue4[SIZE4];
int front4 = -1;
int rear4 = -1;

bool isEmpty4() {
    return front4 == -1;
}

bool isFull4() {
    return (rear4 + 1) % SIZE4 == front4;
}

void enqueue4(int value) {
    if (isFull4()) {
        cout << "Queue is FULL.\n";
        return;
    }

    if (isEmpty4()) {
        front4 = 0;
    }

    rear4 = (rear4 + 1) % SIZE4;
    queue4[rear4] = value;
}

void dequeue4() {
    if (isEmpty4()) {
        cout << "Queue is EMPTY.\n";
        return;
    }

    cout << "Deleted: " << queue4[front4] << "\n";

    if (front4 == rear4) {
        front4 = -1;
        rear4 = -1;
    } else {
        front4 = (front4 + 1) % SIZE4;
    }
}

// Time Complexity: O(1) - reads the front element directly.
void peek4() {
    if (isEmpty4()) {
        cout << "Queue is EMPTY.\n";
    } else {
        cout << "Front element: " << queue4[front4] << "\n";
    }
}

// Time Complexity: O(1) - uses a fixed number of arithmetic operations.
int size4() {
    if (isEmpty4()) {
        return 0;
    }

    return (rear4 - front4 + SIZE4) % SIZE4 + 1;
}

// Time Complexity: O(n) - checks the queue elements one by one.
int search4(int value) {
    if (isEmpty4()) {
        return -1;
    }

    int count = size4();

    for (int i = 0; i < count; i++) {
        int index = (front4 + i) % SIZE4;
        if (queue4[index] == value) {
            return i + 1; // Position counted from the front.
        }
    }

    return -1;
}

void displayQueue4() {
    if (isEmpty4()) {
        cout << "Queue is EMPTY.\n";
        return;
    }

    cout << "Front -> ";
    int count = size4();

    for (int i = 0; i < count; i++) {
        cout << queue4[(front4 + i) % SIZE4] << " ";
    }
    cout << "<- Rear\n";
}

void runTask4() {
    cout << "\nTASK 4: PEEK, SIZE AND SEARCH\n";
    front4 = -1;
    rear4 = -1;

    enqueue4(10);
    enqueue4(20);
    enqueue4(30);
    enqueue4(40);

    displayQueue4();
    peek4();
    cout << "Size: " << size4() << "\n";

    int foundPosition = search4(30);
    if (foundPosition == -1) {
        cout << "30 was not found.\n";
    } else {
        cout << "30 found at position " << foundPosition
             << " from the front.\n";
    }

    int missingPosition = search4(99);
    if (missingPosition == -1) {
        cout << "99 was not found.\n";
    } else {
        cout << "99 found at position " << missingPosition << ".\n";
    }
}


// ============================================================
// TASK 5: USE ONE DEQUE AS A STACK AND AS A QUEUE
// ============================================================

const int SIZE5 = 5;
int deque5[SIZE5];
int front5 = 0;
int count5 = 0;

bool deque5Empty() {
    return count5 == 0;
}

bool deque5Full() {
    return count5 == SIZE5;
}

void insertRear5(int value) {
    if (deque5Full()) {
        cout << "Deque is FULL.\n";
        return;
    }

    int rear = (front5 + count5) % SIZE5;
    deque5[rear] = value;
    count5++;
}

int deleteFront5() {
    if (deque5Empty()) {
        cout << "Deque is EMPTY.\n";
        return -1;
    }

    int value = deque5[front5];
    front5 = (front5 + 1) % SIZE5;
    count5--;
    return value;
}

int deleteRear5() {
    if (deque5Empty()) {
        cout << "Deque is EMPTY.\n";
        return -1;
    }

    int rear = (front5 + count5 - 1) % SIZE5;
    int value = deque5[rear];
    count5--;
    return value;
}

void resetDeque5() {
    front5 = 0;
    count5 = 0;
}

void runTask5() {
    cout << "\nTASK 5: DEQUE AS STACK AND QUEUE\n";

    // Stack: insert and remove from the rear (LIFO).
    resetDeque5();
    insertRear5(1);
    insertRear5(2);
    insertRear5(3);

    cout << "Stack mode deletion order: ";
    while (!deque5Empty()) {
        cout << deleteRear5() << " ";
    }
    cout << "\n";

    // Queue: insert at rear and remove from front (FIFO).
    resetDeque5();
    insertRear5(1);
    insertRear5(2);
    insertRear5(3);

    cout << "Queue mode deletion order: ";
    while (!deque5Empty()) {
        cout << deleteFront5() << " ";
    }
    cout << "\n";

    cout << "\nComparison:\n";
    cout << "Stack mode removes the newest item first (LIFO).\n";
    cout << "Queue mode removes the oldest item first (FIFO).\n";
    cout << "Use a stack for undo or backtracking operations.\n";
    cout << "Use a queue for waiting lines and task scheduling.\n";
}


// ============================================================
// MAIN: Run one task at a time.
// Task 1 is active by default. Uncomment another task call
// and comment runTask1() when you want to run a different task.
// ============================================================

int main() {
    runTask1();       // Task 1 is active by default.

    // runTask2();    // Task 2: Palindrome using deque.
    // runTask3();    // Task 3: Priority queue for patients.
    // runTask4();    // Task 4: peek, size and search.
    // runTask5();    // Task 5: Deque as stack and queue.

    return 0;
}
