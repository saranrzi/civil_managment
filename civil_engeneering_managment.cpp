#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include <fstream>
using namespace std;

class Resource {
private:
    string name;
    double quantity;
    double price;
    string measurment;
public:
    Resource () : name(""), quantity(0), price(0), measurment("") {}
    Resource (string name, double quantity, double price, string measurment) : name(name), quantity(quantity),
    price(price), measurment(measurment) {}
    string getName() const { return name; }
    double getQuantity() const { return quantity; }
    double getPrice() const { return price; }
    string getMeasurment() const { return measurment; }
    void setQuantity(double newQuantity) { quantity = newQuantity; }
    void setPrice(double newPrice) { price = newPrice; }
    void addQuantity(double q) { quantity += q; }
    void removeQuantity(double q) { quantity -= q; }

    void showInfo() const {
        cout << "🔹 " << name << " (" << measurment << "), Unit Price: "
             << price << ", Quantity: " << quantity << endl;
    }
};

class ResourceManager {
private:
    vector<Resource> resources;
public:
    void addNewResource(string name, double quantity, double price, string measurment) {
        resources.push_back(Resource(name, quantity, price, measurment));
        cout << "✅ Resource added: " << name << endl;
    }

    void showInfo() const {
        if (resources.empty()) {
            cout << "⚠️ No resources available.\n";
            return;
        }
        cout << "\n📦 Available Resources:\n";
        for (int i = 0; i < resources.size(); i++) {
            resources[i].showInfo();
        }
    }

    bool exists(const string& name) const {
        for (const auto& res : resources) {
            if (res.getName() == name) return true;
        }
        return false;
    }

    Resource getResourceByName(const string& name) const {
        for (const auto& res : resources) {
            if (res.getName() == name) return res;
        }
        throw runtime_error("Resource not found");
    }

    vector<Resource>& getResources() { return resources; }

    // چک کردن موجودی منابع
    bool checkAvailability(string resName, double qty) {
        for (auto& r : resources) {
            if (r.getName() == resName) {
                if (r.getQuantity() < qty) {
                    cout << "❗ موجودی " << resName << " کافی نیست! موجودی فعلی: " << r.getQuantity() << endl;
                    return false;
                }
                return true;
            }
        }
        cout << "⚠️ منبع مورد نظر وجود ندارد!\n";
        return false;
    }
};

class Worker {
private:
    string name;
    string type;
    string skill;
    double dailyWage;
    bool isBusy;

public:
    Worker(string name, string type, string skill, double dailyWage)
        : name(name), type(type), skill(skill), dailyWage(dailyWage), isBusy(false) {}

    string getName() const { return name; }
    string getType() const { return type; }
    string getSkill() const { return skill; }
    double getDailyWage() const { return dailyWage; }
    bool getBusyStatus() const { return isBusy; }

    void setBusy(bool status) { isBusy = status; }
    void setDailyWage(double wage) { dailyWage = wage; }

    void showInfo() const {
        cout << "👷‍♂️ نام: " << name
             << " | نوع: " << type
             << " | تخصص: " << skill
             << " | دستمزد روزانه: " << dailyWage
             << " | وضعیت: " << (isBusy ? "مشغول" : "آزاد") << endl;
    }
};

class WorkerManager {
private:
    vector<Worker> workers;
public:
    void addWorker(const string& name, const string& type, const string& skill, double wage) {
        workers.push_back(Worker(name, type, skill, wage));
        cout << "✅ نیروی انسانی اضافه شد: " << name << endl;
    }

    void showAllWorkers() const {
        if (workers.empty()) {
            cout << "⚠️ هنوز هیچ نیروی انسانی ثبت نشده.\n";
            return;
        }

        cout << "\n👥 لیست نیروهای انسانی:\n";
        for (size_t i = 0; i < workers.size(); ++i) {
            cout << i + 1 << ". ";
            workers[i].showInfo();
        }
    }

    bool exists(const string& name) const {
        for (const auto& w : workers) {
            if (w.getName() == name) return true;
        }
        return false;
    }

