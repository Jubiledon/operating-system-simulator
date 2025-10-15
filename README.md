# 🧠 Operating System Simulator

## 📘 Overview

This project implements a simplified **Operating System Simulator** written in **C**, designed as part of the University of Nottingham’s *Operating Systems and Concurrency (COMP2007)* coursework.

The simulator mimics a basic operating system kernel — managing processes, handling I/O events, and simulating CPU scheduling — using **POSIX threads**, **mutexes**, and **semaphores** to model concurrent execution.

Key design principles include:

* Deterministic process scheduling using a **preemptive round-robin algorithm**
* Thread-safe, lock-free and blocking queues
* Event-driven simulation of I/O operations
* Safe synchronization, resource management, and clean shutdown of concurrent threads

---

## ⚙️ Features

* **Preemptive Round-Robin Scheduler** – Simulates concurrent process management across multiple CPUs
* **Thread Management** – Spawns and synchronizes threads to simulate CPU cores
* **Blocking & Non-Blocking Queues** – Safe inter-thread communication using `pthread` mutexes and semaphores
* **Process Lifecycle Handling** – Create, wait, block, resume, and terminate simulated processes
* **Event Source Simulation** – Generates periodic I/O events that unblock waiting processes
* **Environment Threads** – Simulate external requests to the OS (create, kill, and wait for jobs)
* **Logging Facility** – Thread-safe message logger with timestamped and numbered entries
* **Clean Resource Shutdown** – Proper handling of threads, memory, and queues

---

## 🧩 System Components

| Component        | Description                                                                                   |
| ---------------- | --------------------------------------------------------------------------------------------- |
| **Simulator**    | Core OS logic — manages process creation, scheduling, blocking, and termination               |
| **Evaluator**    | Simulates process execution, returning reasons for termination, blocking, or timeslice expiry |
| **Environment**  | Mimics external requests to the OS, creating and managing simulated workloads                 |
| **Event Source** | Simulates I/O interrupts that unblock waiting processes                                       |
| **Logger**       | Outputs time-stamped, thread-safe log messages                                                |
| **Queues**       | Blocking and non-blocking queues for inter-thread communication                               |

---

## 🧪 Testing

Unit tests are included for each major component and can be run using the provided **Makefile** targets:

```bash
# Run all tests
make list.tested
make evaluator.tested
make non_blocking_queue.tested
make blocking_queue.tested
```

Each test suite uses **assertions** to verify correctness and thread safety.

---

## 🚀 Installation & Running

### Prerequisites

* Linux environment (recommended: School Linux servers)
* GCC compiler
* POSIX Threads library

### Building the simulator

```bash
make coursework
```

### Running the simulator

```bash
./coursework
```

You should see timestamped log messages simulating process creation, scheduling, I/O blocking, and termination.

### Cleaning up build artifacts

```bash
make clean
```

---

## 🧰 Implementation Details

* **Language:** C (C99)
* **Concurrency:** POSIX Threads (`pthread`), mutexes, and semaphores
* **Data Structures:** Doubly-linked lists for queues, blocking/non-blocking FIFO queues
* **Synchronization:** Lock-based and lock-free mechanisms
* **Scheduling:** Preemptive round-robin
* **Logging:** Thread-safe sequential message numbering with timestamps

---