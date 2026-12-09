#include<iostream>
#include<string>
#include<queue>
#include<vector>
#include<list>
#include<unordered_map>
#include<unordered_set>
#include<algorithm>
using namespace std;

// 贪心算法的策略：
// 从局部最优 -> 全局最优
// 整体思路为：
// 1、将解决问题的过程分为若干过程
// 2、每解决一个过程时，采取当前“最优”的策略
// 3、从而希望得到全局“最优”的策略

// 贪心算法的特点：
// 贪心策略的提出是没有标准与模板的，每一题的贪心策略都不同

// 如何真正意义上确定贪心策略的正确，需要数学证明（交换、数学归纳、反证法）

// https://leetcode.cn/problems/lexicographically-smallest-permutation-greater-than-target/description/
//class Solution {
//public:
//    string lexGreaterPermutation(string s, string target) {
//        int n = s.size();
//        int left[26] = { 0 };
//        for (int i = 0; i < n; i++)
//        {
//            left[s[i] - 'a']++;
//            left[target[i] - 'a']--;
//        }
//
//        for (int i = n - 1; i >= 0; i--)
//        {
//            int t = target[i] - 'a';
//            left[t]++;
//
//            bool flag = true;
//            for (auto& e : left)
//            {
//                if (e < 0)
//                {
//                    flag = false;
//                    break;
//                }
//            }
//            if (!flag)
//                continue;
//
//            for (int j = t + 1; j < 26; j++)
//            {
//                if (left[j] == 0)
//                    continue;
//
//                left[j]--;
//                target[i] = 'a' + j;
//                target.resize(i + 1);
//
//                for (int k = 0; k < 26; k++)
//                {
//                    target += string(left[k], 'a' + k);
//                }
//
//                return target;
//            }
//        }
//        return "";
//    }
//};


// https://leetcode.cn/problems/lemonade-change/description/
//class Solution {
//public:
//    bool lemonadeChange(vector<int>& bills) {
//        int five = 0, ten = 0;
//        for (auto& e : bills)
//        {
//            if (e == 5)
//                five++;
//            else if (e == 10)
//            {
//                if (!five)
//                    return false;
//                ten++;
//                five--;
//            }
//            else
//            {
//                if (ten && five)
//                {
//                    ten--;
//                    five--;
//                }
//                else if (!ten && five >= 3)
//                {
//                    five -= 3;
//                }
//                else
//                    return false;
//            }
//        }
//        return true;
//    }
//};


// https://leetcode.cn/problems/minimum-operations-to-halve-array-sum/description/
//class Solution {
//public:
//    int halveArray(vector<int>& nums) {
//        int count = 0;
//        double sum = 0;
//        priority_queue<double> heap;
//        for (auto& n : nums)
//        {
//            sum += n;
//            heap.push(n);
//        }
//        double aim = sum / 2;
//        while (sum > aim)
//        {
//            double tmp = heap.top() / 2;
//            heap.pop();
//            heap.push(tmp);
//            sum -= (tmp);
//            count++;
//        }
//        return count;
//    }
//};


// https://leetcode.cn/problems/largest-number/description/
//class Solution {
//public:
//    string largestNumber(vector<int>& nums) {
//        sort(nums.begin(), nums.end(), [](int left, int right) {
//            return to_string(left) + to_string(right) > to_string(right) + to_string(left);
//            });
//        if (nums[0] == 0)
//            return "0";
//        string ret;
//        for (auto& e : nums)
//        {
//            ret += to_string(e);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/wiggle-subsequence/description/
//class Solution {
//public:
//    int wiggleMaxLength(vector<int>& nums) {
//        int n = nums.size();
//        if (n < 2)
//            return n;
//        int ret = 0, left = 0;
//        for (int i = 0;i < n - 1;i++)
//        {
//            // 计算接下来的趋势
//            int right = nums[i + 1] - nums[i];
//            // 水平段直接跳过
//            if (!right)
//                continue;
//            // 出现拐点，累加波峰与波谷
//            if (right * left <= 0)
//                ret++;
//            left = right;
//        }
//        return ret + 1;
//    }
//};


