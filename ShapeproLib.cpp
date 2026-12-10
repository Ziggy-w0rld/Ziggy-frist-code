#include "ShapeproLib.h"
#include "WrongLib.h"     // testallpro 中调用 addWrong 需要完整定义
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

ShapeproLib::ShapeproLib(int num)
    : m_libname("简单几何题库"), m_tatalscore(0), m_averagescore(0.0)
{
    for (int i = 0; i < num; ++i) {
        m_items.push_back(randomShop());    // 每道题随机生成一个图形
    }
}

ShapeproLib::~ShapeproLib()
{
    for (size_t i = 0; i < m_items.size(); ++i) {
        delete m_items[i];                  // 释放题目对象（错题副本由 WrongLib 释放）
    }
}

ShapeItem* ShapeproLib::randomShop()
{
    int shapeType = rand() % 5;
    switch (shapeType) {
    case 0: return new TriangleItem();
    case 1: return new RectangleItem();
    case 2: return new CircleItem();
    case 3: return new TrapezoidItem();
    case 4: return new EllipseItem();
    default: return nullptr;
    }
}

void ShapeproLib::showallpro() const
{
    for (size_t i = 0; i < m_items.size(); ++i) {
        cout << "第 " << i + 1 << " 题：";
        m_items[i]->print();
        cout << '\n';
    }
}

void ShapeproLib::showanswers() const
{
    for (size_t i = 0; i < m_items.size(); ++i) {
        cout << "第 " << i + 1 << " 题：";
        m_items[i]->print();
        cout << "面积 = " << m_items[i]->calArea()
            << "，周长 = " << m_items[i]->calPerimeter() << '\n';
    }
}

void ShapeproLib::testallpro(WrongLib& wronglib)
{
    m_tatalscore = 0;
    for (size_t i = 0; i < m_items.size(); ++i) {
        cout << "\n第 " << i + 1 << " 题：";
        m_items[i]->print();
        cout << '\n';
        int score = m_items[i]->flow();          // 基类模板方法，多态判分
        m_tatalscore += score;
        if (score == 0) {
            wronglib.addWrong(m_items[i]);       // 答错写入"当前用户"的错题库
        }
    }
    m_averagescore = m_items.empty() ? 0.0
        : static_cast<double>(m_tatalscore) / static_cast<double>(m_items.size());
}

void ShapeproLib::showscore() const
{
    cout << "\n总分为：" << m_tatalscore << '\n';
    cout << "平均分为：" << m_averagescore << '\n';
}

