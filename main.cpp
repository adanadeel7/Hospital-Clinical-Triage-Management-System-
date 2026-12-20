#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <limits>

using namespace std;

class Vitals {
private:
    int heartRat;
    float temprature;
    int oxygnLvl;
    int painScroe;

public:
    Vitals() {
        heartRat = 75;
        temprature = 98.6f;
        oxygnLvl = 98;
        painScroe = 1;
    }

    void inputVitls() {
        cout << "Enter Heart Rate (bpm): ";
        cin >> heartRat;
        cout << "Enter Body Temp (F): ";
        cin >> temprature;
        cout << "Enter Oxygen Level (%): ";
        cin >> oxygnLvl;
        cout << "Enter Pain Level (1 to 10): ";
        cin >> painScroe;
        if (painScroe < 1) painScroe = 1;
        if (painScroe > 10) painScroe = 10;
    }

    void showVitls() const {
        cout << "  Vitals -> HR: " << heartRat << " bpm | Temp: " << temprature
             << " F | O2: " << oxygnLvl << "% | Pain: " << painScroe << "/10" << endl;
    }

    int getHeartRat() const { return heartRat; }
    float getTemp() const { return temprature; }
    int getOxygn() const { return oxygnLvl; }
    int getPain() const { return painScroe; }
};

class Person {
protected:
    string nm;
    int ag;
    string phn;

public:
    Person(string n = "", int a = 0, string p = "") {
        nm = n;
        ag = a;
        phn = p;
    }

    virtual ~Person() {}

    virtual void showDetls() const = 0;

    string getNm() const { return nm; }
    int getAg() const { return ag; }
    string getPhn() const { return phn; }
};

class Doctor : public Person {
private:
    int docId;
    string specilty;
    bool isAvailble;

public:
    Doctor(int id, string n, int a, string p, string sp)
        : Person(n, a, p) {
        docId = id;
        specilty = sp;
        isAvailble = true;
    }

    void showDetls() const override {
        cout << "Doc ID: " << docId << " | Dr. " << nm << " (" << specilty << ")"
             << " | Age: " << ag << " | Phone: " << phn
             << " | Status: " << (isAvailble ? "Free" : "Busy") << endl;
    }

    int getDocId() const { return docId; }
    string getSpec() const { return specilty; }
    bool chkAvail() const { return isAvailble; }
    void setAvail(bool st) { isAvailble = st; }
};

class Patient : public Person {
protected:
    int patId;
    string symptms;
    Vitals vitls;
    int priorty;
    bool isTreated;
    string assignDoc;
    static int idCountr;

public:
    Patient(string n, int a, string p, string sym, Vitals v)
        : Person(n, a, p) {
        patId = ++idCountr;
        symptms = sym;
        vitls = v;
        priorty = 0;
        isTreated = false;
        assignDoc = "None";
    }

    virtual ~Patient() {}

    virtual void calcPriorty() = 0;
    virtual double calcBil() const = 0;
    virtual string getPatType() const = 0;

    string getTriageTag() const {
        if (priorty >= 75) return "RED - CRITICAL";
        if (priorty >= 45) return "YELLOW - URGENT";
        return "GREEN - NORMAL";
    }

    void showDetls() const override {
        cout << "-----------------------------------------" << endl;
        cout << "Patient ID: " << patId << " (" << getPatType() << ")" << endl;
        cout << "Name: " << nm << " | Age: " << ag << " | Phone: " << phn << endl;
        cout << "Symptoms: " << symptms << endl;
        vitls.showVitls();
        cout << "Priority Score: " << priorty << " [" << getTriageTag() << "]" << endl;
        cout << "Status: " << (isTreated ? "Treated" : "Waiting")
             << " | Doctor: " << assignDoc << endl;
    }

    bool operator>(const Patient& other) const {
        return priorty > other.priorty;
    }

    int getPatId() const { return patId; }
    int getPriorty() const { return priorty; }
    bool getTreated() const { return isTreated; }
    string getSymptms() const { return symptms; }
    string getAssignDoc() const { return assignDoc; }