// https://leetcode.cn/problems/longest-increasing-subsequence/description/
//class Solution {
//public:
//    int lengthOfLIS(vector<int>& nums) {
//        int n = nums.size();
//        vector<int> len;
//        len.push_back(nums[0]);
//        for (int i = 1;i < n;i++)
//        {
//            // 此时在递增的情况下能直接接上的情况下就直接接上
//            if (nums[i] > len.back())
//                len.push_back(nums[i]);
//            else
//            {
//                // 通过二分查找来定位要被更新的位置，
//                // 在不能接上最后一个位置的情况下，每个位置上的数应为该位置可放的最小值，
//                // 因为再要求序列最长的情况下，比这个最小值还要大的数一定可以被接到其后面
//                int left = 0, right = len.size() - 1;
//                while (left < right)
//                {
//                    int mid = (left + right) >> 1;
//                    if (len[mid] < nums[i])
//                        left = mid + 1;
//                    else
//                        right = mid;
//                }
//                len[left] = nums[i];
//
//            }
//
//        }
//        return len.size();
//
//    }
//};


// https://leetcode.cn/problems/increasing-triplet-subsequence/description/
// 解题思路与上题同，根据题目特点进行了空间优化
//class Solution {
//public:
//    const int INF = INT_MAX;
//    bool increasingTriplet(vector<int>& nums) {
//        int a = nums[0];
//        int b = INF;
//        for (auto& e : nums)
//        {
//            if (e > b)
//                return true;
//            if (e > a)
//                b = e;
//            else
//                a = e;
//        }
//        return false;
//    }
//};


// https://leetcode.cn/problems/longest-continuous-increasing-subsequence/description/
//class Solution {
//public:
//    int findLengthOfLCIS(vector<int>& nums) {
//        int n = nums.size();
//        if (n == 1)
//            return 1;
//        int l = 0, r = 1;
//        int ret = 0;
//        while (r < n)
//        {
//            if (nums[r] > nums[r - 1])
//            {
//                r++;
//            }
//            else
//            {
//                ret = max(ret, r - l);
//                l = r++;
//            }
//        }
//        ret = max(ret, r - l);
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock/description/
//class Solution {
//public:
//    int maxProfit(vector<int>& prices) {
//        int minCost = INT_MAX;
//        int maxprofit = 0;
//        for (auto e : prices)
//        {
//            maxprofit = max(e - minCost, maxprofit);
//            minCost = min(minCost, e);
//        }
//        return maxprofit;
//    }
//};


// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-ii/description/
//class Solution {
//public:
//    int maxProfit(vector<int>& prices) {
//        int ret = 0;
//        int n = prices.size();
//        if (n < 2)
//            return 0;
//        for (int buy = 0;buy < n;buy++)
//        {
//            int sell = buy;
//            while (sell + 1 < n && prices[sell + 1] > prices[sell])
//            {
//                sell++;
//            }
//            ret += prices[sell] - prices[buy];
//            buy = sell;
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/maximize-sum-of-array-after-k-negations/description/
//class Solution {
//public:
//    int largestSumAfterKNegations(vector<int>& nums, int k) {
//        int sum = 0;
//        int MinPositive = INT_MAX;
//        sort(nums.begin(), nums.end());
//        for (auto& e : nums)
//        {
//            if (e < 0 && k>0)
//            {
//                k--;
//                e = -e;
//            }
//            sum += e;
//            MinPositive = min(MinPositive, e);
//        }
//        if (k > 0 && (k % 2))
//        {
//            sum -= 2 * MinPositive;
//        }
//
//        return sum;
//    }
//};


// https://leetcode.cn/problems/sort-the-people/description/
//class Solution {
//public:
//    vector<string> sortPeople(vector<string>& names, vector<int>& heights) {
//        int n = names.size();
//        vector<int> index(n);
//        for (int i = 0;i < n;i++)
//        {
//            index[i] = i;
//        }
//        // 对下标进行排序
//        sort(index.begin(), index.end(), [&](int left, int right) {
//            return heights[left] > heights[right];
//            });
//        vector<string> ret;
//        for (auto& i : index)
//        {
//            ret.push_back(names[i]);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/advantage-shuffle/description/
// 思路：田忌赛马
//class Solution {
//public:
//    vector<int> advantageCount(vector<int>& nums1, vector<int>& nums2) {
//        int n = nums1.size();
//        vector<int> index(n), ret(n);
//        for (int i = 0;i < n;i++)
//        {
//            index[i] = i;
//        }
//        sort(nums1.begin(), nums1.end());
//        sort(index.begin(), index.end(), [&](int left, int right) {
//            return nums2[left] < nums2[right];
//            });
//        int left = 0, right = n - 1;
//        for (auto& e : nums1)
//        {
//            if (e <= nums2[index[left]])
//                ret[index[right--]] = e;
//            else
//                ret[index[left++]] = e;
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/longest-palindrome/description/
//class Solution {
//public:
//    int longestPalindrome(string s) {
//        int ret = 0;
//        unordered_map<char, int> hash;
//        for (auto& ch : s)
//        {
//            hash[ch]++;
//        }
//        for (auto& [key, val] : hash)
//        {
//            ret += val / 2 * 2;
//        }
//        if (ret < s.size())
//            ret++;
//        return ret;
//    }
//};


