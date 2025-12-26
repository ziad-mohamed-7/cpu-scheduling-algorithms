#include "lab7.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <queue>
#include <math.h>

using namespace std;

void Scheduler::execute()
{
    for (int i = 0; i < schedulongPoliceis.size(); i++)
    {
        clearTables();
        if (schedulongPoliceis[i].first == 1)
        {
            FCFS();
            if (type == "trace")
                trace(1, -1);
            else
                stats(1, -1);
        }
        else if (schedulongPoliceis[i].first == 2)
        {
            RR(schedulongPoliceis[i].second);
            if (type == "trace")
                trace(2, schedulongPoliceis[i].second);
            else
                stats(2, schedulongPoliceis[i].second);
        }
        else if (schedulongPoliceis[i].first == 3)
        {
            SPN();
            if (type == "trace")
                trace(3, -1);
            else
                stats(3, -1);
        }
        else if (schedulongPoliceis[i].first == 4)
        {
            SRT();
            if (type == "trace")
                trace(4, -1);
            else
                stats(4, -1);
        }
        else if (schedulongPoliceis[i].first == 5)
        {
            HRRN();
            if (type == "trace")
                trace(5, -1);
            else
                stats(5, -1);
        }
        else if (schedulongPoliceis[i].first == 6)
        {
            FB1();
            if (type == "trace")
                trace(6, -1);
            else
                stats(6, -1);
        }
        else if (schedulongPoliceis[i].first == 7)
        {
            FB2i();
            if (type == "trace")
                trace(7, -1);
            else
                stats(7, -1);
        }
        else if (schedulongPoliceis[i].first == 8)
        {
            AGE(schedulongPoliceis[i].second);
            if (type == "trace")
                trace(8, -1);
        }
    }
}
void Scheduler::trace(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 2)
    {
        if (argument > 10)
            cout << "RR-" << argument << " ";
        else
            cout << "RR-" << argument << "  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 3)
    {
        cout << "SPN   ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 4)
    {
        cout << "SRT   ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 5)
    {
        cout << "HRRN  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 6)
    {
        cout << "FB-1  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 7)
    {
        cout << "FB-2i ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 8)
    {
        cout << "Aging ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
}
void Scheduler::stats(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 2)
    {
        cout << "RR-" << argument << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 3)
    {
        cout << "SPN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 4)
    {
        cout << "SRT" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 5)
    {
        cout << "HRRN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 6)
    {
        cout << "FB-1" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 7)
    {
        cout << "FB-2i" << endl;
        printStats();
        cout << '\n';
    }
}
void Scheduler::FCFS()
{
    //* time loop
    for (int t = 0; t <= maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; (i < numberOfProcesses) && (t < maxSeconds); i++)
            if (processes[i].arrivalTime == t)
            {
                processes[i].processState = 'R'; // mark process as ready
                readyQueue.push(processes[i]);
            }

        //! check current process termination
        if (currentProcess.remainingTime == 0 && processorBusy)
        {
            processes[currentProcess.id].processState = 'F'; // mark process as released (finished)
            // calculate metrics
            processes[currentProcess.id].finishTime = t;
            processes[currentProcess.id].turnAroundTime = t - currentProcess.arrivalTime;
            processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)currentProcess.serveTime;

            processorBusy = false; // mark processor as idle
        }

        //! dispatch a new process (if there are any) if processor is idle
        if (t < maxSeconds && !processorBusy && !readyQueue.empty())
        {
            currentProcess = readyQueue.front();
            processes[currentProcess.id].processState = 'E'; // mark process as runnuing (executing)
            readyQueue.pop();
            processorBusy = true; // mark processor as busy
        }

        //! execute current process
        if (t < maxSeconds && processorBusy)
        {
            currentProcess.remainingTime--;
            processes[currentProcess.id].remainingTime--;
        }

        //! update printing array
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processState == 'E' && processes[i].id == currentProcess.id)
                *(processesPrintingArray + i * maxSeconds + t) = '*'; // running
            else if (processes[i].processState == 'R')
                *(processesPrintingArray + i * maxSeconds + t) = '.'; // ready (waiting)
            else
                *(processesPrintingArray + i * maxSeconds + t) = ' '; // not arrived or released
        }
    }
}

void Scheduler::RR(int quantum)
{
    //* time loop
    for (int t = 0; t <= maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; (i < numberOfProcesses) && (t < maxSeconds); i++)
            if (processes[i].arrivalTime == t)
            {
                processes[i].processState = 'R'; // mark process as ready
                readyQueue.push(processes[i]);
            }

        //! check current process termination
        if (currentProcess.remainingTime == 0 && processorBusy)
        {
            processes[currentProcess.id].processState = 'F'; // mark process as released (finished)
            // calculate metrics
            processes[currentProcess.id].finishTime = t;
            processes[currentProcess.id].turnAroundTime = t - currentProcess.arrivalTime;
            processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)currentProcess.serveTime;

            processorBusy = false; // mark processor as idle
        }

        //! check quantum expiration
        if (processorBusy && currentProcess.q == quantum)
        {
            processes[currentProcess.id].processState = 'R'; // mark process as ready
            currentProcess.q = 0; // reset quantum counter
            readyQueue.push(currentProcess); // requeue current process
            processorBusy = false; // mark processor as idle
        }

        //! dispatch a new process (if there are any) if processor is idle
        if (t < maxSeconds && !processorBusy && !readyQueue.empty())
        {
            currentProcess = readyQueue.front();
            processes[currentProcess.id].processState = 'E'; // mark process as runnuing (executing)
            readyQueue.pop();
            currentProcess.q = 0; // reset quantum counter
            processorBusy = true; // mark processor as busy
        }

        //! execute current process
        if (t < maxSeconds && processorBusy)
        {
            currentProcess.remainingTime--;
            processes[currentProcess.id].remainingTime--;
            currentProcess.q++; // increment quantum counter
        }

        //! update printing array
        if (t < maxSeconds)
        {
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'E' && processes[i].id == currentProcess.id)
                    *(processesPrintingArray + i * maxSeconds + t) = '*'; // running
                else if (processes[i].processState == 'R')
                    *(processesPrintingArray + i * maxSeconds + t) = '.'; // ready (waiting)
                else
                    *(processesPrintingArray + i * maxSeconds + t) = ' '; // not arrived or released
            }
        }
    }
}

