#ifndef QUESTIONBANK_H
#define QUESTIONBANK_H

#include <string>
#include <vector>
#include "Shape.h"
#include "Moreshape.h"

class QuestionBank {
private:
    std::vector<Shape*> shapes; // 存储题目的向量
    std::vector<int> wrongQuestions; // 错题本
    int totalQuestions; // 总题目数
    int correctAnswers; // 正确答案数
public:
    QuestionBank(); // 构造函数
    ~QuestionBank(); // 析构函数
    void generateQuestions(int num); // 生成题目
    void startQuiz(); // 开始答题
    void reviewWrongQuestions(); // 错题回顾：只显示错题不给答案，可重做同一道题，答对从错题本移除并更新成绩
    void saveWrongToFile(const string& filename); // 把错题追加写入外部文件（历史错题一直保留）
};
#endif