// https://leetcode.cn/problems/di-string-match/description/
//class Solution {
//public:
//    vector<int> diStringMatch(string s) {
//        int Min = 0, Max = s.size();
//        vector<int> ret(Max + 1);
//        int i = 0;
//        for (auto& ch : s)
//        {
//            if (ch == 'I')
//            {
//                ret[i++] = Min;
//                Min++;
//            }
//            else if (ch == 'D')
//            {
//                ret[i++] = Max;
//                Max--;
//            }
//        }
//        ret[i] = Max;
//        return ret;
//    }
//};


// https://leetcode.cn/problems/assign-cookies/description/
//class Solution {
//public:
//    int findContentChildren(vector<int>& g, vector<int>& s) {
//        int ret = 0;
//        sort(g.begin(), g.end());
//        sort(s.begin(), s.end());
//        int i = 0, j = 0;
//        while (j < s.size() && i < g.size())
//        {
//            if (s[j] >= g[i])
//            {
//                i++;
//                ret++;
//                j++;
//            }
//            else
//            {
//                j++;
//            }
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/optimal-division/description/
//class Solution {
//public:
//    string optimalDivision(vector<int>& nums) {
//        int n = nums.size();
//        if (n == 1)
//            return to_string(nums[0]);
//        else if (n == 2)
//        {
//            return to_string(nums[0]) + "/" + to_string(nums[1]);
//        }
//
//        string ret = to_string(nums[0]) + "/" + "(";
//        for (int i = 1;i < n - 1;i++)
//        {
//            ret += to_string(nums[i]);
//            ret += "/";
//        }
//        ret += to_string(nums[n - 1]) + ")";
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/jump-game-ii/description/
//class Solution {
//public:
//    int jump(vector<int>& nums) {
//        int n = nums.size();
//        int max_pos = 0, ret = 0, end = 0;
//        for (int i = 0;i < n - 1;i++)
//        {
//            max_pos = max(max_pos, i + nums[i]);
//            if (i == end)
//            {
//                end = max_pos;
//                ret++;
//            }
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/jump-game/description/
//class Solution {
//public:
//    bool canJump(vector<int>& nums) {
//        int n = nums.size();
//        if (n == 1)
//            return true;
//        int endPos = nums[0];
//        for (int i = 0;i <= endPos;i++)
//        {
//            endPos = max(i + nums[i], endPos);
//            if (endPos >= n - 1)
//                return true;
//        }
//        return false;
//    }
//};


// https://leetcode.cn/problems/minimum-cost-to-acquire-required-items/description/
//class Solution {
//public:
//    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
//        long long ret1 = (long long)cost1 * need1 + (long long)cost2 * need2;
//        long long moreneed = need1, morecost = cost1;
//        long long lessneed = need2, lesscost = cost2;
//        if (need1 < need2)
//        {
//            moreneed = need2;
//            morecost = cost2;
//            lessneed = need1;
//            lesscost = cost1;
//        }
//        long long ret2 = moreneed * costBoth;
//        long long ret3 = costBoth * lessneed + morecost * (moreneed - lessneed);
//        return min(ret1, min(ret2, ret3));
//    }
//};


// https://leetcode.cn/problems/gas-station/description/
//class Solution {
//public:
//    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
//        int n = gas.size(), sum = 0;
//        vector<int> diff(n);
//        for (int i = 0;i < n;i++)
//        {
//            diff[i] = gas[i] - cost[i];
//            sum += diff[i];
//        }
//        if (sum < 0)
//            return -1;
//
//        for (int i = 0;i < n;i++)
//        {
//            if (diff[i] < 0)
//                continue;
//            int cur = 0, j = i;
//            for (;j < 2 * n;j++)
//            {
//                cur += diff[j % n];
//                if (cur < 0)
//                {
//                    break;
//                }
//            }
//            if (cur >= 0)
//                return i;
//            // 找规律的贪心优化
//            i = j;
//        }
//        return -1;
//    }
//};


