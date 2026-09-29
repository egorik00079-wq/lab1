#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <limits>
#include <iomanip>
#include <regex>

using namespace std;

// 1. Базовый класс Персона
class Person {
protected:
    string fullName;
    int age;

public:
    Person(const string& name, int age) {
        setFullName(name);
        setAge(age);
    }

    virtual ~Person() = default;

    void setFullName(const string& name) {
        if (name.empty()) {
            throw invalid_argument("ФИО не может быть пустым.");
        }
        if (name.length() > 35) {
            throw invalid_argument("ФИО не должно превышать 35 символов.");
        }
        fullName = name;
    }

    void setAge(int a) {
        if (a < 16 || a > 100) {
            throw out_of_range("Возраст должен быть от 16 до 100 лет (не более 3 цифр).");
        }
        age = a;
    }

    string getFullName() const { return fullName; }
    int getAge() const { return age; }

    virtual string getRole() const = 0;

    // Вывод базовых колонок таблицы: Роль (21) | ФИО (36) | Возраст (4)
    virtual void printInfo() const {
        cout << left
            << setw(21) << getRole() << " | "
            << setw(36) << fullName << " | "
            << setw(4) << age << " | ";
    }
};

// 2. Класс Студент
class Student : virtual public Person {
private:
    string group;

public:
    Student(const string& name, int age, const string& group)
        : Person(name, age) {
        setGroup(group);
    }

    void setGroup(const string& g) {
        if (g.empty()) {
            throw invalid_argument("Название группы не может быть пустым.");
        }
        if (g.length() > 9) {
            throw invalid_argument("Название группы не должно превышать 9 символов.");
        }
        group = g;
    }

    string getGroup() const { return group; }
    string getRole() const override { return "Студент"; }

    void printInfo() const override {
        Person::printInfo();
        cout << left
            << setw(10) << group << " | "
            << setw(28) << "-" << " | "
            << setw(20) << "-" << "\n";
    }
};

// 3. Класс Преподаватель
class Teacher : virtual public Person {
private:
    string subject;

public:
    Teacher(const string& name, int age, const string& subject)
        : Person(name, age) {
        setSubject(subject);
    }

    void setSubject(const string& subj) {
        if (subj.empty()) {
            throw invalid_argument("Дисциплина не может быть пустой.");
        }
        if (subj.length() > 27) {
            throw invalid_argument("Название дисциплины не должно превышать 27 символов.");
        }
        subject = subj;
    }

    string getSubject() const { return subject; }
    string getRole() const override { return "Преподаватель"; }

    void printInfo() const override {
        Person::printInfo();
        cout << left
            << setw(10) << "-" << " | "
            << setw(28) << subject << " | "
            << setw(20) << "-" << "\n";
    }
};

// 4. Класс Заведующий кафедрой
class DepartmentHead : public Teacher {
private:
    string departmentName;

public:
    DepartmentHead(const string& name, int age, const string& subject, const string& dept)
        : Person(name, age), Teacher(name, age, subject) {
        setDepartmentName(dept);
    }

    void setDepartmentName(const string& dept) {
        if (dept.empty()) {
            throw invalid_argument("Название кафедры не может быть пустым.");
        }
        if (dept.length() > 20) {
            throw invalid_argument("Название кафедры не должно превышать 20 символов.");
        }
        departmentName = dept;
    }

    string getDepartmentName() const { return departmentName; }
    string getRole() const override { return "Заведующий кафедрой"; }

    void printInfo() const override {
        Person::printInfo();
        cout << left
            << setw(10) << "-" << " | "
            << setw(28) << getSubject() << " | "
            << setw(20) << departmentName << "\n";
    }
};

// 5. Класс Аспирант-ассистент (множественное наследование)
class TeachingAssistant : public Student, public Teacher {
public:
    TeachingAssistant(const string& name, int age, const string& group, const string& subject)
        : Person(name, age), Student(name, age, group), Teacher(name, age, subject) {}

