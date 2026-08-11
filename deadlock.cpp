#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

// Function to run the deadlock detection algorithm
void detect_deadlock(int num_processes, int num_resources,
    const vector<int>& total_resources,
    const vector<vector<int>>& allocation_matrix,
    const vector<vector<int>>& request_matrix) {

    // PART 1: Figuring out what is in the "Bank" (Available Resources)
    vector<int> available_resources(num_resources, 0);
    vector<int> allocated_sum(num_resources, 0);

    // Sum up all currently allocated resources
    for (int i = 0; i < num_processes; i++) {
        for (int j = 0; j < num_resources; j++) {
            allocated_sum[j] += allocation_matrix[i][j];
        }
    }

    // Subtract allocated from total to get available
    for (int j = 0; j < num_resources; j++) {
        available_resources[j] = total_resources[j] - allocated_sum[j];
    }

    // PART 2: Creating the Checklist (is_finished array)
    vector<bool> is_finished(num_processes, false);
    for (int i = 0; i < num_processes; i++) {
        bool holds_nothing = true;
        // Check if the process is holding 0 resources
        for (int j = 0; j < num_resources; j++) {
            if (allocation_matrix[i][j] != 0) {
                holds_nothing = false;
                break;
            }
        }
        // If it holds nothing, it cannot cause a deadlock, mark it true
        if (holds_nothing) {
            is_finished[i] = true;
        }
    }

    // PART 3 & 4: The Search Loop & Reclaiming Resources
    while (true) {
        bool process_found = false;

        for (int i = 0; i < num_processes; i++) {
            // Only check processes that are not finished
            if (!is_finished[i]) {
                bool can_finish = true;

                // Compare its requests against available resources
                for (int j = 0; j < num_resources; j++) {
                    if (request_matrix[i][j] > available_resources[j]) {
                        can_finish = false;
                        break;
                    }
                }

                // PART 4: If it can finish, reclaim its resources (Cash in)
                if (can_finish) {
                    for (int j = 0; j < num_resources; j++) {
                        available_resources[j] += allocation_matrix[i][j];
                    }
                    is_finished[i] = true;       // Mark as finished
                    process_found = true;        // Flag that we made progress
                    break;                       // Break inner loop to restart search from process 0
                }
            }
        }

        // If we checked every process and no one could finish, stop looping
        if (!process_found) {
            break;
        }
    }

    // PART 5: The Final Verdict
    vector<int> deadlocked_processes;
    for (int i = 0; i < num_processes; i++) {
        // Anyone still marked as 'false' is deadlocked
        if (!is_finished[i]) {
            deadlocked_processes.push_back(i);
        }
    }

    // Print the results
    if (!deadlocked_processes.empty()) {
        cout << "⚠️ RESULT: There is a DEADLOCK in the system.\n";
        cout << "Deadlocked processes IDs: ";
        for (int id : deadlocked_processes) {
            cout << id << " ";
        }
        cout << "\n";
    }
    else {
        cout << "✅ RESULT: No deadlock detected. The system is safe.\n";
    }
}

int main() {
    // Open the input file
    ifstream input_file("input.txt");
    if (!input_file.is_open()) {
        cerr << "Error: The file input.txt was not found.\n";
        return 1;
    }

    int num_processes, num_resources;

    // 1. Read number of processes and resources
    input_file >> num_processes >> num_resources;

    // 2. Read Total Resources vector
    vector<int> total_resources(num_resources);
    for (int i = 0; i < num_resources; i++) {
        input_file >> total_resources[i];
    }

    // 3. Read Allocation Matrix
    vector<vector<int>> allocation_matrix(num_processes, vector<int>(num_resources));
    for (int i = 0; i < num_processes; i++) {
        for (int j = 0; j < num_resources; j++) {
            input_file >> allocation_matrix[i][j];
        }
    }

    // 4. Read Request Matrix
    vector<vector<int>> request_matrix(num_processes, vector<int>(num_resources));
    for (int i = 0; i < num_processes; i++) {
        for (int j = 0; j < num_resources; j++) {
            input_file >> request_matrix[i][j];
        }
    }

    input_file.close(); // Always close your files!

    // Print initial read data
    cout << "Reading system state from file...\n";
    cout << "Number of Processes: " << num_processes << "\n";
    cout << "Number of Resources: " << num_resources << "\n\n";

    // Run the algorithm
    detect_deadlock(num_processes, num_resources, total_resources, allocation_matrix, request_matrix);

    return 0;
}