// https://leetcode.cn/problems/monotone-increasing-digits/description/
//class Solution {
//public:
//    int monotoneIncreasingDigits(int n) {
//        string s = to_string(n); // 把数字转化成字符串
//        int i = 0, m = s.size();
//        // 找第⼀个递减的位置
//        while (i + 1 < m && s[i] <= s[i + 1])
//            i++;
//        if (i + 1 == m)
//            return n; // 判断⼀下特殊情况
//        // 回推
//        while (i - 1 >= 0 && s[i] == s[i - 1])
//            i--;
//        s[i]--;
//        for (int j = i + 1; j < m; j++)
//            s[j] = '9';
//        return stoi(s);
//    }
//};


// https://leetcode.cn/problems/broken-calculator/description/
//class Solution {
//public:
//    int brokenCalc(int startValue, int target) {
//        int ret = 0;
//        while (target > startValue)
//        {
//            if (target % 2 == 0)
//                target /= 2;
//            else
//                target++;
//            ret++;
//        }
//        return ret + startValue - target;
//    }
//};


// https://leetcode.cn/problems/merge-intervals/description/
//class Solution {
//public:
//    vector<vector<int>> merge(vector<vector<int>>& intervals) {
//        sort(intervals.begin(), intervals.end());
//        vector<vector<int>> ret;
//        int left = intervals[0][0], right = intervals[0][1];
//        for (int i = 1;i < intervals.size();i++)
//        {
//            int a = intervals[i][0], b = intervals[i][1];
//            if (a <= right)
//            {
//                right = max(right, b);
//            }
//            else
//            {
//                ret.push_back({ left,right });
//                left = a;
//                right = b;
//            }
//        }
//        ret.push_back({ left,right });
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/non-overlapping-intervals/description/
//class Solution {
//public:
//    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
//        int n = intervals.size(), ret = 0;
//        sort(intervals.begin(), intervals.end());
//        int right = intervals[0][1];
//        for (int i = 1;i < n;i++)
//        {
//            int a = intervals[i][0], b = intervals[i][1];
//            if (a < right)
//            {
//                ret++;
//                right = min(right, b);
//            }
//            else
//            {
//                right = b;
//            }
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/minimum-number-of-changes-to-make-binary-string-beautiful/description/
//class Solution {
//public:
//    int minChanges(string s) {
//        int ret = 0;
//        for (int i = 0;i < s.size() - 1;i += 2)
//        {
//            ret += s[i] != s[i + 1];
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/minimum-number-of-arrows-to-burst-balloons/description/
//class Solution {
//public:
//    int findMinArrowShots(vector<vector<int>>& points) {
//        int n = points.size();
//        int ret = 0;
//        sort(points.begin(), points.end());
//        int left = points[0][0], right = points[0][1];
//        for (int i = 1;i < n;i++)
//        {
//            int a = points[i][0], b = points[i][1];
//            if (a <= right)
//                right = min(right, b);
//            else
//            {
//                right = b;
//                ret++;
//            }
//        }
//        return ++ret;
//    }
//};

// https://leetcode.cn/problems/integer-replacement/description/
//class Solution {
//public:
//    int integerReplacement(int n) {
//        int ret = 0;
//        while (n > 1)
//        {
//            if (n % 2)
//            {
//                if (n == 3)
//                    n = 1;
//                else if (n % 4 == 1)
//                    n = n / 2;
//                else if (n % 4 == 3)
//                    n = n / 2 + 1;
//                ret += 2;
//            }
//            else
//            {
//                n /= 2;
//                ret++;
//            }
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/russian-doll-envelopes/description/
//class Solution {
//public:
//    int maxEnvelopes(vector<vector<int>>& envelopes) {
//        // 对envelopes进行排序
//        sort(envelopes.begin(), envelopes.end(), [&](const vector<int>& x, const vector<int>& y) {
//            return x[0] != y[0] ? x[0] < y[0] : x[1] > y[1];
//            });
//
//        // 贪心与二分
//        vector<int> ret;
//        ret.emplace_back(envelopes[0][1]);
//
//        for (int i = 1; i < envelopes.size(); i++)
//        {
//            int tmp = envelopes[i][1];
//            if (tmp > ret.back())
//            {
//                ret.push_back(tmp);
//            }
//            else
//            {
//                int left = 0, right = ret.size() - 1;
//                while (left < right)
//                {
//                    int mid = (left + right) / 2;
//                    if (ret[mid] >= tmp) right = mid;
//                    else left = mid + 1;
//                }
//                ret[left] = tmp;
//            }
//        }
//        return ret.size();
//    }
//};