    Worker getWorkerByName(const string& name) const {
        for (const auto& w : workers) {
            if (w.getName() == name) return w;
        }
        throw runtime_error("Worker not found");
    }

    vector<Worker>& getWorkers() { return workers; }

    // تعدیل دستمزد نیروی انسانی
    bool adjustWage(string workerName, double newWage) {
        for (auto& w : workers) {
            if (w.getName() == workerName) {
                w.setDailyWage(newWage);
                cout << "✅ دستمزد " << workerName << " به " << newWage << " تغییر یافت.\n";
                return true;
            }
        }
        cout << "⚠️ نیروی مورد نظر یافت نشد.\n";
        return false;
    }
};

class Section {
private:
    string name;
    double budget;
    double progress;
    int duration;
    vector<Resource> resources;
    vector<Worker> workers;
public:
    Section(string name = "", double budget = 0, double progress = 0, int duration = 0)
        : name(name), budget(budget), progress(progress), duration(duration) {}

    string getName() const { return name; }
    double getBudget() const { return budget; }
    double getProgress() const { return progress; }
    int getDuration() const { return duration; }

    void setBudget(double newBudget) { budget = newBudget; }
    void setDuration(int newDuration) { duration = newDuration; }

    // افزودن منابع و کارکنان به بخش
    void addResource(const Resource& res) {
        for (int i = 0; i < resources.size(); i++) {
            if (resources[i].getName() == res.getName()) {
                resources[i].addQuantity(res.getQuantity());
                return;
            }
        }
        resources.push_back(res);
    }

    void addWorker(const Worker& w) {
        workers.push_back(w);
    }

    // محاسبه پیشرفت
    void calculateProgress(int daysPassed) {
        if (duration <= 0) {
            cout << "⛔ مدت زمان مشخص نشده برای بخش " << name << ".\n";
            return;
        }

        double percent = (double(daysPassed) / duration) * 100;
        if (percent > 100) percent = 100;

        progress = percent;
        cout << "📍 بخش: " << name
             << " | مدت مورد نیاز: " << duration
             << " روز | روزهای گذشته: " << daysPassed
             << " | پیشرفت: " << percent << "%\n";
    }

    void showInfo() const {
        cout << "\n📌 بخش: " << name << "\n";
        cout << "بودجه: " << budget << " | پیشرفت: " << progress << "% | مدت زمان: " << duration << endl;
        cout << "🔹 منابع:\n";
        if (resources.empty()) cout << "   هیچ منبعی اختصاص داده نشده.\n";
        else {
            for (int i = 0; i < resources.size(); i++) {
                cout << i + 1 << ". ";
                resources[i].showInfo();
            }
            cout << "👷 کارکنان:\n";
            if (workers.empty()) cout << "   هیچ نیروی انسانی اختصاص داده نشده.\n";
            else {
                for (int i = 0; i < workers.size(); i++) {
                    cout << i + 1 << ". ";
                    workers[i].showInfo();
                }
            }
        }
    }
};

class Project {
private:
    string name;
    double budget;
    int duration;
    vector<Section> sections;
public:
    Project(string n, double b, int d) : name(n), budget(b), duration(d) {}

    string getName() const { return name; }
    double getBudget() const { return budget; }
    void setBudget(double newBudget) { budget = newBudget; }
    void addSection(const Section& section) {
        sections.push_back(section);
    }

    vector<Section>& getSections() { return sections; }

    void showSectionsProgress() const {
        if (sections.empty()) {
            cout << "⚠️ این پروژه بخش ندارد.\n";
            return;
        }
        cout << "📊 درصد پیشرفت بخش‌های پروژه " << name << ":\n";
        for (const auto& sec : sections) {
            cout << "- " << sec.getName() << ": " << sec.getProgress() << "%\n";
        }
    }

    double calculateOverallProgress() const {
        if (sections.empty()) return 0.0;

        double totalProgress = 0;
        for (const auto& sec : sections) {
            totalProgress += sec.getProgress();
        }
        return totalProgress / sections.size();
    }
};

class ProjectManager {
private:
    vector<Project> projects;
public:
    void addNewProject(string name, double budget, int duration) {
        projects.push_back(Project(name, budget, duration));
        cout << "✅ Project added: " << name << " | Budget: " << budget << endl;
    }

