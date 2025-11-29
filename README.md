# UniversityParkingGame
Linked-list and queue-based parking game written in C. Builds reverse circular lists, rearranges order, performs threshold-based Phase 1 elimination, then global Phase 2 removal of highest-sequence students, outputting all eliminations and the final winning student.
# University Parking Elimination Game (C – Linked List & Queue)

This project simulates a university parking game where students compete for a free dedicated parking spot. Each garage forms a group of students arranged in a circular line, and eliminations happen in two phases using linked lists and queues.  [oai_citation:0‡PA2-Fall24.pdf](sediment://file_00000000c334720cbd5531240188fc60)

## Overview

- Each group represents a garage with students numbered 1..n
- Students first stand in reverse order, then the circle is rearranged into correct order
- **Phase 1:** Within each group, students are eliminated based on skip value `k` until a threshold `th` students remain
- **Phase 2:** Across all groups, the front student with the highest sequence number is eliminated each round (ties broken by smallest garage number)
- The last remaining student wins the free parking spot

## Data Structures

- Circular singly linked list to model the student circle per group
- Linked-list based queue abstraction for each group
- Custom `Student` nodes holding a sequence number and `next` pointer
- Queue struct storing `front`, `back`, node count, and parameters (`k`, `th`)

## Key Functions

- `createStudent(int sequence)` – dynamically allocates a student node  
- `createReverseCircle(queue *q)` – builds a circular list in reverse order using enqueue  
- `rearrangeCircle(queue *q)` – reverses the circle into correct order  
- `display(queue *q)` – prints queue/circle contents  
- Phase 1 & Phase 2 elimination helpers using linked list and queue operations

## How to Compile and Run

```bash
gcc main2.c -o parking_game -Wno-unused-result
./parking_game < sample_in.txt > out.txt