void Scheduler::SPN()
{
    //* time loop
    for (int t = 0; t <= maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; (i < numberOfProcesses) && (t < maxSeconds); i++)
            if (processes[i].arrivalTime == t)
            {
                processes[i].processState = 'R'; // mark process as ready
                // min-heap based on serve time (-ve for max-heap simulation)
                readyPriorityQueue.push(make_pair(-1.0 * processes[i].serveTime, processes[i].id));
            }

        //! check current process termination
        if (currentProcess.remainingTime == 0 && processorBusy)
        {
            processes[currentProcess.id].processState = 'F'; // mark process as released (finished)
            // calculate metrics
            processes[currentProcess.id].finishTime = t;
            processes[currentProcess.id].turnAroundTime = t - currentProcess.arrivalTime;
            processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)currentProcess.serveTime;

            processorBusy = false; // mark processor as idle
        }

        //! dispatch a new process (if there are any) if processor is idle
        if (t < maxSeconds && !processorBusy && !readyPriorityQueue.empty())
        {
            currentProcess = processes[readyPriorityQueue.top().second];
            processes[currentProcess.id].processState = 'E'; // mark process as runnuing (executing)
            readyPriorityQueue.pop();
            processorBusy = true; // mark processor as busy
        }

        //! execute current process
        if (t < maxSeconds && processorBusy)
        {
            currentProcess.remainingTime--;
            processes[currentProcess.id].remainingTime--;
        }

        //! update printing array
        if (t < maxSeconds)
        {
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'E' && processes[i].id == currentProcess.id)
                    *(processesPrintingArray + i * maxSeconds + t) = '*'; // running
                else if (processes[i].processState == 'R')
                    *(processesPrintingArray + i * maxSeconds + t) = '.'; // ready (waiting)
                else
                    *(processesPrintingArray + i * maxSeconds + t) = ' '; // not arrived or released
            }
        }
    }
}