    void markTreated(string dName) {
        isTreated = true;
        assignDoc = dName;
    }

    static int getTotalPats() {
        return idCountr - 100;
    }
};

int Patient::idCountr = 100;

class EmergncyPatient : public Patient {
private:
    bool needsAmbulnce;
    int traumaLvl;

public:
    EmergncyPatient(string n, int a, string p, string sym, Vitals v, bool amb, int tr)
        : Patient(n, a, p, sym, v) {
        needsAmbulnce = amb;
        traumaLvl = tr;
        if (traumaLvl < 1) traumaLvl = 1;
        if (traumaLvl > 3) traumaLvl = 3;
        calcPriorty();
    }

    void calcPriorty() override {
        int scr = 35;
        scr += traumaLvl * 15;
        if (needsAmbulnce) scr += 10;
        if (vitls.getOxygn() < 90) scr += 25;
        else if (vitls.getOxygn() < 95) scr += 10;
        if (vitls.getHeartRat() > 120 || vitls.getHeartRat() < 50) scr += 15;
        if (vitls.getTemp() >= 103.0f) scr += 10;
        scr += vitls.getPain() * 2;
        if (scr > 100) scr = 100;
        priorty = scr;
    }

    double calcBil() const override {
        double tot = 2000.0;
        if (needsAmbulnce) tot += 1500.0;
        tot += traumaLvl * 800.0;
        return tot;
    }

    string getPatType() const override {
        return "Emergency";
    }

    void showDetls() const override {
        Patient::showDetls();
        cout << "Trauma Level: " << traumaLvl << "/3 | Ambulance: "
             << (needsAmbulnce ? "Yes" : "No") << endl;
    }
};

class NormalPatient : public Patient {
private:
    bool hasAppt;
    int waitMins;

public:
    NormalPatient(string n, int a, string p, string sym, Vitals v, bool appt, int wm)
        : Patient(n, a, p, sym, v) {
        hasAppt = appt;
        waitMins = wm;
        calcPriorty();
    }

    void calcPriorty() override {
        int scr = 10;
        if (vitls.getTemp() >= 101.0f) scr += 10;
        if (vitls.getOxygn() < 95) scr += 15;
        if (vitls.getHeartRat() > 110) scr += 10;
        scr += vitls.getPain() * 2;
        scr += waitMins / 15;
        if (hasAppt) scr += 5;
        if (scr > 70) scr = 70;
        priorty = scr;
    }

    double calcBil() const override {
        double tot = 800.0;
        if (hasAppt) tot -= 150.0;
        return tot;
    }

    string getPatType() const override {
        return "Normal OPD";
    }

    void showDetls() const override {
        Patient::showDetls();
        cout << "Appointment: " << (hasAppt ? "Yes" : "No")
             << " | Waiting Time: " << waitMins << " mins" << endl;
    }
};

class HosptalSystem {
private:
    vector<Patient*> patList;
    vector<Doctor> docList;
    int nxtDocId;

    void clrInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    HosptalSystem() {
        nxtDocId = 1;
        docList.push_back(Doctor(nxtDocId++, "Ali Khan", 42, "0300-1122334", "Emergency"));
        docList.push_back(Doctor(nxtDocId++, "Sara Ahmed", 35, "0321-4455667", "Cardiology"));
        docList.push_back(Doctor(nxtDocId++, "Bilal Raza", 38, "0333-9988776", "General Medicine"));
    }

    ~HosptalSystem() {
        for (size_t i = 0; i < patList.size(); i++) {
            delete patList[i];
        }
        patList.clear();
    }

