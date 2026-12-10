#include "questionbank.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <fstream>

using namespace std;

QuestionBank::QuestionBank() : totalQuestions(0), correctAnswers(0) {}//构造函数初始化
QuestionBank::~QuestionBank() {
    for (size_t i = 0; i < shapes.size(); ++i) {
        delete shapes[i]; // 释放每个形状对象的内存
    }
    shapes.clear(); // 清空向量
}

Shape* createRandomShape() {
    int Type = rand() % 5; // 随机选择形状类型
    switch (Type) {
        case 0:return new Circle();
        case 1:return new Rectangle();
        case 2: return new Square();
        case 3: return new Triangle();
        case 4: return new Trapezoid();
        default:return nullptr;
    }
}// 创建随机形状对象

void QuestionBank::generateQuestions(int num) {
    totalQuestions = num;
    correctAnswers = 0;
    wrongQuestions.clear(); // 新的一轮练习，清空错题本
    for (int i = 0; i < num; ++i) {
        Shape* shape = createRandomShape();
        shape->getshape(); // 生成随机形状
        shapes.push_back(shape); // 将形状添加到向量中
    }
    cout << "已生成 " << num << " 道题目。" << endl;
}// 生成题目

void QuestionBank::startQuiz() {
    for (int i = 0; i < shapes.size(); ++i) {
        cout << "第 " << (i + 1) << " 题：" << endl;
        shapes[i]->printquestion(); // 打印问题
        cin >> *shapes[i]; // 输入用户答案
        if (shapes[i]->isRight()) {
            cout << "回答正确！" << endl;
            correctAnswers++;
        } else {
            cout << "回答错误！" << endl;
            wrongQuestions.push_back(i); // 错题存入错题本（记录题目索引）
        }
    }
    cout << "答题结束！总共答对了 " << correctAnswers << " 道题目。" << endl;
    // 实验四需求（6）汇总成绩并输出：成绩=答对题数，平均分=答对比例×100
    double avg = (totalQuestions > 0) ? correctAnswers * 100.0 / totalQuestions : 0.0;
    cout << "成绩汇总：答对 " << correctAnswers << " / " << totalQuestions
         << " 题，平均分 = " << fixed << setprecision(2) << avg << " 分" << endl;
}// 开始答题

void QuestionBank::reviewWrongQuestions() {
    cout << "错题回顾（不给答案，可重做）：" << endl;
    if (wrongQuestions.empty()) {
        cout << "没有错题，全部答对，无需回顾。" << endl;
        return;
    }
    for (size_t k = 0; k < wrongQuestions.size(); ++k) {
        int i = wrongQuestions[k]; // 从错题本取出原题索引
        cout << "第 " << (i + 1) << " 题（错题）：" << endl;
        shapes[i]->printquestion(); // 只显示原题，不显示正确答案
        cout << "是否重做本题？(1=重做 0=跳过)：";
        int choice;
        cin >> choice;
        if (choice == 1) {
            bool done = false;
            while (!done) {
                cin >> *shapes[i]; // 同一道题重新输入面积和周长
                if (shapes[i]->isRight()) {
                    correctAnswers++; // 错→对：答对题数 +1
                    cout << "回答正确！本题已从错题本移除。" << endl;
                    wrongQuestions.erase(wrongQuestions.begin() + k); // 从错题本移除
                    --k; // 删除后索引回退，继续遍历
                    done = true;
                } else {
                    cout << "回答错误！继续重做本题？(1=继续 0=放弃)：";
                    int again;
                    cin >> again;
                    if (again != 1) done = true; // 放弃则本题仍留在错题本
                }
            }
        }
    }
    cout << "回看结束。" << endl;
    // 汇总成绩并输出：成绩=答对题数，平均分=答对比例×100
    double avg = (totalQuestions > 0) ? correctAnswers * 100.0 / totalQuestions : 0.0;
    cout << "成绩汇总：答对 " << correctAnswers << " / " << totalQuestions
         << " 题，平均分 = " << fixed << setprecision(2) << avg << " 分" << endl;
}// 错题回顾（错题本重做）

void QuestionBank::saveWrongToFile(const string& filename) {
    if (wrongQuestions.empty()) return; // 没有错题就不写
    ofstream fout(filename, ios::app); // 追加模式：不清空旧文件，历史错题一直保留
    if (!fout) { // 打开失败检查
        cout << "文件打开失败：" << filename << endl;
        return;
    }
    for (size_t k = 0; k < wrongQuestions.size(); ++k) {
        int i = wrongQuestions[k];
        // 每道错题写一行：题目描述 + 面积答案 + 周长答案
        fout << "第 " << (i + 1) << " 题：" << shapes[i]->getQuestionInfo()
             << "（面积=" << shapes[i]->getMjAnswer()
             << "，周长=" << shapes[i]->getZcAnswer() << "）" << endl;
    }
    fout.close();
    cout << "本次错题已追加写入 " << filename << "（历史错题）" << endl;
}// 把错题追加写入外部文件（文件流 ofstream + ios::app）