void Scheduler::SRT()
{
    //* time loop
    for (int t = 0; t <= maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; (i < numberOfProcesses) && (t < maxSeconds); i++)
            if (processes[i].arrivalTime == t)
            {
                processes[i].processState = 'R'; // mark process as ready
                // min-heap based on serve time (-ve for max-heap simulation)
                readyPriorityQueue.push(make_pair(-1.0 * processes[i].serveTime, -1 * processes[i].id)); // -1 in id to distinguish between processes with same remaining time to prefer FCFS
            }

        //! preempt (requeue) current process if a new process with shorter remaining time arrives
        if (processorBusy && !readyPriorityQueue.empty() && processes[-1 * readyPriorityQueue.top().second].remainingTime < currentProcess.remainingTime)
        {
            processes[currentProcess.id].processState = 'R';                                                 // mark process as ready
            readyPriorityQueue.push(make_pair(-1.0 * currentProcess.remainingTime, -1 * currentProcess.id)); // -1 in id to distinguish between processes with same remaining time to prefer FCFS
            processorBusy = false;                                                                           // mark processor as idle
        }

        //! check current process termination
        if (currentProcess.remainingTime == 0 && processorBusy)
        {
            processes[currentProcess.id].processState = 'F'; // mark process as released (finished)
            // calculate metrics
            processes[currentProcess.id].finishTime = t;
            processes[currentProcess.id].turnAroundTime = t - currentProcess.arrivalTime;
            processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)currentProcess.serveTime;
            processorBusy = false; // mark processor as idle
        }

        //! dispatch a new process (if there are any) if processor is idle
        if (t < maxSeconds && !processorBusy && !readyPriorityQueue.empty())
        {
            currentProcess = processes[-1 * readyPriorityQueue.top().second];
            processes[currentProcess.id].processState = 'E'; // mark process as runnuing (executing)
            readyPriorityQueue.pop();
            processorBusy = true; // mark processor as busy
        }

        //! execute current process
        if (t < maxSeconds && processorBusy)
        {
            currentProcess.remainingTime--;
            processes[currentProcess.id].remainingTime--;
        }

        //! update printing array
        if (t < maxSeconds)
        {
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'E' && processes[i].id == currentProcess.id)
                    *(processesPrintingArray + i * maxSeconds + t) = '*'; // running
                else if (processes[i].processState == 'R')
                    *(processesPrintingArray + i * maxSeconds + t) = '.'; // ready (waiting)
                else
                    *(processesPrintingArray + i * maxSeconds + t) = ' '; // not arrived or released
            }
        }
    }
}