    void addPateint() {
        int typ;
        cout << "\n--- Admit New Patient ---" << endl;
        cout << "1. Emergency Patient" << endl;
        cout << "2. Normal OPD Patient" << endl;
        cout << "Select type: ";
        cin >> typ;

        if (typ != 1 && typ != 2) {
            cout << "Invalid patient type." << endl;
            return;
        }

        clrInput();
        string n, p, s;
        int a;

        cout << "Enter Name: ";
        getline(cin, n);
        cout << "Enter Age: ";
        cin >> a;
        clrInput();
        cout << "Enter Phone: ";
        getline(cin, p);
        cout << "Enter Symptoms: ";
        getline(cin, s);

        Vitals v;
        v.inputVitls();

        Patient* newPat = nullptr;

        if (typ == 1) {
            int ambIn, tr;
            cout << "Came in Ambulance? (1 = Yes, 0 = No): ";
            cin >> ambIn;
            cout << "Trauma Level (1 = Mild, 2 = Serious, 3 = Severe): ";
            cin >> tr;
            newPat = new EmergncyPatient(n, a, p, s, v, ambIn == 1, tr);
        } else {
            int appIn, wm;
            cout << "Has Appointment? (1 = Yes, 0 = No): ";
            cin >> appIn;
            cout << "Already waited how many mins?: ";
            cin >> wm;
            newPat = new NormalPatient(n, a, p, s, v, appIn == 1, wm);
        }

        patList.push_back(newPat);
        cout << "\nPatient admitted! ID is: " << newPat->getPatId()
             << " | Triage: " << newPat->getTriageTag()
             << " (Score: " << newPat->getPriorty() << ")" << endl;
    }

    void showAllPats() const {
        if (patList.empty()) {
            cout << "\nNo patients in system yet." << endl;
            return;
        }
        cout << "\n=== All Patients (" << Patient::getTotalPats() << ") ===" << endl;
        for (size_t i = 0; i < patList.size(); i++) {
            patList[i]->showDetls();
        }
    }

    void showTriageQ() const {
        vector<Patient*> waitQ;
        for (size_t i = 0; i < patList.size(); i++) {
            if (!patList[i]->getTreated()) {
                waitQ.push_back(patList[i]);
            }
        }

        if (waitQ.empty()) {
            cout << "\nNo waiting patients right now." << endl;
            return;
        }

        sort(waitQ.begin(), waitQ.end(), [](Patient* a, Patient* b) {
            return *a > *b;
        });

        cout << "\n=== Triage Queue (Most Urgent First) ===" << endl;
        for (size_t i = 0; i < waitQ.size(); i++) {
            cout << i + 1 << ". [ID " << waitQ[i]->getPatId() << "] "
                 << waitQ[i]->getNm() << " - " << waitQ[i]->getPatType()
                 << " | Score: " << waitQ[i]->getPriorty()
                 << " (" << waitQ[i]->getTriageTag() << ")" << endl;
        }
    }

    void treatNextPat() {
        Patient* bestPat = nullptr;
        for (size_t i = 0; i < patList.size(); i++) {
            if (!patList[i]->getTreated()) {
                if (bestPat == nullptr || *patList[i] > *bestPat) {
                    bestPat = patList[i];
                }
            }
        }

        if (bestPat == nullptr) {
            cout << "\nAll patients are already treated or queue is empty." << endl;
            return;
        }

        string chosenDoc = "On-Duty Doctor";
        for (size_t i = 0; i < docList.size(); i++) {
            if (docList[i].chkAvail()) {
                chosenDoc = "Dr. " + docList[i].getNm();
                docList[i].setAvail(false);
                break;
            }
        }

        bestPat->markTreated(chosenDoc);

        cout << "\n--- Treating Next Patient ---" << endl;
        cout << "Patient: " << bestPat->getNm() << " (ID: " << bestPat->getPatId() << ")" << endl;
        cout << "Category: " << bestPat->getTriageTag() << " (Score: " << bestPat->getPriorty() << ")" << endl;
        cout << "Assigned Doctor: " << chosenDoc << endl;
        cout << "Total Bill: Rs. " << bestPat->calcBil() << endl;
        cout << "Done! Patient marked as treated." << endl;
    }

    Patient* findPat(int id) const {
        for (size_t i = 0; i < patList.size(); i++) {
            if (patList[i]->getPatId() == id) {
                return patList[i];
            }
        }
        return nullptr;
    }

    Patient* findPat(string name) const {
        for (size_t i = 0; i < patList.size(); i++) {
            if (patList[i]->getNm() == name) {
                return patList[i];
            }
        }
        return nullptr;
    }

