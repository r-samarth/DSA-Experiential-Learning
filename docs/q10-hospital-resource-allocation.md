# Q10 — Intelligent Hospital Bed and Ambulance Allocation System

## 1. Problem in simple words

A hospital has patients from different departments. Each patient has an emergency priority. The program assigns a matching bed and doctor when available, puts patients who cannot be admitted on a waiting list, assigns ambulances when available, and releases resources when a patient is discharged.

## 2. Data structures used in this implementation

| Data structure | Use in the program | Why it is suitable |
|---|---|---|
| Array of patient records | Stores registered patients | The program has a fixed maximum number of patient records and can scan them by ID. |
| Arrays of beds, doctors and ambulances | Stores resource slots and their status | Resource slots are fixed and can be checked by department or availability. |
| Priority-based selection by scanning the patient array | Chooses the next waiting patient | It selects the lowest priority number first; arrival order breaks ties. |
| Department-wise waiting-list display | Shows patients who are waiting in each department | It scans patients by department and priority. |

**Important implementation detail:** This version does not use a binary heap or a separate linked-list queue for waiting patients. It stores waiting status in each patient record and finds the next eligible patient by scanning the patient array. This is a simple priority-based allocation method suitable for explaining the program.

## 3. Resource setup

The sample program starts with:

- 40 patient-record slots.
- 4 beds: two Medicine beds, one Cardiac bed and one Orthopaedic bed.
- 4 doctors: two Medicine doctors, one Cardiac doctor and one Orthopaedic doctor.
- 2 ambulances.

Priority 1 is the highest and priority 5 is the lowest.

## 4. How the program works

1. **Register patient:** Save patient details, department, priority and ambulance requirement. The patient starts with WAITING status.
2. **Select waiting patient:** Scan waiting patients who have a matching free bed and doctor. Select the patient with the smallest priority number. If priorities match, select the earlier arrival.
3. **Allocate resources:** Mark a matching bed and doctor as occupied. If an ambulance is required and one is available, assign it too.
4. **Waiting list:** If no matching bed and doctor are available, the patient remains waiting. The display groups waiting patients by department and priority.
5. **Assign ambulance:** A user may assign a free ambulance to an admitted patient who does not already have one.
6. **Discharge:** Release the patient's bed, doctor and assigned ambulance. Then try to allocate resources to waiting patients.
7. **Resource report:** Print bed occupancy, doctor availability, ambulance usage and the number of waiting and discharged patients.

## 5. Simple algorithm

~~~text
ALLOCATE_WAITING_PATIENTS()
    repeat
        selected = no patient
        scan every patient
            consider only waiting patients with a matching free bed and doctor
            choose the highest-priority patient
            if priorities match, choose the earlier arrival
        if a patient was selected
            assign a matching bed and doctor
            assign an ambulance too, if needed and one is free
    until no eligible waiting patient remains

DISCHARGE(patient)
    release the patient's bed and doctor
    release the patient's ambulance, if assigned
    mark patient as discharged
    call ALLOCATE_WAITING_PATIENTS()
~~~

## 6. Demonstration

Run the program and choose **6 — Run 15+ operation demo**. It registers eight sample patients with different departments and emergency levels. Limited beds cause some patients to wait. The demo then discharges patients and calls the waiting-patient allocator after each release. Finally, it prints patient status, department-wise waiting lists, bed occupancy and resource utilization.

The demonstration registers eight patients, then performs four discharges and subsequent waiting-list allocations. Use the normal menu to register a patient, discharge a patient, assign an ambulance and view reports.

## 7. Time and space complexity

Let n be the number of patient records, and B, D and A be the numbers of beds, doctors and ambulances.

| Operation | Time | Explanation |
|---|---:|---|
| Find patient by ID | O(n) | The patient array is scanned. |
| Find free bed / doctor / ambulance | O(B), O(D), O(A) | The resource arrays are scanned. |
| Select and allocate waiting patients | O(n²(B + D)) worst case | The program may make up to n passes; each pass scans patients and checks resources. |
| Discharge | O(n + n²(B + D) + A) worst case | Find the patient, release resources and run the waiting-patient allocator. |
| Print patient and resource reports | O(n + B + D + A) | The arrays are scanned. |

Space is O(n + B + D + A), fixed by the constants in the program.

## 8. Limitations and important notes

- This is a classroom simulation, not a real hospital information system.
- Waiting patients are selected by scanning the patient array; there is no separate heap-based priority queue.
- The program does not save patient information to a database.
- A patient can be admitted while an ambulance is pending if all ambulances are busy; the menu can assign one later.
- Do not enter real patient information into this academic program.

## 9. What to explain in the video

Explain how the patient priority number works, how the program checks department-compatible beds and doctors, and what happens when all matching resources are occupied. Run option 6, show waiting patients, discharge operations and the final occupancy report. Be clear that this version selects priority by scanning the patient array rather than by using a heap.