void Scheduler::HRRN()
{
    //* time loop
    for (int t = 0; t <= maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; (i < numberOfProcesses) && (t < maxSeconds); i++)
            if (processes[i].arrivalTime == t)
            {
                processes[i].processState = 'R'; // mark process as ready
                readyQueue.push(processes[i]);
            }

        //! check current process termination
        if (currentProcess.remainingTime == 0 && processorBusy)
        {
            processes[currentProcess.id].processState = 'F'; // mark process as released (finished)
            // calculate metrics
            processes[currentProcess.id].finishTime = t;
            processes[currentProcess.id].turnAroundTime = t - currentProcess.arrivalTime;
            processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)currentProcess.serveTime;

            processorBusy = false; // mark processor as idle
        }

        //! dispatch highest ratio if processor is idle
        if (t < maxSeconds && !processorBusy)
        {
            float highest_ratio = -1.0;
            int highest_ratio_idx = -1;

            // find highest ratio process in ready processes
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'R')
                {

                    // calculate ratio: (Waiting Time + Service Time) / Service Time
                    float ratio = ((t - processes[i].arrivalTime) + processes[i].serveTime) / (float)processes[i].serveTime;

                    // update ratio if a higher one is found
                    if (ratio > highest_ratio)
                    {
                        highest_ratio = ratio;
                        highest_ratio_idx = i;
                    }
                }
            }
            // dispatch if a high ratio process is found
            if (highest_ratio_idx != -1)
            {
                currentProcess = processes[highest_ratio_idx];
                processes[currentProcess.id].processState = 'E'; // mark process as runnuing (executing)
                processorBusy = true;                            // mark processor as busy
            }
        }

        //! execute current process
        if (t < maxSeconds && processorBusy)
        {
            currentProcess.remainingTime--;
            processes[currentProcess.id].remainingTime--;
        }

        //! update printing array
        if (t < maxSeconds)
        {
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'E' && processes[i].id == currentProcess.id)
                    *(processesPrintingArray + i * maxSeconds + t) = '*'; // running
                else if (processes[i].processState == 'R')
                    *(processesPrintingArray + i * maxSeconds + t) = '.'; // ready (waiting)
                else
                    *(processesPrintingArray + i * maxSeconds + t) = ' '; // not arrived or released
            }
        }
    }
}

void Scheduler::FB1()
{
    auto isEmpty = [](const std::vector<std::queue<Process>>& q) -> bool
    {
        for (size_t k = 0; k < q.size(); ++k)
        {
            if (!q[k].empty())
                return false; // not empty
        }
        return true; // all queues empty
    };

    FBQueues.clear(); // for safety
    FBQueues.resize(numberOfProcesses); // max number of levels = number of processes

    //* time loop
    for (int t = 0; t <= maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; (i < numberOfProcesses) && (t < maxSeconds); i++)
            if (processes[i].arrivalTime == t)
            {
                processes[i].processState = 'R'; // mark process as ready
                processes[i].FBLevel = 0; // set process level to 0
                FBQueues[0].push(processes[i]); // enqueue in highest priority queue (level 0)
            }

        //! check current process termination
        if (currentProcess.remainingTime == 0 && processorBusy)
        {
            processes[currentProcess.id].processState = 'F'; // mark process as released (finished)
            // calculate metrics
            processes[currentProcess.id].finishTime = t;
            processes[currentProcess.id].turnAroundTime = t - currentProcess.arrivalTime;
            processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)currentProcess.serveTime;

            processorBusy = false; // mark processor as idle
        }

        //! check quantum expiration
        if (processorBusy)
        {
            currentProcess.q = 0; // reset quantum counter
            
            // demote only if other processes are waiting
            if (!isEmpty(FBQueues))
            {
                processes[currentProcess.id].processState = 'R'; // mark process as ready
                if (processes[currentProcess.id].FBLevel < numberOfProcesses - 1)
                    processes[currentProcess.id].FBLevel++; // set process level to next lower priority
                FBQueues[processes[currentProcess.id].FBLevel].push(currentProcess); // requeue process to next lower priority queue
                processorBusy = false; // mark processor as idle
            }
            
        }

        //! dispatch a new process (if there are any) if processor is idle
        if (t < maxSeconds && !processorBusy && !isEmpty(FBQueues))
        {
            int id = currentProcess.id;

            for (int l = 0; l < FBQueues.size(); l++)
            {
                if (!FBQueues[l].empty())
                {   
                    currentProcess = FBQueues[l].front();
                    if (currentProcess.id != id)
                    {
                        processes[currentProcess.id].processState = 'E'; // mark process as runnuing (executing)
                        FBQueues[processes[currentProcess.id].FBLevel].pop();
                        currentProcess.q = 0; // reset quantum counter
                        processorBusy = true; // mark processor as busy
                        break;
                    }
                }
            }
        }

        //! execute current process
        if (t < maxSeconds && processorBusy)
        {
            currentProcess.remainingTime--;
            processes[currentProcess.id].remainingTime--;
            currentProcess.q++; // increment quantum counter
        }

        //! update printing array
        if (t < maxSeconds)
        {
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'E' && processes[i].id == currentProcess.id)
                    *(processesPrintingArray + i * maxSeconds + t) = '*'; // running
                else if (processes[i].processState == 'R')
                    *(processesPrintingArray + i * maxSeconds + t) = '.'; // ready (waiting)
                else
                    *(processesPrintingArray + i * maxSeconds + t) = ' '; // not arrived or released
            }
        }
    }
}

