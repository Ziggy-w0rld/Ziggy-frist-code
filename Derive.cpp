#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>
#include "ShapeproLib.h"
#include "WrongLib.h"
#include "User.h"
using namespace std;

const string userListFile = "users.txt";   // 用户清单文件：每行 "学号 姓名"

// 登录/注册：按学号查找 users.txt，不存在则注册
// 只更新 user 对象的身份标识（不重建对象，避免 WrongLib 被拷贝导致 double free）
bool Login(User& user)
{
    string id;
    cout << "\n========== 用户登录 ==========\n";
    cout << "请输入学号（输入 0 退出程序）：";
    cin >> id;
    if (id == "0")
        return false;

    string name;
    ifstream ifs(userListFile);
    bool found = false;
    string fileId, fileName;
    while (ifs >> fileId >> fileName) {
        if (fileId == id) {
            found = true;
            name = fileName;
            break;
        }
    }
    ifs.close();

    if (!found) {
        // 新用户注册：学号 + 姓名追加到 users.txt
        cout << "未找到该学号，将注册新用户。\n请输入姓名：";
        cin >> name;
        ofstream ofs(userListFile, ios::app);
        if (!ofs.is_open()) {
            cout << "无法打开用户清单文件 " << userListFile << "，注册失败。\n";
            return false;
        }
        ofs << id << " " << name << endl;
        ofs.close();
        cout << "注册成功！欢迎 " << name << "！\n";
    }
    else {
        cout << "欢迎回来，" << name << "！\n";
    }

    user.SetUser(id, name);
    return true;
}

int main()
{
    srand((unsigned)time(NULL));
    cout << "========== 简单几何题库（多用户版）==========\n";

    User user;                     // 全程只创建一次，避免错题库被拷贝
    while (true) {                 // 用户层循环：登录 / 切换用户
        if (!Login(user))
            return 0;

        // 加载该用户的历史错题；loadFromFile 内部会先清空旧错题再重建
        user.GetWrongLib().loadFromFile(user.GetWrongFileName());

        int num = 0;
        cout << "请输入题目数量：";
        while (!(cin >> num) || num <= 0 || num > 100) {
            cin.clear();                                  // 清除 cin 的失败状态
            cin.ignore(1024, '\n');                       // 丢弃当前行残留输入
            cout << "题目数量必须是 1~100 之间的正整数，请重新输入：";
        }
        ShapeproLib lib(num);      // 每次登录生成一套新题目

        bool switchUser = false;
        while (!switchUser) {      // 菜单层循环
            cout << "\n请选择功能：\n"
                << "  1. 查看答案\n"
                << "  2. 练习模式（自动判分）\n"
                << "  3. 查看错题库\n"
                << "  4. 重新练习错题库\n"
                << "  5. 查看历史成绩\n"
                << "  6. 切换用户\n"
                << "  0. 退出并保存\n"
                << "请选择：";
            int choice = 0;
            cin >> choice;
            switch (choice) {
            case 1:
                cout << '\n';
                lib.showanswers();
                break;
            case 2:
                lib.testallpro(user.GetWrongLib());   // 错题写入当前用户错题库
                lib.showscore();
                user.SaveScore(lib.GetTatalscore(), lib.GetAveragescore());
                break;
            case 3:
                user.GetWrongLib().showWrong();
                break;
            case 4:
                user.GetWrongLib().testWrong();
                break;
            case 5:
                user.ShowHistory();
                break;
            case 6:
                // 先保存当前用户的错题，再回到登录层切换
                user.GetWrongLib().saveToFile(user.GetWrongFileName());
                switchUser = true;
                break;
            case 0:
                user.GetWrongLib().saveToFile(user.GetWrongFileName());
                cout << "已退出程序。\n";
                return 0;
            default:
                cout << "无效选项，请重新选择。\n";
                break;
            }
        }
    }
}
