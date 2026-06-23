#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;


class Task {
private:
    string id;
    int burst_time;
    vector<string> memory_blocks;

public:
    Task(string i, int b, vector<string> m) {
        id = i;
        burst_time = b;
        memory_blocks = m;
    }

    string getId() { return id; }
    int getBurstTime() { return burst_time; }
    vector<string> getMemoryBlocks() { return memory_blocks; }
};


class Cache {
private:
    string name;
    int capacity;
    int latency;
    vector<string> blocks;

public:
    Cache(string n, int cap, int lat) {
        name = n;
        capacity = cap;
        latency = lat;
    }

    bool contains(string mem_id) {
        for (int i = 0; i < blocks.size(); i++) {
            if (blocks[i] == mem_id) return true;
        }
        return false;
    }

    void addBlock(string mem_id) {
        if (blocks.size() == capacity) {
            blocks.erase(blocks.begin()); 
        }
        blocks.push_back(mem_id);
    }

    int getLatency() { return latency; }
    
    void printState() {
        cout << name << ": [";
        for (int i = 0; i < blocks.size(); i++) {
            cout << blocks[i] << (i == blocks.size() - 1 ? "" : ", ");
        }
        cout << "]";
    }
};

class Simulator {
private:
    Cache L1;
    Cache L2;
    Cache CacheL3;
    int ram_accesses;
    int total_cycles;
    int completed_tasks;

    void requestMemory(string mem_id) {
        L1.printState();
        if (L1.contains(mem_id)) {
            cout << " -> HIT (" << L1.getLatency() << " cycles)\n";
            total_cycles += L1.getLatency();
            return;
        }
        cout << " >> MISS\n";

        L2.printState();
        if (L2.contains(mem_id)) {
            cout << " >> HIT (" << L2.getLatency() << " cycles)\n";
            total_cycles += L2.getLatency();
            L1.addBlock(mem_id);
            return;
        }
        cout << " >> MISS\n";

        CacheL3.printState();
        if (CacheL3.contains(mem_id)) {
            cout << " >> HIT (" << CacheL3.getLatency() << " cycles)\n";
            total_cycles += CacheL3.getLatency();
            L1.addBlock(mem_id);
            return;
        }
        cout << " >> MISS\n";

        cout << "Fetching from RAM (200 cycles)\n";
        total_cycles += 200;
        ram_accesses++;
        L1.addBlock(mem_id); 
    }

public:
    Simulator() : L1("L1", 32, 4), L2("L2", 128, 12), CacheL3("L3", 512, 40) {
        ram_accesses = 0;
        total_cycles = 0;
        completed_tasks = 0;
    }

    // SJF algo 
    void runSJF(vector<Task>& tasks) {
        // selection sort based on burst time
        for (int i = 0; i < tasks.size() - 1; i++) {
            int min_idx = i;
            for (int j = i + 1; j < tasks.size(); j++) {
                if (tasks[j].getBurstTime() < tasks[min_idx].getBurstTime()) {
                    min_idx = j;
                }
            }
            Task temp = tasks[i];
            tasks[i] = tasks[min_idx];
            tasks[min_idx] = temp;
        }

        int current_cycle = 1;

        // Executing sorted tasks sequentially
        for (int i = 0; i < tasks.size(); i++) {
            Task current_task = tasks[i];

            for (int b = 0; b < current_task.getBurstTime(); b++) {
                cout << "Cycle " << current_cycle << " - Running: " << current_task.getId();

                vector<string> mems = current_task.getMemoryBlocks();
                if (!mems.empty()) {
                    string block_needed = mems[b % mems.size()];
                    cout << " Requesting: " << block_needed << "\n";
                    requestMemory(block_needed);
                } else {
                    cout << "\n";
                }
                
                cout << "Current ";
                L1.printState();
                cout << "\n\n";
                current_cycle++;
            }
            completed_tasks++;
        }
        
        cout << "=== Final Results ===\n";
        cout << "Total Cycles: " << total_cycles << "\n";
        cout << "Tasks Completed: " << completed_tasks << "\n";
        cout << "Scheduler: Shortest Job First (SJF)\n";
        cout << "RAM Accesses: " << ram_accesses << "\n";
    }
};


int main() {
    vector<Task> task_queue;
    
    ifstream infile("input.txt");
    if (!infile) {
        cout << "Error: Could not open input.txt. Make sure the file is in the same directory."<<endl;
        return 1;
    }

    string line;
    while (getline(infile, line)) {
        stringstream ss(line);
        string word, task_id;
        int burst_time = 0;
        vector<string> mem_blocks;

        while (ss >> word) {
            if (word == "TASK") {
                ss >> task_id;
            } else if (word == "BURST") {
                ss >> burst_time;
            } else if (word == "MEM") {
                string mem;
                while (ss >> mem) {
                    mem_blocks.push_back(mem);
                }
            }
        }
        
        if (!task_id.empty() && burst_time > 0) {
            task_queue.push_back(Task(task_id, burst_time, mem_blocks));
        }
    }
    
    infile.close();

    Simulator sim;
    sim.runSJF(task_queue);

    return 0;
}