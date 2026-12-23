#include <iostream>
#include <cstdlib>
#include <fstream>
#ifdef _WIN32
#include <windows.h>
#endif
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

using namespace std;

enum class PetState
{
    Normal,
    Hungry,
    Tired,
    Sad,
    Dirty
};

struct ActionRecord
{
    int round;
    string action;
    int hunger;
    int energy;
    int mood;
    int cleanliness;
};

class Pet
{
private:
    string name;
    int hunger;       // 越高表示越饿
    int energy;       // 越高表示越有精力
    int mood;         // 越高表示心情越好
    int cleanliness;  // 越高表示越干净
    int round;
    vector<ActionRecord> records;

    int limitValue(int value) const
    {
        if (value < 0) return 0;
        if (value > 100) return 100;
        return value;
    }

    void addRecord(const string& action)
    {
        records.push_back({ round, action, hunger, energy, mood, cleanliness });
    }

public:
    Pet(const string& petName = "小白")
        : name(petName), hunger(50), energy(80), mood(70), cleanliness(80), round(1)
    {
    }

    void showStatus() const
    {
        cout << "\n========== 宠物状态 ==========" << endl;
        cout << "名字：" << name << endl;
        cout << "回合：" << round << endl;
        cout << "饥饿值：" << hunger << "（越低越好）" << endl;
        cout << "精力值：" << energy << "（越高越好）" << endl;
        cout << "心情值：" << mood << "（越高越好）" << endl;
        cout << "清洁度：" << cleanliness << "（越高越好）" << endl;
        cout << "当前状态：" << getStateName() << endl;
        cout << "==============================" << endl;
    }

    string getStateName() const
    {
        if (hunger >= 80) return "饥饿";
        if (energy <= 20) return "疲劳";
        if (mood <= 20) return "难过";
        if (cleanliness <= 20) return "脏乱";
        return "正常";
    }

    void feed()
    {
        hunger = limitValue(hunger - 25);
        energy = limitValue(energy + 5);
        mood = limitValue(mood + 10);
        cleanliness = limitValue(cleanliness - 5);
        addRecord("喂食");
        cout << "喂食成功！" << endl;
    }

    void play()
    {
        if (energy < 15)
        {
            cout << "宠物太累了，暂时不能玩耍。" << endl;
            return;
        }

        hunger = limitValue(hunger + 10);
        energy = limitValue(energy - 20);
        mood = limitValue(mood + 20);
        cleanliness = limitValue(cleanliness - 10);
        addRecord("玩耍");
        cout << "玩耍成功！宠物开心了。" << endl;
    }

    void sleep()
    {
        energy = limitValue(energy + 35);
        hunger = limitValue(hunger + 5);
        mood = limitValue(mood + 5);
        addRecord("睡觉");
        cout << "宠物睡了一觉，精力恢复了。" << endl;
    }

    void bath()
    {
        energy = limitValue(energy - 5);
        mood = limitValue(mood + 5);
        cleanliness = limitValue(cleanliness + 35);
        addRecord("洗澡");
        cout << "洗澡成功！宠物变干净了。" << endl;
    }

    void nextRound()
    {
        ++round;
        hunger = limitValue(hunger + 10);
        energy = limitValue(energy - 10);
        mood = limitValue(mood - 5);
        cleanliness = limitValue(cleanliness - 5);
        addRecord("进入下一回合");
        cout << "已进入第 " << round << " 回合。" << endl;
    }

    void renamePet(const string& newName)
    {
        if (!newName.empty())
        {
            name = newName;
            cout << "宠物名字修改成功。" << endl;
        }
    }

    void showRecords() const
    {
        cout << "\n========== 行为记录 ==========" << endl;
        if (records.empty())
        {
            cout << "暂时没有行为记录。" << endl;
            return;
        }

        cout << left << setw(8) << "回合"
             << setw(18) << "行为"
             << setw(10) << "饥饿"
             << setw(10) << "精力"
             << setw(10) << "心情"
             << setw(10) << "清洁" << endl;

        for (const auto& record : records)
        {
            cout << left << setw(8) << record.round
                 << setw(18) << record.action
                 << setw(10) << record.hunger
                 << setw(10) << record.energy
                 << setw(10) << record.mood
                 << setw(10) << record.cleanliness << endl;
        }
    }

    void showStatistics() const
    {
        int feedCount = 0;
        int playCount = 0;
        int sleepCount = 0;
        int bathCount = 0;

        for (const auto& record : records)
        {
            if (record.action == "喂食") ++feedCount;
            else if (record.action == "玩耍") ++playCount;
            else if (record.action == "睡觉") ++sleepCount;
            else if (record.action == "洗澡") ++bathCount;
        }

        cout << "\n========== 数据统计 ==========" << endl;
        cout << "总行为次数：" << records.size() << endl;
        cout << "喂食次数：" << feedCount << endl;
        cout << "玩耍次数：" << playCount << endl;
        cout << "睡觉次数：" << sleepCount << endl;
        cout << "洗澡次数：" << bathCount << endl;
        cout << "当前回合：" << round << endl;
        cout << "当前综合状态：" << getStateName() << endl;
    }