// https://leetcode.cn/problems/greatest-sum-divisible-by-three/description/
//class Solution {
//public:
//    int maxSumDivThree(vector<int>& nums) {
//        const int INF = 0x3f3f3f3f;
//        // x表示%3==1的数的最小值，y表示%3==2的数的最小值
//        // 其编号表示最小与次最小
//        int sum = 0, x1 = INF, x2 = INF, y1 = INF, y2 = INF;
//        for (auto& e : nums)
//        {
//            sum += e;
//            if (e % 3 == 1)
//            {
//                if (x1 > e)
//                    x2 = x1, x1 = e;
//                else if (x2 > e)
//                    x2 = e;
//            }
//            else if (e % 3 == 2)
//            {
//                if (y1 > e)
//                    y2 = y1, y1 = e;
//                else if (y2 > e)
//                    y2 = e;
//            }
//        }
//        if (sum % 3 == 0)
//            return sum;
//        else if (sum % 3 == 1)
//            return max(sum - x1, sum - y1 - y2);
//        else
//            return max(sum - x1 - x2, sum - y1);
//    }
//};


// https://leetcode.cn/problems/distant-barcodes/description/
//class Solution {
//public:
//    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
//        // 先处理个数最多的个数，从左往右按题目要求每隔一个位置就放一个数
//        // 因为答案是一定存在的，所以可以证明最多的个数一定是小于(n-1)/2
//        int n = barcodes.size();
//        unordered_map<int, int> hash;
//        int maxVal = 0, maxCount = 0;
//        for (auto& e : barcodes)
//        {
//            hash[e]++;
//            if (hash[e] > maxCount)
//            {
//                maxCount = hash[e];
//                maxVal = e;
//            }
//        }
//        vector<int> ret(n);
//        int index = 0;
//        for (int i = 0;i < maxCount;i++)
//        {
//            ret[index] = maxVal;
//            index += 2;
//        }
//
//        hash.erase(maxVal);
//        for (auto& [k, v] : hash)
//        {
//            for (int cnt = 0;cnt < v;cnt++)
//            {
//                if (index >= n)
//                    index = 1;
//                ret[index] = k;
//                index += 2;
//            }
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/reorganize-string/description/
//class Solution {
//public:
//    string reorganizeString(string s) {
//        int n = s.size();
//        char maxVal = 0;
//        int maxCount = 0;
//        unordered_map<char, int> hash;
//        for (auto& ch : s)
//        {
//            ++hash[ch];
//            if (hash[ch] > maxCount)
//            {
//                maxCount = hash[ch];
//                maxVal = ch;
//            }
//        }
//
//        // 根据鸽巢原理，可证明要存在答案要求本题中元素的最大数量 < (n+1)/2
//        if (maxCount > (n + 1) / 2)
//            return "";
//        int index = 0;
//        for (int i = 0;i < maxCount;i++)
//        {
//            s[index] = maxVal;
//            index += 2;
//        }
//
//        hash.erase(maxVal);
//        for (auto& [k, v] : hash)
//        {
//            for (int i = 0;i < v;i++)
//            {
//                if (index >= n)
//                    index = 1;
//                s[index] = k;
//                index += 2;
//            }
//        }
//        return s;
//    }
//};


// https://leetcode.cn/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/description/
//class Solution {
//public:
//    int minimumBuckets(string hamsters) {
//        int ret = 0;
//        int lastFood = -2;
//        int n = hamsters.size();
//        // 贪心，如果仓鼠右边有位置则优先放食物
//        for (int i = 0;i < n;i++) {
//            if (i < n && hamsters[i] == '.')
//                continue;
//            if (lastFood == i - 1)
//                continue;
//            else if (i + 1 < n && hamsters[i + 1] == '.') {
//                lastFood = i + 1;
//                ret++;
//            }
//            else if (i > 0 && hamsters[i - 1] == '.') {
//                // 无右边位置，考虑左边
//                ret++;
//            }
//            else
//                return -1;
//        }
//        return ret;
//    }
//};