#include <iostream>
#include <unordered_map>
#include <cassert>
#include <algorithm>
#include <stack>
#include <vector>

template<typename T>
class QTable {
        int aN;
        std::unordered_map<T, std::vector<double>> table;
        std::stack<std::pair<T, int>> decisions;
        double learningRate, discountFactor;

        public:
        QTable(int, double, double);
        void createState(T);
        int getAction(T);
        void addDecision(T, int);
        int makeDecision(T state);
        double learnFunction(double qsa, double future_qsa, double reward);
        void update(double reward, double rewardStep);
};