void Scheduler::FB2i()
{
    auto isEmpty = [](const std::vector<std::queue<Process>>& q) -> bool
    {
        for (size_t k = 0; k < q.size(); ++k)
        {
            if (!q[k].empty())
                return false; // not empty
        }
        return true; // all queues empty
    };

    FBQueues.clear(); // for safety
    FBQueues.resize(numberOfProcesses); // max number of levels = number of processes

    //* time loop
    for (int t = 0; t <= maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; (i < numberOfProcesses) && (t < maxSeconds); i++)
            if (processes[i].arrivalTime == t)
            {
                processes[i].processState = 'R'; // mark process as ready
                processes[i].FBLevel = 0; // set process level to 0
                FBQueues[0].push(processes[i]); // enqueue in highest priority queue (level 0)
            }

        //! check current process termination
        if (currentProcess.remainingTime == 0 && processorBusy)
        {
            processes[currentProcess.id].processState = 'F'; // mark process as released (finished)
            // calculate metrics
            processes[currentProcess.id].finishTime = t;
            processes[currentProcess.id].turnAroundTime = t - currentProcess.arrivalTime;
            processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)currentProcess.serveTime;

            processorBusy = false; // mark processor as idle
        }

        //! check quantum expiration
        if (processorBusy)
        {
            int current_q = pow(2, currentProcess.FBLevel);
            
            if (currentProcess.q >= current_q)
            {
                currentProcess.q = 0; // reset quantum counter
                
                // demote only if other processes are waiting
                if (!isEmpty(FBQueues))
                {
                    processes[currentProcess.id].processState = 'R'; // mark process as ready
                    if (processes[currentProcess.id].FBLevel < numberOfProcesses - 1)
                        processes[currentProcess.id].FBLevel++; // set process level to next lower priority
                    FBQueues[processes[currentProcess.id].FBLevel].push(processes[currentProcess.id]); // requeue process to next lower priority queue
                    processorBusy = false; // mark processor as idle
                }
            }
            
        }

        //! dispatch a new process (if there are any) if processor is idle
        if (t < maxSeconds && !processorBusy && !isEmpty(FBQueues))
        {
            int id = currentProcess.id;

            for (int l = 0; l < FBQueues.size(); l++)
            {
                if (!FBQueues[l].empty())
                {   
                    currentProcess = FBQueues[l].front();
                    FBQueues[processes[currentProcess.id].FBLevel].pop();
                    
                    processes[currentProcess.id].processState = 'E'; // mark process as runnuing (executing)
                    currentProcess.q = 0; // reset quantum counter
                    processorBusy = true; // mark processor as busy
                    break;
                
                }
            }
        }

        //! execute current process
        if (t < maxSeconds && processorBusy)
        {
            currentProcess.remainingTime--;
            processes[currentProcess.id].remainingTime--;
            currentProcess.q++; // increment quantum counter
        }

        //! update printing array
        if (t < maxSeconds)
        {
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'E' && processes[i].id == currentProcess.id)
                    *(processesPrintingArray + i * maxSeconds + t) = '*'; // running
                else if (processes[i].processState == 'R')
                    *(processesPrintingArray + i * maxSeconds + t) = '.'; // ready (waiting)
                else
                    *(processesPrintingArray + i * maxSeconds + t) = ' '; // not arrived or released
            }
        }
    }    
}

