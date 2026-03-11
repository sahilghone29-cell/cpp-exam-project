#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

class Certificate {
public:
    int certID;
    string name;
    string course;
    string date;
    string grade;

    void input() {
        cout << "Enter Certificate ID: ";
        cin >> certID;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Course/Event: ";
        getline(cin, course);

        cout << "Enter Date: ";
        getline(cin, date);

        cout << "Enter Grade: ";
        getline(cin, grade);
    }

    void display() {
        cout << "\nCertificate ID: " << certID << endl;
        cout << "Name: " << name << endl;
        cout << "Course/Event: " << course << endl;
        cout << "Date: " << date << endl;
        cout << "Grade: " << grade << endl;
    }
};

class FileManager {
public:
    static void saveCertificate(Certificate c) {
        ofstream file("certificates.txt", ios::app);
        file << c.certID << "|"
             << c.name << "|"
             << c.course << "|"
             << c.date << "|"
             << c.grade << endl;
        file.close();
    }

    static vector<Certificate> loadCertificates() {
        vector<Certificate> list;
        ifstream file("certificates.txt");

        Certificate c;
        string line;

        while (getline(file, line)) {
            size_t pos = 0;

            pos = line.find("|");
            c.certID = stoi(line.substr(0, pos));
            line.erase(0, pos + 1);

            pos = line.find("|");
            c.name = line.substr(0, pos);
            line.erase(0, pos + 1);

            pos = line.find("|");
            c.course = line.substr(0, pos);
            line.erase(0, pos + 1);

            pos = line.find("|");
            c.date = line.substr(0, pos);
            line.erase(0, pos + 1);

            c.grade = line;

            list.push_back(c);
        }

        file.close();
        return list;
    }
};

class CertificateGenerator {
public:
    void generateCertificate() {
        Certificate c;
        c.input();
        FileManager::saveCertificate(c);

        cout << "\nCertificate Generated Successfully!\n";
    }
};

class CertificateRepository {
public:
    void searchCertificate() {
        int id;
        cout << "Enter Certificate ID: ";
        cin >> id;

        vector<Certificate> list = FileManager::loadCertificates();

        for (auto &c : list) {
            if (c.certID == id) {
                cout << "\nCertificate Found\n";
                c.display();
                return;
            }
        }

        cout << "\nCertificate Not Found\n";
    }

    void showAllCertificates() {
        vector<Certificate> list = FileManager::loadCertificates();

        if (list.empty()) {
            cout << "No Certificates Found\n";
            return;
        }

        for (auto &c : list) {
            c.display();
            cout << "----------------------\n";
        }
    }
};

class VerificationSystem {
public:
    void verifyCertificate() {
        int id;
        cout << "Enter Certificate ID for Verification: ";
        cin >> id;

        vector<Certificate> list = FileManager::loadCertificates();

        for (auto &c : list) {
            if (c.certID == id) {
                cout << "\nCertificate is VALID\n";
                c.display();
                return;
            }
        }

        cout << "\nCertificate is INVALID\n";
    }
};

class AdminModule {
public:
    void issueCertificate() {
        CertificateGenerator gen;
        gen.generateCertificate();
    }

    void viewHistory() {
        CertificateRepository repo;
        repo.showAllCertificates();
    }
};

int main() {

    CertificateGenerator generator;
    CertificateRepository repository;
    VerificationSystem verifier;
    AdminModule admin;

    int choice;

    while (true) {

        cout << "\n===== Digital Certificate System =====\n";
        cout << "1. Generate Certificate\n";
        cout << "2. Search Certificate\n";
        cout << "3. Verify Certificate\n";
        cout << "4. View All Certificates\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";

        cin >> choice;

        switch (choice) {

        case 1:
            admin.issueCertificate();
            break;

        case 2:
            repository.searchCertificate();
            break;

        case 3:
            verifier.verifyCertificate();
            break;

        case 4:
            admin.viewHistory();
            break;

        case 5:
            cout << "Exiting System...\n";
            return 0;

        default:
            cout << "Invalid Choice\n";
        }
    }
}