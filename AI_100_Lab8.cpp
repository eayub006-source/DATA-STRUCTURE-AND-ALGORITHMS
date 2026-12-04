#include <iostream>
using namespace std;

#define MAX 100

// ======================================================
// Task 1: Implement two stacks in one array
// ======================================================

const int MAX_TWO = 8;
int st1[MAX_TWO];
int top1 = -1;
int top2 = MAX_TWO;

void push1(int x)
{
    if (top1 + 1 == top2)
    {
        cout << "Stack Overflow" << endl;
    }
    else
    {
        st1[++top1] = x;
        cout << x << " pushed into Stack 1" << endl;
    }
}

void push2(int x)
{
    if (top1 + 1 == top2)
    {
        cout << "Stack Overflow" << endl;
    }
    else
    {
        st1[--top2] = x;
        cout << x << " pushed into Stack 2" << endl;
    }
}

void pop1()
{
    if (top1 == -1)
    {
        cout << "Stack 1 Underflow" << endl;
    }
    else
    {
        cout << st1[top1--] << " popped from Stack 1" << endl;
    }
}

void pop2()
{
    if (top2 == MAX_TWO)
    {
        cout << "Stack 2 Underflow" << endl;
    }
    else
    {
        cout << st1[top2++] << " popped from Stack 2" << endl;
    }
}

void displayTwoStacks()
{
    cout << "Stack 1: ";
    for (int i = 0; i <= top1; i++)
        cout << st1[i] << " ";

    cout << "\nStack 2: ";
    for (int i = top2; i < MAX_TWO; i++)
        cout << st1[i] << " ";

    cout << endl;
}

void runTask1()
{
    // Demonstration: both stacks share the same array.
    push1(10);
    push1(20);
    push1(30);

    push2(70);
    push2(60);

    push1(40);
    push1(50);
    push2(80);

    // All eight slots are now used. This push should report overflow.
    push1(90);

    displayTwoStacks();
}

// ======================================================
// Task 2: Tower of Hanoi using recursion
// ======================================================

void hanoi(int n, char from, char to, char via)
{
    if (n == 0)
        return;

    hanoi(n - 1, from, via, to);

    cout << "Move disk " << n
         << " from " << from
         << " to " << to << endl;

    hanoi(n - 1, via, to, from);
}

void runTask2()
{
    int n;
    cout << "Enter number of disks: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of disks" << endl;
        return;
    }

    hanoi(n, 'A', 'C', 'B');
}

// ======================================================
// Task 3: John's Bag using one extra stack
// ======================================================

int bag[MAX];
int extra[MAX];
int bagTop = -1;
int extraTop = -1;

void pushBag(int x)
{
    if (bagTop == MAX - 1)
    {
        cout << "Bag Overflow" << endl;
        return;
    }
    bag[++bagTop] = x;
}

void pushExtra(int x)
{
    if (extraTop == MAX - 1)
    {
        cout << "Extra Bag Overflow" << endl;
        return;
    }
    extra[++extraTop] = x;
}

int popBag()
{
    return bag[bagTop--];
}

int popExtra()
{
    return extra[extraTop--];
}

void runTask3()
{
    int n, x;

    cout << "Enter number of blocks (maximum " << MAX << "): ";
    cin >> n;

    if (n < 1 || n > MAX)
    {
        cout << "Invalid number of blocks" << endl;
        return;
    }

    cout << "Enter blocks in insertion order: ";
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        pushBag(x);
    }

    // Move all blocks from the original bag to the extra bag.
    while (bagTop != -1)
    {
        pushExtra(popBag());
    }

    // Pop the extra bag to restore the insertion order.
    cout << "Output: ";
    while (extraTop != -1)
    {
        cout << popExtra() << " ";
    }
    cout << endl;
}

// ======================================================
// Task 4: Decimal to binary using a stack
// ======================================================

int binaryStack[MAX];
int binaryTop = -1;

void pushBinary(int x)
{
    binaryStack[++binaryTop] = x;
}

int popBinary()
{
    return binaryStack[binaryTop--];
}

void runTask4()
{
    int n;

    cout << "Enter a positive decimal number: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Please enter a positive number" << endl;
        return;
    }

    // Store each remainder. Popping prints the bits in correct order.
    while (n > 0)
    {
        pushBinary(n % 2);
        n = n / 2;
    }

    cout << "Binary number: ";
    while (binaryTop != -1)
    {
        cout << popBinary();
    }
    cout << endl;
}

// ======================================================
// Task 5: Min Stack using a second stack
// ======================================================

int mainStack[MAX];
int minStack[MAX];
int mainTop = -1;
int minTop = -1;

void pushMinStack(int x)
{
    if (mainTop == MAX - 1)
    {
        cout << "Stack Overflow" << endl;
        return;
    }

    mainStack[++mainTop] = x;

    if (minTop == -1 || x < minStack[minTop])
        minStack[++minTop] = x;
    else
    {
        minStack[minTop + 1] = minStack[minTop];
        minTop++;
    }

    cout << x << " pushed into stack" << endl;
}

void popMinStack()
{
    if (mainTop == -1)
    {
        cout << "Stack Underflow" << endl;
        return;
    }

    cout << mainStack[mainTop--] << " popped from stack" << endl;
    minTop--;
}

void getMin()
{
    if (mainTop == -1)
    {
        cout << "Stack is empty" << endl;
    }
    else
    {
        cout << "Minimum element: " << minStack[minTop] << endl;
    }
}

void runTask5()
{
    pushMinStack(5);
    pushMinStack(3);
    pushMinStack(7);
    pushMinStack(2);

    getMin();

    popMinStack();

    getMin();
}

// ======================================================
// Main: Run one task at a time.
// Task 1 is active by default. Comment it and uncomment
// another task call when you want to run a different task.
// ======================================================

int main()
{
    runTask1();

    // runTask2();
    // runTask3();
    // runTask4();
    // runTask5();

    return 0;
}