void Scheduler::AGE(int quantum)
{
    deque<int> ready_ps;
    int running_pidx = -1;
    int q_counter = 0;

    //* time loop
    for (int t = 0; t < maxSeconds; t++)
    {
        //! check processes arrival
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == t)
            {
                processes[i].currentPriority = processes[i].priority; // initialize current priority
                ready_ps.push_back(i); // add to ready queue
            }
        }

        //! check if rescheduling is needed
        bool need_reschedule = false;
        if (processorBusy)
        {
            if (q_counter >= quantum)
                need_reschedule = true; // quantum expired
        }
        else
        {
            need_reschedule = true; // processor idle -> need to dispatch
        }

        //! perform aging and dispatch
        if (need_reschedule && (processorBusy || !ready_ps.empty()))
        {
            int preempted_ps = -1;
            
            //! preempt current process (reset priority but dont add to queue yet)
            if (processorBusy)
            {
                preempted_ps = running_pidx;
                processes[preempted_ps].currentPriority = processes[preempted_ps].priority; // reset to original priority
                processorBusy = false; // mark processor as idle
            }

            //! age all waiting processes (increment their priority)
            for (int idx : ready_ps)
            {
                processes[idx].currentPriority++;
            }

            //! add preempted process back to queue (it doesnt get aged since it just ran)
            if (preempted_ps != -1)
            {
                ready_ps.push_back(preempted_ps);
            }

            //! dispatch highest priority process (FCFS tie-breaking)
            if (!ready_ps.empty())
            {
                int best_idx = 0;
                int highest_p = processes[ready_ps[0]].currentPriority;

                for (int i = 1; i < (int)ready_ps.size(); i++)
                {
                    if (processes[ready_ps[i]].currentPriority > highest_p)
                    {
                        highest_p = processes[ready_ps[i]].currentPriority;
                        best_idx = i;
                    }
                    // if equal priority, keep earlier one (FCFS)
                }

                running_pidx = ready_ps[best_idx];
                ready_ps.erase(ready_ps.begin() + best_idx);
                processorBusy = true; // mark processor as busy
                q_counter = 0; // reset quantum counter
            }
        }

        //! execute current process and update printing array
        for (int i = 0; i < numberOfProcesses; i++)
        {
            int idx = i * maxSeconds + t;

            if (processorBusy && i == running_pidx)
            {
                *(processesPrintingArray + idx) = '*'; // running
                q_counter++; // increment quantum counter
            }
            else if (processes[i].arrivalTime <= t)
            {
                *(processesPrintingArray + idx) = '.'; // ready (waiting)
            }
            else
            {
                *(processesPrintingArray + idx) = ' '; // not arrived
            }
        }
    }
}

