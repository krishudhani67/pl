
#include <iostream>
using namespace std;

class circularQueue {
    int arr[100];
    int front, rear, size;

public:
    circularQueue() {
        front = rear = -1;
        size = 100;
    }

    void enqueue(int value);
    int dequeue();
    bool isFull();
    bool isEmpty();
    void display();

    void RoundRobinScheduling(int process[], int n,int ArrivalTime[], int BurstTime[],int QuantumTime);
};

bool circularQueue::isEmpty() {
    return front == -1;
}

bool circularQueue::isFull() {
    return (rear + 1) % size == front;
}

void circularQueue::enqueue(int value) {
    if (isFull()) {
        cout << "Queue is Full!" << endl;
        return;
    }

    if (front == -1) {
        front = 0;
    }

    rear = (rear + 1) % size;
    arr[rear] = value;
}

int circularQueue::dequeue() {
    if (isEmpty()) {
        return -1;
    }

    int value = arr[front];

    if (front == rear) {
        front = rear = -1;
    } else {
        front = (front + 1) % size;
    }

    return value;
}

void circularQueue::display() {
    if (front == -1) {
        return;
    }

    int i = front;

    while (true) {
        cout << arr[i] << " ";

        if (i == rear) {
            break;
        }

        i = (i + 1) % size;
    }

    cout << endl;
}

void circularQueue::RoundRobinScheduling(int process[], int n, int ArrivalTime[],int BurstTime[], int QuantumTime) {

    int remaining[100];
    int completion[100];
    int time = 0;
    int completed = 0;
    int next = 0;

    for (int i = 0; i < n; i++) {
        remaining[i] = BurstTime[i];
        completion[i] = 0;
    }

    while (completed < n) {

        // Add processes that have arrived
        while (next < n && ArrivalTime[next] <= time) {
            if (remaining[next] > 0) {
                enqueue(next);
            }
            next++;
        }

        // If queue is empty, move time to next arrival
        if (isEmpty()) {
            if (next < n) {
                time = ArrivalTime[next];
            }
            continue;
        }

        int i = dequeue();
        int run;

        if (remaining[i] > QuantumTime) {
            run = QuantumTime;
        } else {
            run = remaining[i];
        }

        cout << "| P" << process[i] << " (" << time;

        time = time + run;
        remaining[i] = remaining[i] - run;

        cout << "-" << time << ") ";

        // Add newly arrived processes
        while (next < n && ArrivalTime[next] <= time) {
            if (remaining[next] > 0) {
                enqueue(next);
            }
            next++;
        }

        if (remaining[i] > 0) {
            enqueue(i);
        } else {
            completion[i] = time;
            completed++;
        }
    }

    cout << "|\n\n";

    cout << "Process\tAT\tBT\tCT\tTAT\tWT\n";

    int totalWaiting = 0;
    int totalTurnaround = 0;

    for (int i = 0; i < n; i++) {
        int turnaround = completion[i] - ArrivalTime[i];
        int waiting = turnaround - BurstTime[i];

        cout << "P" << process[i] << "\t"
             << ArrivalTime[i] << "\t"
             << BurstTime[i] << "\t"
             << completion[i] << "\t"
             << turnaround << "\t"
             << waiting << endl;

        totalWaiting = totalWaiting + waiting;
        totalTurnaround = totalTurnaround + turnaround;
    }

    cout << "\nAverage Waiting Time = "
         << (float)totalWaiting / n;

    cout << "\nAverage Turnaround Time = "
         << (float)totalTurnaround / n << endl;
}

int main() {
    circularQueue q;

    int n, quantum;
    int process[100], ArrivalTime[100], BurstTime[100];

    cout << "Enter number of processes: ";
    cin >> n;    

    if (n <= 0 || n > 100) {
        cout << "Invalid number of processes!";
        return 0;
    }

    for (int i = 0; i < n; i++) {
        process[i] = i + 1;

        cout << "Enter Arrival Time of Process "
             << process[i] << ": ";
        cin >> ArrivalTime[i];

        cout << "Enter Burst Time of Process "
             << process[i] << ": ";
        cin >> BurstTime[i];
    }

    cout << "Enter Time Quantum: ";
    cin >> quantum;

    if (quantum <= 0) {
        cout << "Time Quantum must be positive!";
        return 0;
    }

    q.RoundRobinScheduling(process, n, ArrivalTime,
                           BurstTime, quantum);

}