    void serchPateint() {
        int ch;
        cout << "\nSearch by: 1. ID  2. Name : ";
        cin >> ch;

        Patient* res = nullptr;
        if (ch == 1) {
            int id;
            cout << "Enter Patient ID: ";
            cin >> id;
            res = findPat(id);
        } else if (ch == 2) {
            clrInput();
            string nm;
            cout << "Enter exact Name: ";
            getline(cin, nm);
            res = findPat(nm);
        } else {
            cout << "Wrong option." << endl;
            return;
        }

        if (res != nullptr) {
            cout << "\nPatient Found:" << endl;
            res->showDetls();
            cout << "Estimated Bill: Rs. " << res->calcBil() << endl;
        } else {
            cout << "Sorry, patient not found." << endl;
        }
    }

    void addDoctr() {
        clrInput();
        string n, p, sp;
        int a;
        cout << "\n--- Add New Doctor ---" << endl;
        cout << "Name: ";
        getline(cin, n);
        cout << "Age: ";
        cin >> a;
        clrInput();
        cout << "Phone: ";
        getline(cin, p);
        cout << "Specialty: ";
        getline(cin, sp);

        docList.push_back(Doctor(nxtDocId++, n, a, p, sp));
        cout << "Doctor added successfully." << endl;
    }

    void showDoctrs() const {
        cout << "\n=== Doctors List ===" << endl;
        for (size_t i = 0; i < docList.size(); i++) {
            docList[i].showDetls();
        }
    }

    void freeAllDocs() {
        for (size_t i = 0; i < docList.size(); i++) {
            docList[i].setAvail(true);
        }
        cout << "\nAll doctors are now free for next shift." << endl;
    }

    void saveToFil() const {
        ofstream fout("records.txt");
        if (!fout) {
            cout << "Could not open records.txt!" << endl;
            return;
        }
        fout << "Hospital Triage Records\n";
        fout << "=======================\n";
        for (size_t i = 0; i < patList.size(); i++) {
            fout << "ID: " << patList[i]->getPatId()
                 << " | Name: " << patList[i]->getNm()
                 << " | Type: " << patList[i]->getPatType()
                 << " | Priority: " << patList[i]->getPriorty()
                 << " (" << patList[i]->getTriageTag() << ")"
                 << " | Treated: " << (patList[i]->getTreated() ? "Yes" : "No")
                 << " | Bill: Rs. " << patList[i]->calcBil() << "\n";
        }
        fout.close();
        cout << "\nRecords saved to records.txt!" << endl;
    }

    void runMenu() {
        int ch = 0;
        while (ch != 9) {
            cout << "\n====== Hospital Triage System ======" << endl;
            cout << "1. Admit Patient" << endl;
            cout << "2. Show Triage Queue" << endl;
            cout << "3. Treat Next Patient" << endl;
            cout << "4. Show All Patients" << endl;
            cout << "5. Search Patient" << endl;
            cout << "6. Show Doctors" << endl;
            cout << "7. Add Doctor / Reset Doctor Shift" << endl;
            cout << "8. Save Records to File" << endl;
            cout << "9. Exit" << endl;
            cout << "Enter choice: ";
            cin >> ch;

            if (cin.fail()) {
                clrInput();
                cout << "Please enter a valid number." << endl;
                continue;
            }

            if (ch == 1) addPateint();
            else if (ch == 2) showTriageQ();
            else if (ch == 3) treatNextPat();
            else if (ch == 4) showAllPats();
            else if (ch == 5) serchPateint();
            else if (ch == 6) showDoctrs();
            else if (ch == 7) {
                int sub;
                cout << "1. Add Doctor  2. Free All Doctors : ";
                cin >> sub;
                if (sub == 1) addDoctr();
                else if (sub == 2) freeAllDocs();
                else cout << "Wrong choice." << endl;
            }
            else if (ch == 8) saveToFil();
            else if (ch == 9) cout << "Exiting... Bye!" << endl;
            else cout << "Wrong choice, try again." << endl;
        }
    }
};

int main() {
    HosptalSystem hosp;
    hosp.runMenu();
    return 0;
}
