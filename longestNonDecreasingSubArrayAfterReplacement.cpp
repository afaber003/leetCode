#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int ans = -1;
        pair<int, int> replacement = make_pair(-1, 0); // store the pair(index, replacementValue)
        for (int sourceIdx = 0; sourceIdx < nums.size(); sourceIdx++) {
            replacement.first = -1; // wipe replacement on each iteration
            int endIndex = sourceIdx + 1;

            // Iterate the second pointer across the entries
            while (endIndex < nums.size()) {
                if (!isIncreasing(getAdjustedValue(replacement, &nums, endIndex - 1), getAdjustedValue(replacement, &nums, endIndex))) {
                    if (replacement.first == -1) {
                        // def no replacement value for either of these so we're good to replace anything
                        const int endVal = getAdjustedValue(replacement, &nums, endIndex);
                        const int prevVal = getAdjustedValue(replacement, &nums, endIndex - 1);
                        const int prevPrevVal = (endIndex - 2) >= sourceIdx ? getAdjustedValue(replacement, &nums, endIndex - 2) : prevVal; // look back only if valid
                        if ((endIndex - 2 >= sourceIdx && prevPrevVal < prevVal && prevPrevVal <= endVal) || sourceIdx == endIndex - 1) { // case for changing the second to last one
                            replacement.first = endIndex - 1;
                            replacement.second = (sourceIdx == endIndex - 1) ? numeric_limits<int>::min() : prevPrevVal;
                        } else { // case for changing endIdx
                            replacement.first = endIndex;
                            replacement.second = prevVal;
                        }
                    } else {
                        // out of luck :(
                        break;
                    }
                }
                endIndex += 1; // iterate to the next end index to check
            }
            ans = max(ans, endIndex - sourceIdx);
            sourceIdx = max(sourceIdx, replacement.first - 2); // jump to the replacement point to skip unnecessary runs

            if (endIndex == nums.size()) return ans; // end early if we already reached the end
        }

        return ans;
    }

    static inline int getAdjustedValue(const pair<int, int>& replacement, const vector<int>* nums, const int& index) {
        return replacement.first == index ? replacement.second : nums->at(index);
    };

    // Is "non-decreasing" rather than increasing technically
    static inline bool isIncreasing(const int& left, const int& right) {
        return right >= left;
    }
};

int main() {
    // vector<int> input = {7, 0, 5, 10, 12, 14};
    // vector<int> input = { 1,2,3,1,2 };
    // vector<int> input = { 2,2,2,2,2 };
    vector<int> input = { 1, 1, 1, 1, 1 };
    printf("%d", Solution().longestSubarray(input));
}