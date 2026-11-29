class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int total = 0, tank = 0, start = 0;

        for (int i = 0; i < gas.size(); i++) {
            int balance = gas[i] - cost[i];
            total += balance;
            tank  += balance;

            if (tank < 0) {
                start = i + 1;   // station i (and everything since start) can't work
                tank = 0;
            }
        }
        return total >= 0 ? start : -1;
    }
};