    string getRole() const override { return "Аспирант-ассистент"; }

    void printInfo() const override {
        Person::printInfo();
        cout << left
            << setw(10) << getGroup() << " | "
            << setw(28) << getSubject() << " | "
            << setw(20) << "-" << "\n";
    }
};

// Структура для описания одной пары в расписании
struct Lesson {
    string subject;
    string dayOfWeek;
    string timeSlot;
    string room;
    string group;
    string teacherName;
};

void validateTimeSlot(const string& slot) {
    static const regex timePattern(R"(^([01]\d|2[0-3]):([0-5]\d)-([01]\d|2[0-3]):([0-5]\d)$)");
    smatch match;

    if (!regex_match(slot, match, timePattern)) {
        throw invalid_argument("Неверный формат времени! Используйте строго шаблон ЧЧ:ММ-ЧЧ:ММ (например, 09:20-10:50).");
    }

    int startH = stoi(match[1].str());
    int startM = stoi(match[2].str());
    int endH = stoi(match[3].str());
    int endM = stoi(match[4].str());

    if (startH * 60 + startM >= endH * 60 + endM) {
        throw logic_error("Время окончания пары должно быть позже времени начала.");
    }
}
 
// Вспомогательные функции для безопасного ввода
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInputBuffer();
            return value;
        }
        cout << "Ошибка: введите целое число.\n";
        clearInputBuffer();
    }
}

string chooseSubject() {
    cout << "\nВыберите дисциплину:\n"
        << "1. Электротехника\n"
        << "2. Математический анализ\n"
        << "3. Технологии программирования\n";
    while (true) {
        int choice = readInt("Ваш выбор (1-3): ");
        switch (choice) {
        case 1: return "Электротехника";
        case 2: return "Математический анализ";
        case 3: return "Технологии программирования";
        default: cout << "Неверный выбор. Повторите.\n";
        }
    }
}

string chooseDay() {
    const vector<string> days = {
        "Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота"
    };
    cout << "\nВыберите день недели:\n";
    for (size_t i = 0; i < days.size(); ++i) {
        cout << i + 1 << ". " << days[i] << "\n";
    }
    while (true) {
        int choice = readInt("Ваш выбор (1-6): ");
        if (choice >= 1 && choice <= 6) {
            return days[choice - 1];
        }
        cout << "Неверный выбор. Повторите.\n";
    }
}

// Печать шапки и строк таблицы расписания
void printScheduleHeader() {
    cout << string(128, '-') << "\n"
        << left
        << setw(12) << "День недели" << " | "
        << setw(14) << "Время" << " | "
        << setw(28) << "Дисциплина" << " | "
        << setw(10) << "Группа" << " | "
        << setw(16) << "Аудитория" << " | "
        << setw(35) << "Преподаватель" << "\n"
        << string(128, '-') << "\n";
}

