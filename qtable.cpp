#include "qtable.h"

template<typename T>
QTable<T>::QTable(int actionSize, double learningRate, double discountFactor) : aN(actionSize), learningRate(learningRate), discountFactor(discountFactor) {}

template<typename T>
void QTable<T>::createState(T state){
	assert(table.find(state) == table.end());
	table[state] = std::vector<double>(aN, 0);
}
template<typename T>
int QTable<T>::getAction(T state){
	if(table.find(state) == table.end()) return -1;
	std::vector<double>& actionVector = table[state];
	auto it = std::max_element(actionVector.begin(), actionVector.end());
	return std::distance(actionVector.begin(), it);
}
template<typename T>
void QTable<T>::addDecision(T state, int action){
	assert(0 <= action && action < aN);
	decisions.push({state, action});
}
template<typename T>
int QTable<T>::makeDecision(T state){
	int action = getAction(state);
	if(action == -1){
		action = 0;
		createState(state);
	}
	addDecision(state, action);
	return action;
}
template<typename T>
double QTable<T>::learnFunction(double qsa, double future_qsa, double reward){
	return (1.0 - learningRate) * qsa + learningRate * (reward + discountFactor * future_qsa);
}
template<typename T>
void QTable<T>::update(double reward, double rewardStep){
	double valFutureDecision = 0;
	bool isLast = true;

	while(!decisions.empty()){
		std::pair<T, int> decision = decisions.top();
		T state = decision.first; int action = decision.second;
		table[state][action] = learnFunction(table[state][action], valFutureDecision, ((isLast) ? reward : rewardStep));
		valFutureDecision = *std::max_element(table[state].begin(), table[state].end());

		isLast = false;
		decisions.pop();
	}
}

template class QTable<int>;
template class QTable<double>;
template class QTable<std::string>;