    void clearRecords()
    {
        records.clear();
        cout << "行为记录已删除。" << endl;
    }

    bool save(const string& filename) const
    {
        ofstream file(filename);
        if (!file.is_open()) return false;

        file << name << '\n';
        file << hunger << ' ' << energy << ' ' << mood << ' '
             << cleanliness << ' ' << round << '\n';
        file << records.size() << '\n';

        for (const auto& record : records)
        {
            file << record.round << '\t'
                 << record.action << '\t'
                 << record.hunger << '\t'
                 << record.energy << '\t'
                 << record.mood << '\t'
                 << record.cleanliness << '\n';
        }

        return true;
    }

    bool load(const string& filename)
    {
        ifstream file(filename);
        if (!file.is_open()) return false;

        string loadedName;
        int loadedHunger, loadedEnergy, loadedMood, loadedCleanliness, loadedRound;
        size_t recordCount;

        getline(file, loadedName);
        file >> loadedHunger >> loadedEnergy >> loadedMood
             >> loadedCleanliness >> loadedRound;
        file >> recordCount;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        vector<ActionRecord> loadedRecords;
        for (size_t i = 0; i < recordCount; ++i)
        {
            string line;
            getline(file, line);
            size_t p1 = line.find('\t');
            size_t p2 = line.find('\t', p1 + 1);
            size_t p3 = line.find('\t', p2 + 1);
            size_t p4 = line.find('\t', p3 + 1);
            size_t p5 = line.find('\t', p4 + 1);
            if (p1 == string::npos || p2 == string::npos || p3 == string::npos ||
                p4 == string::npos || p5 == string::npos)
            {
                continue;
            }

            ActionRecord record;
            record.round = stoi(line.substr(0, p1));
            record.action = line.substr(p1 + 1, p2 - p1 - 1);
            record.hunger = stoi(line.substr(p2 + 1, p3 - p2 - 1));
            record.energy = stoi(line.substr(p3 + 1, p4 - p3 - 1));
            record.mood = stoi(line.substr(p4 + 1, p5 - p4 - 1));
            record.cleanliness = stoi(line.substr(p5 + 1));
            loadedRecords.push_back(record);
        }

        name = loadedName;
        hunger = limitValue(loadedHunger);
        energy = limitValue(loadedEnergy);
        mood = limitValue(loadedMood);
        cleanliness = limitValue(loadedCleanliness);
        round = loadedRound;
        records = loadedRecords;
        return true;
    }
};

int readChoice()
{
    int choice;
    while (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "输入无效，请输入数字：";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void showMenu()
{
    cout << "\n========== 虚拟宠物系统 ==========" << endl;
    cout << "1. 查看宠物状态" << endl;
    cout << "2. 喂食" << endl;
    cout << "3. 玩耍" << endl;
    cout << "4. 睡觉" << endl;
    cout << "5. 洗澡" << endl;
    cout << "6. 进入下一回合" << endl;
    cout << "7. 修改宠物名字" << endl;
    cout << "8. 查看行为记录" << endl;
    cout << "9. 查看数据统计" << endl;
    cout << "10. 删除行为记录" << endl;
    cout << "11. 保存游戏" << endl;
    cout << "12. 读取游戏" << endl;
    cout << "0. 退出系统" << endl;
    cout << "请选择：";
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Pet pet("小白");
    const string saveFile = "pet_save.txt";
    int choice;
    bool firstMenu = true;

    cout << "欢迎使用虚拟宠物系统！" << endl;

    do
    {
        if (!firstMenu)
        {
            clearScreen();
        }
        firstMenu = false;
        showMenu();
        choice = readChoice();

        switch (choice)
        {
        case 1:
            pet.showStatus();
            break;
        case 2:
            pet.feed();
            break;
        case 3:
            pet.play();
            break;
        case 4:
            pet.sleep();
            break;
        case 5:
            pet.bath();
            break;
        case 6:
            pet.nextRound();
            break;
        case 7:
        {
            string newName;
            cout << "请输入新名字：";
            getline(cin, newName);
            pet.renamePet(newName);
            break;
        }
        case 8:
            pet.showRecords();
            break;
        case 9:
            pet.showStatistics();
            break;
        case 10:
            pet.clearRecords();
            break;
        case 11:
            if (pet.save(saveFile))
                cout << "游戏已保存到 " << saveFile << endl;
            else
                cout << "保存失败。" << endl;
            break;
        case 12:
            if (pet.load(saveFile))
                cout << "游戏读取成功。" << endl;
            else
                cout << "读取失败：当前目录中没有可用存档。" << endl;
            break;
        case 0:
            cout << "感谢使用，再见！" << endl;
            break;
        default:
            cout << "没有这个选项，请重新选择。" << endl;
        }

        if (choice != 0)
        {
            system("pause");
        }
    } while (choice != 0);

    return 0;
}
