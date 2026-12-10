#pragma once
#include "WrongLib.h"
#include <string>
using namespace std;

// 多用户版：每个用户独立持有错题库（组合关系），数据按学号隔离
class User
{
private:
    string m_id;          // 学号：唯一标识，同时用于生成数据文件名
    string m_name;        // 姓名
    WrongLib m_wronglib;  // 组合：每个用户拥有自己独立的错题库
public:
    User();                                          // 默认构造（登录后 SetUser 填充）
    void SetUser(const string& id, const string& name);
    string GetId() const { return m_id; }
    string GetName() const { return m_name; }
    string GetWrongFileName() const { return m_id + "_wrong.txt"; }   // 错题文件名
    string GetScoreFileName() const { return m_id + "_score.txt"; }   // 成绩文件名
    WrongLib& GetWrongLib() { return m_wronglib; }    // 引用返回：直接操作内部错题库
    void SaveScore(int total, double avg) const;      // 历史成绩追加保存
    void ShowHistory() const;                         // 查看历史成绩
};


