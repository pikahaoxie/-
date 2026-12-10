// 实验4 题目1：简单几何图形题库系统（多态性与虚函数 + 文件流读写）
// 基类 Shape 定义虚函数接口，5 个子类（正方形/长方形/圆形/三角形/梯形）各自实现面积与周长计算
// 题库类 QuestionBank 组合 vector<Shape*>（基类指针动态数组）统一管理多种图形题目
// 文件读写：启动时读取 wrong.txt 显示历史错题（ifstream），练习后把本次错题
//           追加写入 wrong.txt（ofstream + ios::app），历史错题一直保留可查看
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include "questionbank.h"

using namespace std;

int main() {

    srand(static_cast<unsigned int>(time(0))); // 设置随机数种子

    cout << "==============================================" << endl;
    cout << "     欢迎使用【几何图形练习系统】     " << endl;
    cout << "  题目类型：正方形 / 长方形 / 圆形 / 三角形 / 梯形" << endl;
    cout << "==============================================" << endl;

    // 【从外部读】启动时查看历史错题（文件流 ifstream）
    ifstream fin("wrong.txt");
    if (fin) {
        cout << "----- 历史错题 -----" << endl;
        string line;
        while (getline(fin, line)) {
            cout << line << endl;
        }
        fin.close();
        cout << "-------------------" << endl;
    }

    QuestionBank bank;                     // 创建题库对象（组合关系：题库拥有题目）

    int num;
    cout << "请输入本次练习的题目数（1~10）：";
    cin >> num;
    if (num < 1 || num > 10) {
        cout << "输入不合法，已按默认 3 题进行。" << endl;
        num = 3;
    }

    bank.generateQuestions(num);           // 随机生成 num 道题目（随机类型 + 随机参数）
    cout << endl << "----- 开始答题 -----" << endl;
    bank.startQuiz();                      // 逐题：显示图形 → 输入面积和周长 → 自动判分

    cout << endl << "----- 错题回顾（可重做） -----" << endl;
    bank.reviewWrongQuestions();           // 错题回顾：错题本里的原题重做，答对自动移除并更新成绩

    bank.saveWrongToFile("wrong.txt");

    cout << endl << "练习结束，谢谢使用！" << endl;
    return 0;
}
