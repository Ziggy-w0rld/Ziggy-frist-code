#pragma once
#include "ShapeItem.h"
#include "TriangleItem.h"
#include "RectangleItem.h"
#include "CircleItem.h"
#include "TrapezoidItem.h"
#include "EllipseItem.h"
#include <string>
#include <vector>
using namespace std;

class WrongLib;   // 前置声明：testallpro 仅按引用使用

class ShapeproLib
{
private:
    ShapeItem* randomShop();              // 随机生成题目
    vector<ShapeItem*> m_items;           // 题目集合
    string m_libname;                     // 题库名称
    int m_tatalscore;                     // 总分
    double m_averagescore;                // 平均分
public:
    explicit ShapeproLib(int num);
    ~ShapeproLib();
    void showallpro() const;
    void showanswers() const;
    void testallpro(WrongLib& wronglib);  // 依赖注入：错题写入哪个错题库由调用方决定
    void showscore() const;
    int GetTatalscore() { return m_tatalscore; }
    double GetAveragescore() { return m_averagescore; }
};


