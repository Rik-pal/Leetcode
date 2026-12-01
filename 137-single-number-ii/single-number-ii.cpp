class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int result = 0;
        for (int bit = 0; bit < 32; bit++) {
            int count = 0;
            for (int num : nums) {
                // Check bit-th bit
                if ((num >> bit) & 1) count++;
            }
            // Bits appearing a multiple of 3 times cancel out
            if (count % 3 != 0) {
                result |= (1 << bit);
            }
        }
        return result;
    }
};