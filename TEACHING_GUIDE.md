# Hospital & Clinical Triage Management System — Teaching Guide

Use this guide to walk your friends through the C++ OOP project in `main.cpp` step by step.

---

## 1. What Does This Project Do?

In a real hospital ER, patients are **not** treated strictly first-come, first-served. They are treated based on **triage** — whoever is in the most critical condition gets seen first.

Our C++ program lets you:
1. Admit patients as either **Emergency** or **Normal OPD**
2. Record their **Vitals** (Heart Rate, Temperature, Oxygen Level, Pain Score)
3. Automatically calculate a **Priority Score (0–100)** and assign a triage tag:
   - `RED - CRITICAL` (score 75+)
   - `YELLOW - URGENT` (score 45–74)
   - `GREEN - NORMAL` (score below 45)
4. View the **Triage Queue** sorted from most urgent to least urgent
5. **Treat the next most urgent patient**, automatically assign a free doctor, and calculate their bill
6. Search patients by **ID or Name**
7. Manage doctors (view, add, reset shift availability)
8. Save all patient records to `records.txt`

---

## 2. Class Hierarchy (Draw This on a Whiteboard!)

```text
                Person (Abstract Base Class)
               /                            \
         Doctor                           Patient (Abstract)
                                         /                  \
                              EmergncyPatient          NormalPatient

Composition:
- Patient "has a" Vitals object (vitls)
- HosptalSystem "has many" Patient* pointers (patList) and Doctor objects (docList)
```

---

## 3. OOP Concepts Covered (And Exactly Where to Point in `main.cpp`)

| OOP Concept | Where It Is in `main.cpp` | How to Explain It to Friends |
|---|---|---|
| **Encapsulation** | Private/protected members in `Vitals`, `Person`, `Doctor`, `Patient`, `HosptalSystem` | Data like `heartRat`, `priorty`, and `isAvailble` are hidden (`private`/`protected`) and accessed through functions (`getPriorty()`, `setAvail()`, `inputVitls()`). |
| **Abstraction** | `Person` (`showDetls() = 0`) and `Patient` (`calcPriorty() = 0`, `calcBil() = 0`, `getPatType() = 0`) | You cannot create a raw `Person` or generic `Patient` object because they have **pure virtual functions** (`= 0`). Child classes *must* provide their own implementation. |
| **Inheritance** | `Doctor : public Person`, `Patient : public Person`, `EmergncyPatient : public Patient`, `NormalPatient : public Patient` | `Doctor` and `Patient` inherit `nm`, `ag`, `phn` from `Person`. `EmergncyPatient` and `NormalPatient` inherit all common patient fields from `Patient` (Multilevel + Hierarchical inheritance). |
| **Runtime Polymorphism** | `vector<Patient*> patList;` calling `patList[i]->showDetls()` and `patList[i]->calcBil()` | One base-class pointer (`Patient*`) holds both `EmergncyPatient` and `NormalPatient`. Because the functions are `virtual` and `override`n, C++ automatically runs the right child version at runtime. |
| **Compile-time Polymorphism (Function Overloading)** | `findPat(int id)` and `findPat(string name)` in `HosptalSystem` | Same function name (`findPat`), different parameter types (`int` vs `string`). |
| **Operator Overloading** | `bool operator>(const Patient& other) const` in `Patient` | Lets us compare two patients directly using `*a > *b` to sort the triage queue by priority. |
| **Composition** | `Vitals vitls;` inside `Patient` | A `Patient` **has-a** `Vitals` object. If the patient is destroyed, their vitals go with them. |
| **Static Members** | `static int idCountr;` and `static int getTotalPats()` in `Patient` | Shared across all `Patient` objects so every new patient automatically gets a unique ID (`101`, `102`, `103`...). |
| **Dynamic Memory & Virtual Destructors** | `new EmergncyPatient(...)`, `virtual ~Person()`, `virtual ~Patient()`, and `~HosptalSystem()` deleting pointers | Ensures child destructors run properly and there are no memory leaks when the program exits. |
| **File Handling** | `saveToFil()` using `ofstream` | Writes the summary of all patients into `records.txt`. |

---

## 4. How the Triage Priority Formula Works

- **Emergency Patient (`EmergncyPatient::calcPriorty`)**:
  - Starts at base `35`
  - `+ traumaLvl * 15` (1 = mild, 2 = serious, 3 = severe)
  - `+ 10` if arrived by ambulance
  - `+ 25` if Oxygen < 90% (or `+ 10` if < 95%)
  - `+ 15` if Heart Rate > 120 or < 50
  - `+ 10` if Temperature >= 103 F
  - `+ painScroe * 2`
  - Capped at `100`

- **Normal OPD Patient (`NormalPatient::calcPriorty`)**:
  - Starts at base `10`
  - Adds points for high fever, low oxygen, high heart rate, pain, waiting time (`waitMins / 15`), and having an appointment (`+5`)
  - Capped at `70` (so a normal OPD patient never overrides a critical RED emergency patient)

---

## 5. How to Compile and Run

Open a terminal in the project folder and run:

```bash
g++ main.cpp -o hospital
./hospital
```

On Windows PowerShell:

```powershell
g++ main.cpp -o hospital.exe
.\hospital.exe
```

---

## 6. Quick Demo Script (To Show Your Friends Live)

1. Press `1` -> Add a **Normal OPD** patient first (e.g., mild fever, pain 3). Notice they get ID `101` and `GREEN - NORMAL`.
2. Press `1` -> Add an **Emergency** patient second (e.g., chest pain, O2 = 86, HR = 130, ambulance = 1, trauma = 3). Notice they get ID `102` and `RED - CRITICAL`.
3. Press `2` -> Show **Triage Queue**. Point out that even though ID `102` arrived *second*, they are `#1` in the queue!
4. Press `3` -> **Treat Next Patient**. ID `102` gets treated first, gets assigned `Dr. Ali Khan`, and gets an emergency bill.
5. Press `6` -> **Show Doctors**. Point out `Dr. Ali Khan` is now `Busy`.
6. Press `8` -> **Save Records to File**. Open `records.txt` to show the saved output.

---

## 7. Quick Cheat Sheet for the Short/Typo Names in `main.cpp`

So you don't get confused while explaining the code:
- `nm`, `ag`, `phn` = name, age, phone
- `heartRat`, `temprature`, `oxygnLvl`, `painScroe` = heart rate, temperature, oxygen level, pain score
- `EmergncyPatient`, `needsAmbulnce` = EmergencyPatient, needsAmbulance
- `HosptalSystem`, `addPateint`, `serchPateint`, `addDoctr`, `showDoctrs`, `saveToFil` = HospitalSystem, addPatient, searchPatient, addDoctor, showDoctors, saveToFile
- `calcPriorty`, `calcBil`, `showDetls`, `chkAvail` = calculatePriority, calculateBill, showDetails, checkAvailability
