#include "User.h"
#include <iostream>
#include <fstream>
using namespace std;

User::User() : m_id(""), m_name("")
{
}

void User::SetUser(const string& id, const string& name)
{
    m_id = id;
    m_name = name;
}

// 成绩持久化：追加到 <学号>_score.txt，每行 "总分 平均分"
void User::SaveScore(int total, double avg) const
{
    ofstream ofs(GetScoreFileName(), ios::app);
    if (!ofs.is_open()) {
        cout << "无法打开成绩文件 " << GetScoreFileName() << " 进行保存。\n";
        return;
    }
    ofs << total << " " << avg << endl;
    ofs.close();
    cout << "本次成绩（总分 " << total << "，平均分 " << avg << "）已保存到 "
        << GetScoreFileName() << endl;
}

void User::ShowHistory() const
{
    ifstream ifs(GetScoreFileName());
    if (!ifs.is_open()) {
        cout << "暂无历史成绩记录。\n";
        return;
    }
    cout << "历史成绩（总分 平均分）：\n";
    int total;
    double avg;
    while (ifs >> total >> avg) {
        cout << "  总分 " << total << "，平均分 " << avg << endl;
    }
    ifs.close();
}

