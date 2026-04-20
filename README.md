# CPU Scheduler Simulator

A C++ simulation of various CPU scheduling algorithms. This program reads process data and scheduling parameters from standard input and produces either a time-trace visualization or statistical metrics (Turnaround Time, Normalized Turnaround Time, etc.).

## Supported Algorithms

1.  **FCFS**: First Come First Serve
2.  **RR**: Round Robin (with variable quantum)
3.  **SPN**: Shortest Process Next
4.  **SRT**: Shortest Remaining Time
5.  **HRRN**: Highest Response Ratio Next
6.  **FB-1**: Feedback (Constant Quantum $q=1$)
7.  **FB-2i**: Feedback (Exponential Quantum $q=2^i$)
8.  **Aging**: Priority Scheduling with Aging

## Prerequisites

* **C++ Compiler** (g++ with C++11 support)
* **Make**
* **Docker**

## Project Structure

* `lab7.cpp`: Main implementation logic.
* `lab7.h`: Header file with class definitions.
* `Makefile`: Build script.
* `Dockerfile`: Configuration for containerized build.
* `testcases/`: Directory containing input `.txt` files for testing.

---

## How to Build and Run (Locally)

### 1. Build
Use the provided `Makefile` to compile the project:
```bash
make
```
This generates an executable named `lab7`

### 2. Run
You can run the program by providing input through standard input. For example:
```bash
./lab7 < testcases/testcase1.txt
```
This will execute the simulator with the data from `testcase1.txt`.
### 3. Clean
To clean up the build artifacts, run:
```bash
make clean
```
---

## How to Build and Run (Using Docker)

### Docker Image (Prebuilt)
A prebuilt image is available here (replace with your real link if needed):

- **Docker Hub:** https://hub.docker.com/r/ziadmoh7/lab7
#### 1. Pull the image
```bash
docker pull <ziadmoh7>/lab7:latest
```

#### 2. Run the simulator with a testcase (mount current folder)
```bash
docker run --rm -i \
  -v "$PWD":/usr/src/app \
  -w /usr/src/app \
  ziadmoh7/lab7:latest \
  ./lab7 < testcases/testcase1.txt
```

> Notes:
> - `-v "$PWD":/usr/src/app` mounts your local project (including `testcases/`) into the container.
> - `-w /usr/src/app` sets the working directory so `./lab7` and `testcases/...` resolve correctly.
---

# Autograding Results:

![062d7db8-06b9-450d-b873-ac2d92bbcdb6](https://github.com/user-attachments/assets/d5ca7f66-2cf7-4ab4-a357-42d2bfefbbe3)

---