    void showAllProjects() const {
        if (projects.empty()) {
            cout << "⚠️ No projects found.\n";
            return;
        }
        cout << "\n📋 All Projects:\n";
        for (int i = 0; i < projects.size(); i++) {
            cout << i + 1 << ". " << projects[i].getName()
                 << " | Budget: " << projects[i].getBudget() << endl;
        }
    }

    Project& getProjectByIndex(int index) {
        return projects.at(index);
    }

    int getProjectCount() const {
        return projects.size();
    }
};

// منوی اصلی
void printMenu() {
    cout << "\n===== منوی اصلی پروژه عمرانی =====\n";
    cout << "1. تعریف پروژه جدید\n";
    cout << "2. تعریف بخش جدید برای پروژه\n";
    cout << "3. مشاهده لیست پروژه‌ها\n";
    cout << "4. تعریف منابع جدید\n";
    cout << "5. تعریف نیروی انسانی جدید\n";
    cout << "6. تنظیم نیازمندی یک بخش\n";
    cout << "7. تخصیص منابع یا نیروی کار به بخش\n";
    cout << "8. استخدام نیروی جدید\n";
    cout << "9. خرید منابع جدید\n";
    cout << "10. گزارش‌گیری از وضعیت پروژه\n";
    cout << "11. گذر زمان\n";
    cout << "12. افزودن بودجه\n";
    cout << "13. تخصیص بودجه به بخش‌های مختلف\n";
    cout << "14. خروج از برنامه\n";
    cout << "لطفاً عدد گزینه مورد نظر را وارد کنید: ";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    ProjectManager project;
    ResourceManager resource;
    WorkerManager workerManager;
    int choice;

    do {
        printMenu();
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1: {
                string projectname;
                double projectbudget;
                int projectduration;
                cout << "🎯 افزودن پروژه جدید...\n";
                cout << "نام پروژه را وارد کنید: ";
                getline(cin, projectname);
                cout << "بودجه اولیه پروژه (عدد): ";
                cin >> projectbudget;
                cin.ignore();
                cout << "مدت زمان (روز) پروژه: ";
                cin >> projectduration;
                cin.ignore();
                if (projectbudget < 0 || projectduration <= 0) {
                    cout << "❗ مقادیر وارد شده نامعتبر هستند. بودجه باید مثبت و مدت زمان بیشتر از صفر باشد.\n";
                    break;
                }
                project.addNewProject(projectname, projectbudget, projectduration);
                break;
            }
            case 2: {
                if (project.getProjectCount() == 0) {
                    cout << "⚠️ ابتدا باید پروژه‌ای تعریف شود.\n";
                    break;
                }
                string sectionName;
                int sectionDuration;
                cout << "📝 تعریف بخش جدید برای پروژه\n";
                cout << "نام بخش را وارد کنید: ";
                getline(cin, sectionName);
                cout << "مدت زمان (روز) لازم برای تکمیل این بخش: ";
                cin >> sectionDuration;
                cin.ignore();
                project.showAllProjects();
                int projectIndex;
                cout << "شماره پروژه‌ای که می‌خواهید این بخش به آن اضافه شود را وارد کنید: ";
                cin >> projectIndex;
                cin.ignore();
                if (projectIndex < 1 || projectIndex > project.getProjectCount()) {
                    cout << "❗ شماره پروژه نامعتبر است.\n";
                    break;
                }
                Section newSection(sectionName, 0, 0, sectionDuration);
                project.getProjectByIndex(projectIndex - 1).addSection(newSection);
                cout << "✅ بخش جدید به پروژه اضافه شد.\n";
                break;
            }
            case 3: {
                project.showAllProjects();
                break;
            }
            case 4: {
                string resourcename, measurment;
                double quantity, price;
                cout << "➕ افزودن منبع جدید...\n";
                cout << "نام منبع: ";
                getline(cin, resourcename);
                cout << "واحد اندازه‌گیری: ";
                getline(cin, measurment);
                cout << "مقدار اولیه: ";
                cin >> quantity;
                cout << "قیمت واحد: ";
                cin >> price;
                cin.ignore();
                if (quantity < 0 || price < 0) {
                    cout << "❗ مقدار و قیمت نمی‌توانند منفی باشند.\n";
                    break;
                }
                resource.addNewResource(resourcename, quantity, price, measurment);
                break;
            }
            case 5: {
                string workerName, workerType, skill;
                double dailyWage;
                cout << "➕ افزودن نیروی انسانی جدید...\n";
                cout << "نام نیروی انسانی: ";
                getline(cin, workerName);
                cout << "نوع نیرو: ";
                getline(cin, workerType);
                cout << "تخصص: ";
                getline(cin, skill);
                cout << "دستمزد روزانه: ";
                cin >> dailyWage;
                cin.ignore();
                if (dailyWage < 0) {
                    cout << "❗ دستمزد نمی‌تواند منفی باشد.\n";
                    break;
                }
                workerManager.addWorker(workerName, workerType, skill, dailyWage);
                break;
            }
            case 6: {
                if (project.getProjectCount() == 0) {
                    cout << "⚠️ ابتدا باید پروژه‌ای تعریف شود.\n";
                    break;
                }
                project.showAllProjects();
                int projectIndex;
                cout << "شماره پروژه مورد نظر را انتخاب کنید: ";
                cin >> projectIndex;
                cin.ignore();
                if (projectIndex < 1 || projectIndex > project.getProjectCount()) {
                    cout << "❗ شماره پروژه نامعتبر است.\n";
                    break;
                }
                Project& selectedProject = project.getProjectByIndex(projectIndex - 1);
                vector<Section>& sections = selectedProject.getSections();
                if (sections.empty()) {
                    cout << "⚠️ این پروژه هنوز بخش ندارد.\n";
                    break;
                }
                cout << "\n📋 بخش‌های پروژه " << selectedProject.getName() << ":\n";
                for (int i = 0; i < sections.size(); i++) {
                    cout << i + 1 << ". " << sections[i].getName() << endl;
                }
                int sectionIndex;
                cout << "شماره بخش مورد نظر را انتخاب کنید: ";
                cin >> sectionIndex;
                cin.ignore();
                if (sectionIndex < 1 || sectionIndex > sections.size()) {
                    cout << "❗ شماره بخش نامعتبر است.\n";
                    break;
                }
                Section& selectedSection = sections[sectionIndex - 1];
                bool done = false;
                while (!done) {
                    cout << "\n🔹 نوع نیازمندی را انتخاب کنید:\n";
                    cout << "1. منبع\n";
                    cout << "2. نیروی انسانی\n";
                    cout << "3. پایان\n";
                    cout << "شماره انتخابی: ";
                    int needType;
                    cin >> needType;
                    cin.ignore();
                    switch (needType) {
                        case 1: {
                            resource.showInfo();
                            cout << "چند منبع می‌خواهید اضافه کنید؟ ";
                            int numResources;
                            cin >> numResources;
                            cin.ignore();
                            for (int i = 0; i < numResources; i++) {
                                string resName;
                                double quantity;
                                cout << "نام منبع شماره " << i + 1 << ": ";
                                getline(cin, resName);
                                if (!resource.exists(resName)) {
                                    cout << "⚠️ منبع '" << resName << "' در منابع موجود نیست.\n";
                                    i--;
                                    continue;
                                }
                                cout << "مقدار مورد نیاز: ";
                                cin >> quantity;
                                cin.ignore();
                                if (quantity <= 0) {
                                    cout << "❗ مقدار باید مثبت باشد.\n";
                                    i--;
                                    continue;
                                }
                                Resource res = resource.getResourceByName(resName);
                                res.setQuantity(quantity);
                                selectedSection.addResource(res);
                            }
                            break;
                        }
                        case 2: {
                            workerManager.showAllWorkers();
                            cout << "چند نیروی انسانی می‌خواهید اضافه کنید؟ ";
                            int numWorkers;
                            cin >> numWorkers;
                            cin.ignore();
                            for (int i = 0; i < numWorkers; i++) {
                                string workerName;
                                cout << "نام نیروی انسانی شماره " << i + 1 << ": ";
                                getline(cin, workerName);
                                if (!workerManager.exists(workerName)) {
                                    cout << "⚠️ نیروی انسانی '" << workerName << "' وجود ندارد.\n";
                                    i--;
                                    continue;
                                }
                                Worker w = workerManager.getWorkerByName(workerName);
                                selectedSection.addWorker(w);
                            }
                            break;
                        }
                        case 3: {
                            done = true;
                            break;
                        }
                        default:
                            cout << "❗ انتخاب نامعتبر!\n";
                    }
                }
                break;
            }
            case 10: {
                bool done = false;
                while (!done) {
                    cout << "\n===== گزارش‌گیری از وضعیت پروژه =====\n";
                    cout << "1. گزارش منابع\n";
                    cout << "2. گزارش نیروی انسانی\n";
                    cout << "3. گزارش کسری بودجه\n";
                    cout << "4. گزارش تکمیل پروژه\n";
                    cout << "5. بازگشت به منوی اصلی\n";
                    cout << "شماره گزارش مورد نظر را وارد کنید: ";
                    int reportType;
                    cin >> reportType;
                    cin.ignore();
                    switch (reportType) {
                        case 1: { // گزارش منابع
                            cout << "\n📦 منابع موجود در انبار:\n";
                            resource.showInfo();
                            cout << "\n📦 مجموع منابع تخصیص یافته به بخش‌های پروژه‌ها (به تفکیک):\n";
                            for (int i = 0; i < project.getProjectCount(); i++) {
                                Project& p = project.getProjectByIndex(i);
                                cout << "پروژه: " << p.getName() << endl;
                                for (auto& sec : p.getSections()) {
                                    cout << "  بخش: " << sec.getName() << endl;
                                    sec.showInfo();
                                }
                            }
                            break;
                        }
                        case 2: { // گزارش نیروی انسانی
                            cout << "\n👥 گزارش نیروی انسانی به تفکیک پروژه و بخش:\n";
                            for (int i = 0; i < project.getProjectCount(); i++) {
                                Project& p = project.getProjectByIndex(i);
                                cout << "پروژه: " << p.getName() << endl;
                                for (auto& sec : p.getSections()) {
                                    cout << "  بخش: " << sec.getName() << endl;
                                    sec.showInfo();
                                }
                            }
                            break;
                        }
                        case 3: { // گزارش کسری بودجه
                            cout << "\n💰 گزارش کسری بودجه پروژه‌ها:\n";
                            for (int i = 0; i < project.getProjectCount(); i++) {
                                Project& p = project.getProjectByIndex(i);
                                double totalCost = 0;
                                for (auto& sec : p.getSections()) {
                                    double sectionCost = 0;
                                    
                                    totalCost += sectionCost;
                                }
                                cout << "پروژه: " << p.getName() << " | بودجه: " << p.getBudget() << " | مجموع هزینه‌ها: " << totalCost << endl;
                                if (p.getBudget() >= totalCost) {
                                    cout << "✅ کسری بودجه نداریم!\n";
                                } else {
                                    cout << "❗ کسری بودجه: " << totalCost - p.getBudget() << endl;
                                }
                            }
                            break;
                        }
                        case 4: { // گزارش تکمیل پروژه
                            cout << "\n📊 درصد تکمیل بخش‌های پروژه‌ها:\n";
                            for (int i = 0; i < project.getProjectCount(); i++) {
                                Project& p = project.getProjectByIndex(i);
                                p.showSectionsProgress();
                            }
                            break;
                        }
                        case 5: {
                            done = true;
                            break;
                        }
                        default:
                            cout << "❗ گزینه نامعتبر!\n";
                    }
                }
                break;
            }
            case 11: {
                if (project.getProjectCount() == 0) {
                    cout << "⚠️ ابتدا باید پروژه‌ای تعریف شود.\n";
                    break;
                }
                int projectIndex;
                cout << "شماره پروژه مورد نظر را انتخاب کنید: ";
                cin >> projectIndex;
                cin.ignore();
                if (projectIndex < 1 || projectIndex > project.getProjectCount()) {
                    cout << "❗ شماره پروژه نامعتبر است.\n";
                    break;
                }
                Project& selectedProject = project.getProjectByIndex(projectIndex - 1);
                vector<Section>& sections = selectedProject.getSections();
                if (sections.empty()) {
                    cout << "⚠️ این پروژه هنوز بخش ندارد.\n";
                    break;
                }
                int daysToPass;
                cout << "تعداد روزهایی که می‌خواهید گذرانید: ";
                cin >> daysToPass;
                cin.ignore();
                if (daysToPass <= 0) {
                    cout << "❗ تعداد روزهای گذرانده باید بیشتر از صفر باشد.\n";
                    break;
                }
                for (auto& sec : sections) {
                    sec.calculateProgress(daysToPass);
                }
                cout << "✅ " << daysToPass << " روز گذشت.\n";
                break;
            }
            case 12: {
                if (project.getProjectCount() == 0) {
                    cout << "⚠️ ابتدا باید پروژه‌ای تعریف شود.\n";
                    break;
                }
                project.showAllProjects();
                int projectIndex;
                cout << "شماره پروژه مورد نظر را انتخاب کنید: ";
                cin >> projectIndex;
                cin.ignore();
                if (projectIndex < 1 || projectIndex > project.getProjectCount()) {
                    cout << "❗ شماره پروژه نامعتبر است.\n";
                    break;
                }
                Project& selectedProject = project.getProjectByIndex(projectIndex - 1);
                double additionalBudget;
                cout << "مقدار بودجه اضافی برای پروژه " << selectedProject.getName() << " (عدد): ";
                cin >> additionalBudget;
                cin.ignore();
                if (additionalBudget < 0) {
                    cout << "❗ بودجه نمی‌تواند منفی باشد.\n";
                    break;
                }
                selectedProject.setBudget(selectedProject.getBudget() + additionalBudget);
                cout << "✅ بودجه پروژه " << selectedProject.getName() << " با موفقیت افزایش یافت.\n";
                break;
            }
            case 13: {
                if (project.getProjectCount() == 0) {
                    cout << "⚠️ ابتدا باید پروژه‌ای تعریف شود.\n";
                    break;
                }
                project.showAllProjects();
                int projectIndex;
                cout << "شماره پروژه مورد نظر را انتخاب کنید: ";
                cin >> projectIndex;
                cin.ignore();
                if (projectIndex < 1 || projectIndex > project.getProjectCount()) {
                    cout << "❗ شماره پروژه نامعتبر است.\n";
                    break;
                }
                Project& selectedProject = project.getProjectByIndex(projectIndex - 1);
                vector<Section>& sections = selectedProject.getSections();
                if (sections.empty()) {
                    cout << "⚠️ این پروژه هنوز بخش ندارد.\n";
                    break;
                }
                cout << "\n📋 بخش‌های پروژه " << selectedProject.getName() << ":\n";
                for (int i = 0; i < sections.size(); i++) {
                    cout << i + 1 << ". " << sections[i].getName() << endl;
                }
                int sectionIndex;
                cout << "شماره بخش مورد نظر را انتخاب کنید: ";
                cin >> sectionIndex;
                cin.ignore();
                if (sectionIndex < 1 || sectionIndex > sections.size()) {
                    cout << "❗ شماره بخش نامعتبر است.\n";
                    break;
                }
                Section& selectedSection = sections[sectionIndex - 1];
                double newBudget;
                cout << "بودجه جدید برای بخش " << selectedSection.getName() << " (عدد): ";
                cin >> newBudget;
                cin.ignore();
                if (newBudget < 0) {
                    cout << "❗ بودجه نمی‌تواند منفی باشد.\n";
                    break;
                }
                selectedSection.setBudget(newBudget);
                cout << "✅ بودجه بخش " << selectedSection.getName() << " با موفقیت تغییر یافت.\n";
                break;
            }
            case 14: {
                cout << "👋 خروج از برنامه...\n";
                break;
            }
            default:
                cout << "❗ گزینه نامعتبر!\n";
        }
    } while (choice != 14);
    return 0;
}
