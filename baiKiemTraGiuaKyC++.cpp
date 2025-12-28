#include <iostream>
#include <vector>
#include <string>
#include <limits>  
using namespace std;

class Employee {
private:
    int id;          // ma nhan vien
    string name;     // ten nhan cien
    float salary;    // luong

public:
    Employee() {
        id = 0;
        name = "";
        salary = 0;
    }

    Employee(int id, string name, float salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
    }

    void input(int id) {
        this->id = id;

        cout << "Nhap ten nhan vien: ";
        getline(cin, name);

        //kiem tra luong hop le
        while (true) {
            cout << "Nhap luong nhan vien: ";
            cin >> salary;

            if (cin.fail() || salary < 0) {
                cout << "Luong khong hop le. Vui long nhap lai!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                cin.ignore();
                break;
            }
        }
    }

    //Hien thi thong tin
    void printInfo() {
        cout << "ID: " << id
             << " - Ten: " << name
             << " - Luong: " << salary
             << endl;
    }

    int getId() {
        return id;
    }

    void setSalary(float salary) {
        this->salary = salary;
    }
};

class EmployeeManager {
private:
    vector<Employee> list;   
    int nextId;              

public:
    EmployeeManager() {
        nextId = 3001;
    }

    // Them nhan vien
    void addEmployee() {
        Employee emp;
        emp.input(nextId);
        list.push_back(emp);

        cout << "Them nhan vien thanh cong voi ID: "
             << nextId << endl;

        nextId++;
    }

    //Hien thi danh sach
    void showAll() {
        if (list.empty()) {
            cout << "Danh sach nhan vien rong!" << endl;
        } else {
            cout << "----- DANH SACH NHAN VIEN -----" << endl;
            for (auto &emp : list) {
                emp.printInfo();
            }
        }
    }

    // Cap nhat luong bang ID
    void updateSalaryById() {
        int id;
        cout << "Nhap ma nhan vien can cap nhat luong: ";
        cin >> id;
        cin.ignore();

        bool found = false;
        for (auto &emp : list) {
            if (emp.getId() == id) {
                float newSalary;

                while (true) {
                    cout << "Nhap luong moi: ";
                    cin >> newSalary;

                    if (cin.fail() || newSalary < 0) {
                        cout << "Luong khong hop le. Vui long nhap lai!" << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    } else {
                        cin.ignore();
                        emp.setSalary(newSalary);
                        cout << "Cap nhat luong thanh cong!" << endl;
                        break;
                    }
                }

                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Khong tim thay nhan vien voi ID: "
                 << id << endl;
        }
    }

    //Xoa nhan vien theo ID
    void deleteById() {
        int id;
        cout << "Nhap ma nhan vien can xoa: ";
        cin >> id;
        cin.ignore();

        bool found = false;
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->getId() == id) {
                list.erase(it);
                cout << "Xoa nhan vien thanh cong!" << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Khong tim thay nhan vien voi ID: "
                 << id << endl;
        }
    }
    
    void menu() {
        int choice;
        do {
            cout << "\n----- MENU -----" << endl;
            cout << "1. Them nhan vien" << endl;
            cout << "2. Hien thi danh sach" << endl;
            cout << "3. Cap nhat luong" << endl;
            cout << "4. Xoa nhan vien" << endl;
            cout << "5. Thoat" << endl;
            cout << "----------------" << endl;
            while (true) {
                cout << "Nhap lua chon: ";
                cin >> choice;

                if (cin.fail() || choice < 1 || choice > 5) {
                    cout << "Lua chon khong hop le. Vui long nhap lai!" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    cin.ignore();
                    break;
                }
            }

            switch (choice) {
                case 1:
                    addEmployee();
                    break;
                case 2:
                    showAll();
                    break;
                case 3:
                    updateSalaryById();
                    break;
                case 4:
                    deleteById();
                    break;
                case 5:
                    cout << "Thoat chuong trinh." << endl;
                    break;
            }
        } while (choice != 5);
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}