void printLessonRow(const Lesson& l) {
    cout << left
        << setw(12) << l.dayOfWeek << " | "
        << setw(14) << l.timeSlot << " | "
        << setw(28) << l.subject << " | "
        << setw(10) << l.group << " | "
        << setw(16) << l.room << " | "
        << setw(35) << l.teacherName << "\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Person*> universityPeople;
    vector<Lesson> schedule;

    // Предзаполненные данные для демонстрации
    universityPeople.push_back(new DepartmentHead("Смирнов Алексей Петрович", 52, "Электротехника", "Кафедра ЭТ и Э"));
    universityPeople.push_back(new Teacher("Иванова Елена Сергеевна", 38, "Математический анализ"));
    universityPeople.push_back(new TeachingAssistant("Козлов Дмитрий Андреевич", 24, "АСП-24", "Технологии программирования"));
    universityPeople.push_back(new Student("Соколов Максим", 19, "ИВТ-21"));

    schedule.push_back({ "Электротехника", "Понедельник", "09:00-10:30", "Ауд. 305", "ИВТ-21", "Смирнов Алексей Петрович" });
    schedule.push_back({ "Математический анализ", "Вторник", "10:45-12:15", "Ауд. 210", "ИВТ-21", "Иванова Елена Сергеевна" });
    schedule.push_back({ "Технологии программирования", "Среда", "13:00-14:30", "Комп. класс 402", "ИВТ-21", "Козлов Дмитрий Андреевич" });
        
    bool running = true;
    while (running) {
        cout << "\n=== СИСТЕМА УПРАВЛЕНИЯ РАСПИСАНИЕМ ===\n"
            << "1. Добавить студента\n"
            << "2. Добавить преподавателя\n"
            << "3. Добавить заведующего кафедрой\n"
            << "4. Добавить аспиранта-ассистента (множественное наследование)\n"
            << "5. Добавить пару в расписание\n"
            << "6. Показать всё расписание\n"
            << "7. Показать расписание по предмету\n"
            << "8. Показать всех участников учебного процесса\n"
            << "0. Выход\n";

        int choice = readInt("Выберите действие: ");

        try {
            switch (choice) {
            case 1: {
                string name, group;
                cout << "Введите ФИО студента (до 35 симв.): ";
                getline(cin, name);
                int age = readInt("Введите возраст (16-100): ");
                cout << "Введите учебную группу (до 9 симв.): ";
                getline(cin, group);

                universityPeople.push_back(new Student(name, age, group));
                cout << "Студент успешно добавлен!\n";
                break;
            }
            case 2: {
                string name;
                cout << "Введите ФИО преподавателя (до 35 симв.): ";
                getline(cin, name);
                int age = readInt("Введите возраст (16-100): ");
                string subject = chooseSubject();

                universityPeople.push_back(new Teacher(name, age, subject));
                cout << "Преподаватель успешно добавлен!\n";
                break;
            }
            case 3: {
                string name, dept;
                cout << "Введите ФИО заведующего кафедрой (до 35 симв.): ";
                getline(cin, name);
                int age = readInt("Введите возраст (16-100): ");
                string subject = chooseSubject();
                cout << "Введите название кафедры (до 20 симв.): ";
                getline(cin, dept);
                universityPeople.push_back(new DepartmentHead(name, age, subject, dept));
                cout << "Заведующий кафедрой успешно добавлен!\n";
                break;
            }
            case 4: {
                string name, group;
                cout << "Введите ФИО аспиранта-ассистента (до 35 симв.): ";
                getline(cin, name);
                int age = readInt("Введите возраст (16-100): ");
                cout << "Введите группу аспирантуры (до 9 симв.): ";
                getline(cin, group);
                string subject = chooseSubject();
                universityPeople.push_back(new TeachingAssistant(name, age, group, subject));
                cout << "Аспирант-ассистент успешно добавлен!\n";
                break;
            }
            case 5: {
                string subject = chooseSubject();
                vector<Teacher*> availableTeachers;
                for (Person* p : universityPeople) {
                    Teacher* t = dynamic_cast<Teacher*>(p);
                    if (t && t->getSubject() == subject) {
                        availableTeachers.push_back(t);
                    }
                }
                if (availableTeachers.empty()) {
                    cout << "Нет преподавателей по предмету \"" << subject << "\".\n";
                    break;
                }
                cout << "\nДоступные преподаватели:\n";
                for (size_t i = 0; i < availableTeachers.size(); ++i) {
                    cout << i + 1 << ". " << availableTeachers[i]->getFullName()
                        << " (" << availableTeachers[i]->getRole() << ")\n";
                }
                int tIndex = readInt("Выберите преподавателя: ") - 1;
                if (tIndex < 0 || tIndex >= static_cast<int>(availableTeachers.size())) {
                    throw out_of_range("Выбран несуществующий номер преподавателя.");
                }
                string day = chooseDay();
                string timeSlot, room, group;
                cout << "Введите время пары (строго в формате 09:00-10:30): ";
                getline(cin, timeSlot);
                validateTimeSlot(timeSlot);

                cout << "Введите аудиторию (до 15 симв., напр. Ауд. 305): ";
                getline(cin, room);
                cout << "Введите группу (до 9 симв., напр. ИВТ-21): ";
                getline(cin, group);
                if (room.empty() || group.empty()) {
                    throw invalid_argument("Аудитория и группа не могут быть пустыми.");
                }
                if (timeSlot.length() > 13) {
                    throw invalid_argument("Время пары не должно превышать 13 символов.");
                }
                if (room.length() > 15) {
                    throw invalid_argument("Название аудитории не должно превышать 15 символов.");
                }
                if (group.length() > 9) {
                    throw invalid_argument("Название группы не должно превышать 9 символов.");
                }
                string selectedTeacher = availableTeachers[tIndex]->getFullName();
                // Проверка накладок в расписании
                for (const auto& l : schedule) {
                    if (l.dayOfWeek == day && l.timeSlot == timeSlot && l.teacherName == selectedTeacher) {
                        throw logic_error("Накладка в расписании: этот преподаватель уже занят в данное время!");
                    }
                    if (l.dayOfWeek == day && l.timeSlot == timeSlot && l.room == room) {
                        throw logic_error("Накладка в расписании: эта аудитория уже занята в данное время!");
                    }
                }
                schedule.push_back({
                subject, day, timeSlot, room, group, selectedTeacher
                    });
                cout << "Пара успешно добавлена в расписание!\n";
                break;
            }
            case 6: {
                if (schedule.empty()) {
                    cout << "Расписание пусто.\n";
                    break;
                }
                cout << "\n--- ОБЩЕЕ РАСПИСАНИЕ ---\n";
                printScheduleHeader();
                for (const auto& l : schedule) {
                    printLessonRow(l);
                }
                cout << string(128, '-') << "\n";
                break;
            }
            case 7: {
                string targetSubject = chooseSubject();
                cout << "\n--- РАСПИСАНИЕ: " << targetSubject << " ---\n";
                bool found = false;
                for (const auto& l : schedule) {
                    if (l.subject == targetSubject) {
                        if (!found) {
                            printScheduleHeader();
                        }
                        printLessonRow(l);
                        found = true;
                    }
                }
                if (found) {
                    cout << string(128, '-') << "\n";
                }
                else {
                    cout << "Занятий по этой дисциплине пока нет.\n";
                }
                break;
            }
            case 8: {
                cout << "\n--- СПИСОК УЧАСТНИКОВ ---\n"
                    << string(133, '-') << "\n"
                    << left
                    << setw(21) << "Роль" << " | "
                    << setw(36) << "ФИО" << " | "
                    << setw(4) << "Возр" << " | "
                    << setw(10) << "Группа" << " | "
                    << setw(28) << "Дисциплина" << " | "
                    << setw(20) << "Кафедра" << "\n"
                    << string(133, '-') << "\n";
                for (const Person* p : universityPeople) {
                    p->printInfo();
                }
                cout << string(133, '-') << "\n";
                break;
            }
            case 0:
                running = false;
                break;
            default:
                cout << "Неизвестная команда.\n";
            }
        }
        catch (const out_of_range& e) {
            cout << "[Ошибка диапазона]: " << e.what() << "\n";
        }
        catch (const invalid_argument& e) {
            cout << "[Ошибка аргумента]: " << e.what() << "\n";
        }
        catch (const logic_error& e) {
            cout << "[Логическая ошибка]: " << e.what() << "\n";
        }
        catch (const exception& e) {
            cout << "[Неизвестная ошибка]: " << e.what() << "\n";
        }
    }
    // Освобождение динамической памяти
    for (Person* p : universityPeople) {
        delete p;
    }
    return 0;
}