void Scheduler::printTracing()
{
    for (int process = 0; process < numberOfProcesses; process++)
    {
        cout << processes[process].processName << "     |";
        for (int time = 0; time < maxSeconds; time++)
            cout << *(processesPrintingArray + process * maxSeconds + time) << '|';
        cout << " \n";
    }
}
void Scheduler::printStats()
{
    float sum, mean, sum2;
    cout << "Process    |";
    for (int i = 0; i < numberOfProcesses; i++)
        cout << "  " << processes[i].processName << "  |";
    cout << endl;
    cout << "Arrival    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].arrivalTime << "  |";
        else
            cout << " " << processes[i].arrivalTime << "  |";
    }
    cout << endl;
    cout << "Service    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].serveTime << "  |";
        else
            cout << " " << processes[i].serveTime << "  |";
    }
    cout << " Mean|" << endl;
    cout << "Finish     |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].finishTime >= 10)
            cout << " " << processes[i].finishTime << "  |";
        else
            cout << "  " << processes[i].finishTime << "  |";
    }
    cout << "-----|" << endl;
    cout << "Turnaround |";
    for (int i = 0; i < numberOfProcesses; i++)
    {

        if (processes[i].turnAroundTime >= 10)
            cout << " " << (int)processes[i].turnAroundTime << "  |";
        else
            cout << "  " << (int)processes[i].turnAroundTime << "  |";
        sum += processes[i].turnAroundTime;
    }
    cout << fixed;
    cout << setprecision(2);
    mean = (sum * 1.0) / numberOfProcesses;
    if (mean >= 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
    cout << "NormTurn   |";
    sum2 = 0;
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].NormTurnTime > 10)
            cout << processes[i].NormTurnTime << "|";
        else
            cout << " " << processes[i].NormTurnTime << "|";
        sum2 += (processes[i].NormTurnTime * 1.0);
    }

    mean = (sum2 * 1.0) / numberOfProcesses;
    if (mean > 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
}
void Scheduler::clearTables()
{

    for (int i = 0; i < numberOfProcesses; i++)
    {
        for (int j = 0; j < maxSeconds; j++)
            *(processesPrintingArray + i * maxSeconds + j) = ' ';
    }
    for (int i = 0; i < numberOfProcesses; i++)
    {
        processes[i].finishTime = 0;
        processes[i].turnAroundTime = 0;
        processes[i].NormTurnTime = 0;
        processes[i].processState = ' ';
        processes[i].remainingTime = processes[i].serveTime;
    }
    processorBusy = false;
    while (!readyQueue.empty())
        readyQueue.pop();
    while (!readyPriorityQueue.empty())
        readyPriorityQueue.pop();
}
void Scheduler::splitPolicyAndParameter(string str)
{
    string w = "";
    pair<int, int> policies;
    bool parameterExists = false;
    policies.second = -1;
    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] == '-')
        {
            parameterExists = true;
            policies.first = stoi(w);
            w = "";
        }
        else if (str[i] == ',')
        {
            if (parameterExists)
                policies.second = stoi(w);
            else
            {
                policies.first = stoi(w);
                policies.second = -1;
            }
            w = "";
            schedulongPoliceis.push_back(policies);
            parameterExists = false;
        }
        else
            w = w + str[i];
    }
    if (parameterExists)
        policies.second = stoi(w);
    else
        policies.first = stoi(w);
    schedulongPoliceis.push_back(policies);
}
void Scheduler::splitPrcoessAndTimes(string str, int id)
{
    Process process;
    string w = "";
    process.processName = str[0];
    for (int i = 2; i < str.length(); i++)
    {
        if (str[i] == ',')
        {
            process.arrivalTime = stoi(w);
            w = "";
        }
        else
            w = w + str[i];
    }
    processorBusy = false;
    process.processState = ' ';
    if (schedulongPoliceis[0].first == 8)
    {
        process.priority = stoi(w);
        process.currentPriority = stoi(w);
    }
    else
        process.serveTime = stoi(w);
    process.remainingTime = process.serveTime;
    process.waitingTime = 0;
    process.id = id;
    processes.push_back(process);
}
void Scheduler::readFile()
{
    processorBusy = false;
    string temp1, temp2;
    cin >> type;
    cin >> temp1;
    splitPolicyAndParameter(temp1);
    cin >> maxSeconds;
    cin >> numberOfProcesses;

    for (int i = 0; i < numberOfProcesses; i++)
    {
        cin >> temp2;
        splitPrcoessAndTimes(temp2, i);
    }
    processesPrintingArray = new char[numberOfProcesses * maxSeconds];
    currentProcess.processName = 0;
    currentProcess.q = 0;
    clearTables();
}
void Scheduler::printHeader()
{
    for (int i = 0; i < maxSeconds + 1; i++)
        cout << i % 10 << ' ';
    cout << "\n";
    printDashes();
}
void Scheduler::printDashes()
{
    cout << "------------------------------------------------";
}
int main(void)
{
    Scheduler scheduler;
    scheduler.readFile();
    scheduler.execute();
    return 0;
}