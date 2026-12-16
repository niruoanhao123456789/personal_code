#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<unordered_set>
#include<list>
using namespace std;

// 1、状态表示
//	  简单来说是dp表里的数值所表示的含义
//	  如何来？题目要求、经验总结、分析问题中发现重复子问题
// 2、状态转移方程
//	  即dp[i]= ？
//	  根据最近一步，来划分问题
// 3、初始化
//    保证填表时不越界
// 4、填表顺序
//    在填写当前状态时，所需的状态已经计算过了
// 5、返回值
//    题目要求 + 状态表示
// 6、空间优化
//	  滚动数组


// 背包问题



// https://leetcode.cn/problems/n-th-tribonacci-number/
//class Solution {
//public:
//    int tribonacci(int n) {
//        if (n == 0)
//            return 0;
//        if (n == 1 || n == 2)
//            return 1;
//
//        // 创建dp表
//        vector<int> dp(n + 1);
//        // 初始化
//        dp[0] = 0, dp[1] = dp[2] = 1;
//        // 填表
//        for (int i = 3; i <= n; i++)
//        {
//            dp[i] = dp[i - 1] + dp[i - 2] + dp[i - 3];
//        }
//
//        return dp[n];
//    }
//};
// 空间优化版
//class Solution {
//public:
//    int tribonacci(int n) {
//        if (n == 0)
//            return 0;
//        if (n == 1 || n == 2)
//            return 1;
//
//        int a = 0, b = 1, c = 1, d = 0;
//        for (int i = 3; i <= n; i++)
//        {
//            d = a + b + c;
//            a = b;
//            b = c;
//            c = d;
//        }
//        return d;
//    }
//};


// https://leetcode.cn/problems/three-steps-problem-lcci/description/
//class Solution {
//public:
//    int waysToStep(int n) {
//        if (n < 3)
//        {
//            return n;
//        }
//        // 1、创建dp表
//        vector<long long> dp(n + 1);
//        // 2、初始化
//        dp[1] = 1, dp[2] = 2, dp[3] = 4;
//        // 3、填表
//        for (int i = 4; i < n + 1; i++)
//        {
//            dp[i] = (dp[i - 1] + dp[i - 2] + dp[i - 3]) % 1000000007;
//        }
//        // 4、返回值
//        return dp[n];
//    }
//};


// https://leetcode.cn/problems/min-cost-climbing-stairs/description/
// 法一：dp[i]为到i位置的最小花费
//class Solution {
//public:
//    int minCostClimbingStairs(vector<int>& cost) {
//        int n = cost.size();
//        vector<int> dp(n + 1);
//        for (int i = 2; i < n + 1; i++)
//        {
//            dp[i] = min(dp[i - 1] + cost[i - 1], dp[i - 2] + cost[i - 2]);
//        }
//        return dp[n];
//    }
//};
//
// 法二：dp[i]为从i位置到楼顶的最小花费
//class Solution {
//public:
//    int minCostClimbingStairs(vector<int>& cost) {
//        int n = cost.size();
//        vector<int> dp(n);
//        dp[n - 1] = cost[n - 1], dp[n - 2] = cost[n - 2];
//        for (int i = n - 3; i >= 0; i--)
//        {
//            dp[i] = min(dp[i + 1], dp[i + 2]) + cost[i];
//        }
//        return min(dp[0], dp[1]);
//    }
//};


// https://leetcode.cn/problems/climbing-stairs-ii/description/
//class Solution {
//public:
//    int climbStairs(int n, vector<int>& costs) {
//        vector<int> dp(n + 3);
//        for (int i = 3;i < n + 3;i++)
//        {
//            dp[i] = costs[i - 3] + min(dp[i - 1] + 1, min(dp[i - 2] + 4, dp[i - 3] + 9));
//        }
//        return dp[n + 2];
//    }
//};


// https://leetcode.cn/problems/decode-ways/description/
//class Solution {
//public:
//    int numDecodings(string s) {
//        int n = s.size();
//        vector<int> dp(n);
//        dp[0] = s[0] != '0';
//        if (n < 2)
//            return dp[0];
//        int tmp = (s[0] - '0') * 10 + s[1] - '0';
//        if (s[0] != '0' && ((s[1] - '0') > 0 && (s[1] - '0') <= 9))
//            dp[1] += 1;
//        if (tmp >= 10 && tmp <= 26)
//            dp[1] += 1;
//
//        int i = 0;
//        for (i = 2; i < n; i++)
//        {
//            tmp = (s[i - 1] - '0') * 10 + s[i] - '0';
//            if (s[i] != '0')
//                dp[i] += dp[i - 1];
//            if (tmp >= 10 && tmp <= 26)
//                dp[i] += dp[i - 2];
//        }
//        return dp[i - 1];
//    }
//};
//
// 写法二
//class Solution {
//public:
//    int numDecodings(string s) {
//        int n = s.size();
//        vector<int> dp(n + 1);
//        dp[0] = 1; // 虚拟结点要保证后面填表是要正确的
//        dp[1] = s[0] != '0';
//
//        int i = 0;
//        for (i = 2; i <= n; i++)
//        {
//            int tmp = (s[i - 2] - '0') * 10 + s[i - 1] - '0';
//            if (s[i - 1] != '0')
//                dp[i] += dp[i - 1]; // 处理单编码的情况
//            if (tmp >= 10 && tmp <= 26)
//                dp[i] += dp[i - 2];
//        }
//        return dp[i - 1];
//    }
//};


// https://leetcode.cn/problems/unique-paths/description/
//class Solution {
//public:
//    int uniquePaths(int m, int n) {
//        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
//        dp[0][1] = 1;
//        for (int i = 1; i < m + 1; i++)
//        {
//            for (int j = 1; j < n + 1; j++)
//            {
//                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
//            }
//        }
//        return dp[m][n];
//    }
//};


// https://leetcode.cn/problems/unique-paths-ii/description/
//class Solution {
//public:
//    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
//        int n = obstacleGrid.size();
//        int m = obstacleGrid[0].size();
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
//        dp[0][1] = 1;
//        for (int i = 1; i <= n; i++)
//        {
//            for (int j = 1; j <= m; j++)
//            {
//                if (obstacleGrid[i - 1][j - 1])
//                {
//                    dp[i][j] = 0;
//                }
//                else
//                {
//                    dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
//                }
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/li-wu-de-zui-da-jie-zhi-lcof/description/
//class Solution {
//public:
//    int jewelleryValue(vector<vector<int>>& frame) {
//        int n = frame.size();
//        int m = frame[0].size();
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                dp[i][j] = frame[i - 1][j - 1] + max(dp[i - 1][j], dp[i][j - 1]);
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/minimum-falling-path-sum/description/
//class Solution {
//public:
//    int minFallingPathSum(vector<vector<int>>& matrix) {
//        int ret = INT_MAX;
//        int n = matrix.size(), m = matrix[0].size();
//        vector<vector<int>> dp(n + 1, vector<int>(m + 2, INT_MAX));
//        for (int i = 0; i < m + 2; i++)
//            dp[0][i] = 0;
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                dp[i][j] = matrix[i - 1][j - 1] + min(dp[i - 1][j - 1], min(dp[i - 1][j], dp[i - 1][j + 1]));
//            }
//        }
//        for (int i = 1; i < m + 1; i++)
//        {
//            ret = min(ret, dp[n][i]);
//        }
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/minimum-path-sum/description/
//class Solution {
//public:
//    int minPathSum(vector<vector<int>>& grid) {
//        int n = grid.size(), m = grid[0].size();
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1, INT_MAX));
//        dp[0][1] = dp[1][0] = 0;
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                dp[i][j] = grid[i - 1][j - 1] + min(dp[i - 1][j], dp[i][j - 1]);
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/dungeon-game/description/
//class Solution {
//public:
//    int calculateMinimumHP(vector<vector<int>>& dungeon) {
//        int n = dungeon.size(), m = dungeon[0].size();
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1, INT_MAX));
//        dp[n - 1][m] = dp[n][m - 1] = 1;
//        for (int i = n - 1; i >= 0; i--)
//        {
//            for (int j = m - 1; j >= 0; j--)
//            {
//                dp[i][j] = min(dp[i + 1][j], dp[i][j + 1]) - dungeon[i][j];
//                dp[i][j] = max(1, dp[i][j]);
//            }
//        }
//        return dp[0][0];
//    }
//};


// https://leetcode.cn/problems/the-masseuse-lcci/description/
//class Solution {
//public:
//    int massage(vector<int>& nums) {
//        if (!nums.size())
//            return 0;
//        int n = nums.size();
//        vector<int> f(n);   // 表示第i位置选
//        vector<int> g(n);   // 表示第i位置不选
//        f[0] = nums[0], g[0] = 0;
//        for (int i = 1; i < n; i++)
//        {
//            f[i] = nums[i] + g[i - 1];
//            g[i] = max(f[i - 1], g[i - 1]);
//        }
//        return max(f[n - 1], g[n - 1]);
//    }
//};


// https://leetcode.cn/problems/house-robber-ii/description/
//class Solution {
//public:
//    int rob(vector<int>& nums) {
//        int n = nums.size();
//        // 返回两种情况下的最大值
//        return max(nums[0] + rob1(nums, 2, n - 2), rob1(nums, 1, n - 1));
//    }
//
//    int rob1(vector<int>& nums, int left, int right)
//    {
//        if (left > right)
//            return 0;
//        int n = nums.size();
//        vector<int> f(n);
//        vector<int> g(n);
//        f[left] = nums[left];
//        for (int i = left + 1; i <= right; i++)
//        {
//            f[i] = nums[i] + g[i - 1];
//            g[i] = max(f[i - 1], g[i - 1]);
//        }
//        return max(f[right], g[right]);
//    }
//};


// https://leetcode.cn/problems/delete-and-earn/description/
//class Solution {
//public:
//    int deleteAndEarn(vector<int>& nums) {
//        vector<int> arr(10003); // 用arr存放nums中i的总和,再做一遍“打家劫舍”
//        for (auto e : nums)
//        {
//            arr[e] += e;
//        }
//        int n = arr.size();
//        vector<int> f(n);
//        vector<int> g(n);
//        f[0] = arr[0];
//        for (int i = 1; i < n; i++)
//        {
//            f[i] = g[i - 1] + arr[i];
//            g[i] = max(g[i - 1], f[i - 1]);
//        }
//        return max(f[n - 1], g[n - 1]);
//    }
//};


// https://leetcode.cn/problems/JEj789/description/
//class Solution {
//public:
//    int minCost(vector<vector<int>>& costs) {
//        int n = costs.size();
//        // 用dp[i][0]、dp[i][1]、dp[i][2]分别表示第i间房子上red,bule,green的最小花费
//        vector<vector<int>> dp(n + 1, vector<int>(3));
//        for (int i = 1; i < n + 1; i++)
//        {
//            dp[i][0] = min(dp[i - 1][1], dp[i - 1][2]) + costs[i - 1][0];
//            dp[i][1] = min(dp[i - 1][0], dp[i - 1][2]) + costs[i - 1][1];
//            dp[i][2] = min(dp[i - 1][1], dp[i - 1][0]) + costs[i - 1][2];
//        }
//        return min(min(dp[n][0], dp[n][1]), dp[n][2]);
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


// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-cooldown/description/
//class Solution {
//public:
//    int maxProfit(vector<int>& prices) {
//        int n = prices.size();
//        // dp[0][i]表示买入后的最大利润
//        // dp[1][i]表示冷冻其的最大利润
//        // dp[2][i]表示可交易的最大利润
//        vector<vector<int>> dp(3, vector<int>(n));
//        dp[0][0] = -prices[0];
//
//        // 用状态机思想来分析状态转移方程，并画个图来看
//        for (int i = 1; i < n; i++)
//        {
//            dp[0][i] = max(dp[0][i - 1], dp[2][i - 1] - prices[i]);
//            dp[1][i] = dp[0][i - 1] + prices[i];
//            dp[2][i] = max(dp[2][i - 1], dp[1][i - 1]);
//        }
//
//        return max(dp[1][n - 1], dp[2][n - 1]);
//    }
//};


// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-ii/description/
//class Solution {
//public:
//    int maxProfit(vector<int>& prices) {
//        int n = prices.size();
//        vector<int> f(n);
//        vector<int> g(n);
//        f[0] = -prices[0];
//        for (int i = 1; i < n; i++)
//        {
//            f[i] = max(f[i - 1], g[i - 1] - prices[i]);
//            g[i] = max(g[i - 1], f[i - 1] + prices[i]);
//        }
//
//        return g[n - 1];
//    }
//};


// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/description/
//class Solution {
//public:
//    int maxProfit(vector<int>& prices, int fee) {
//        int n = prices.size();
//        vector<int> purchase(n);
//        vector<int> sell(n);
//        purchase[0] = -prices[0];
//        for (int i = 1; i < n; i++)
//        {
//            purchase[i] = max(purchase[i - 1], sell[i - 1] - prices[i]);
//            sell[i] = max(sell[i - 1], purchase[i - 1] + prices[i] - fee);
//        }
//        return sell[n - 1];
//    }
//};


// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iii/description/
//class Solution {
//public:
//    int maxProfit(vector<int>& prices) {
//        int ret = -0x3f3f3f3f;
//        int n = prices.size();
//        // dp[i][j]表示第i+1天第j+1次交易获得的最大利润
//        vector<vector<int>>f(n, vector<int>(3, -0x3f3f3f3f));
//        vector<vector<int>> g(n, vector<int>(3, -0x3f3f3f3f));
//        f[0][0] = -prices[0], g[0][0] = 0;
//        for (int i = 1; i < n; i++)
//        {
//            for (int j = 0; j < 3; j++)
//            {
//                f[i][j] = max(f[i - 1][j], g[i - 1][j] - prices[i]);
//                g[i][j] = g[i - 1][j];
//                if (j >= 1)
//                    g[i][j] = max(g[i - 1][j], f[i - 1][j - 1] + prices[i]);
//            }
//        }
//        for (int j = 0; j < 3; j++)
//            ret = max(ret, g[n - 1][j]);
//        return ret;
//    }
//};


// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iv/description/
//class Solution {
//public:
//    int maxProfit(int k, vector<int>& prices)
//    {
//        int n = prices.size();
//        vector<vector<int>> f(n, vector<int>(k + 1, -0x3f3f3f3f));
//        vector<vector<int>> g = f;
//        f[0][0] = -prices[0], g[0][0] = 0;
//        for (int i = 1; i < n; i++)
//        {
//            for (int j = 0; j < k + 1; j++)
//            {
//                f[i][j] = max(f[i - 1][j], g[i - 1][j] - prices[i]);
//                if (j >= 1)
//                    g[i][j] = max(g[i - 1][j], f[i - 1][j - 1] + prices[i]);
//                else
//                    g[i][j] = g[i - 1][j];
//            }
//        }
//        int ret = 0;
//        for (int j = 0; j < k + 1; j++)
//            ret = max(ret, g[n - 1][j]);
//        return ret;
//    }
//};


// https://leetcode.cn/problems/maximum-subarray/description/
//class Solution {
//public:
//    int maxSubArray(vector<int>& nums) {
//        int n = nums.size();
//        vector<int> dp(n + 1);
//        dp[0] = -0x3f3f3f3f;
//        int ret = -0x3f3f3f3f;
//        for (int i = 1; i < n + 1; i++)
//        {
//            dp[i] = max(nums[i - 1], dp[i - 1] + nums[i - 1]);
//            ret = max(ret, dp[i]);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/maximum-sum-circular-subarray/description/
//class Solution {
//public:
//    int maxSubarraySumCircular(vector<int>& nums) {
//        int n = nums.size();
//        int sum = 0;
//        int ret1 = INT_MIN, ret2 = INT_MAX;
//        vector<int> f(n + 1); // 最大和数组
//        vector<int> g = f; // 最小和数组
//
//        for (int i = 1; i < n + 1; i++)
//        {
//            f[i] = max(nums[i - 1], f[i - 1] + nums[i - 1]);
//            g[i] = min(nums[i - 1], g[i - 1] + nums[i - 1]);
//            sum += nums[i - 1];
//            ret1 = max(ret1, f[i]);
//            ret2 = min(ret2, g[i]);
//        }
//
//        return sum == ret2 ? ret1 : max(ret1, sum - ret2);
//    }
//};


// https://leetcode.cn/problems/maximum-product-subarray/description/
//class Solution {
//public:
//    int maxProduct(vector<int>& nums)
//    {
//        int n = nums.size();
//        int ret = INT_MIN;
//        vector<int> f(n + 1);
//        auto g = f;
//        f[0] = g[0] = 1;
//        for (int i = 1; i < n + 1; i++)
//        {
//            f[i] = max(max(nums[i - 1], f[i - 1] * nums[i - 1]), g[i - 1] * nums[i - 1]);
//            g[i] = min(min(nums[i - 1], f[i - 1] * nums[i - 1]), g[i - 1] * nums[i - 1]);
//            ret = max(ret, f[i]);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/maximum-length-of-subarray-with-positive-product/description/
//class Solution {
//public:
//    int getMaxLen(vector<int>& nums) {
//        int n = nums.size();
//        vector<int> f(n + 1); // 表示以i坐标结尾的乘积为正数的最长子数组的长度
//        auto g = f;         // 表示以i坐标结尾的乘积为负数的最长子数组的长度
//        int ret = 0;
//        for (int i = 1; i < n + 1; i++)
//        {
//            if (nums[i - 1] > 0)
//            {
//                f[i] = f[i - 1] + 1;
//                g[i] = g[i - 1] == 0 ? 0 : g[i - 1] + 1;
//            }
//            else if (nums[i - 1] < 0)
//            {
//                f[i] = g[i - 1] == 0 ? 0 : g[i - 1] + 1;
//                g[i] = f[i - 1] + 1;
//            }
//            ret = max(ret, f[i]);
//        }
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/arithmetic-slices/description/
//class Solution {
//public:
//    int numberOfArithmeticSlices(vector<int>& nums) {
//        int n = nums.size();
//        int ret = 0;
//        vector<int> dp(n);
//        for (int i = 2; i < n; i++)
//        {
//            dp[i] = nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2] ? dp[i - 1] + 1 : 0;
//            ret += dp[i];
//        }
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/longest-turbulent-subarray/description/
//class Solution {
//public:
//    int maxTurbulenceSize(vector<int>& arr) {
//        int n = arr.size();
//        if (n == 1)
//            return 1;
//        int ret = INT_MIN;
//        vector<int> f(n, 1), g(n, 1);
//        for (int i = 1; i < n; i++)
//        {
//            if (arr[i] > arr[i - 1])
//                f[i] = g[i - 1] + 1;
//            else if (arr[i] < arr[i - 1])
//                g[i] = f[i - 1] + 1;
//            ret = max(ret, max(f[i], g[i]));
//        }
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/word-break/description/
//class Solution {
//public:
//    bool wordBreak(string s, vector<string>& wordDict) {
//        int n = s.size();
//        unordered_set<string> hash;
//        for (auto& e : wordDict)
//        {
//            hash.insert(e);
//        }
//        vector<bool> dp(n + 1);
//        dp[0] = true;
//        s = ' ' + s; // 是原始字符串的下标统一加一
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = i; j >= 1; j--) // 最后一个单词的起始位置
//            {
//                if (dp[j - 1] && hash.count(s.substr(j, i - j + 1)))
//                {
//                    dp[i] = true;
//                    break;
//                }
//            }
//        }
//
//        return dp[n];
//    }
//};


// https://leetcode.cn/problems/unique-substrings-in-wraparound-string/description/
//class Solution {
//public:
//    
//    int findSubstringInWraproundString(string s)
//    {
//        int sum = 0;
//        int n = s.size();
//        vector<int> dp(n, 1);   // 表示以第i位置结尾的字串个数
//		  int dpmaxcnt[26] = { 0 };   // 分别记录以26个字母结尾的子串最大个数，用于去重
//        dpmaxcnt[s[0] - 'a'] = 1;
//        for (int i = 1; i < n; i++)
//        {
//            if (s[i - 1] + 1 == s[i] || (s[i - 1] == 'z' && s[i] == 'a'))
//            {
//                dp[i] += dp[i - 1];
//            }
//            dpmaxcnt[s[i] - 'a'] = max(dpmaxcnt[s[i] - 'a'], dp[i]);
//        }
//        for (auto& e : dpmaxcnt)
//        {
//            sum += e;
//        }
//
//        return sum;
//    }
//};


// https://leetcode.cn/problems/longest-increasing-subsequence/description/
//class Solution {
//public:
//    int lengthOfLIS(vector<int>& nums) {
//        int n = nums.size();
//        int ret = 1;
//        vector<int> dp(n, 1);
//        for (int i = 1; i < n; i++)
//        {
//            for (int j = 0; j < i; j++)
//            {
//                if (nums[i] > nums[j])
//                {
//                    dp[i] = max(dp[j] + 1, dp[i]);
//                }
//            }
//            ret = max(dp[i], ret);
//        }
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/wiggle-subsequence/description/
//class Solution {
//public:
//    int wiggleMaxLength(vector<int>& nums)
//    {
//        int ret = 1;
//        int n = nums.size();
//        vector<int> f(n, 1);
//        auto g = f;
//        for (int i = 1; i < n; i++)
//        {
//            for (int j = 0; j < i; j++)
//            {
//                if (nums[i] > nums[j])
//                {
//                    f[i] = max(g[j] + 1, f[i]);
//                }
//                else if (nums[i] < nums[j])
//                {
//                    g[i] = max(f[j] + 1, g[i]);
//                }
//            }
//            ret = max(ret, max(f[i], g[i]));
//        }
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/number-of-longest-increasing-subsequence/description/
//class Solution {
//public:
//    int findNumberOfLIS(vector<int>& nums)
//    {
//        int n = nums.size();
//        vector<int> len(n, 1), count(n, 1);
//        int retlen = 1, retcount = 1;
//        for (int i = 1; i < n; i++)
//        {
//            for (int j = 0; j < i; j++)
//            {
//                if (nums[i] > nums[j])
//                {
//                    if (len[j] + 1 == len[i])
//                    {
//                        count[i] += count[j];
//                    }
//                    else if (len[j] + 1 > len[i])
//                    {
//                        count[i] = count[j];
//                        len[i] = len[j] + 1;
//                    }
//                }
//            }
//            if (retlen < len[i])
//            {
//                retlen = len[i];
//                retcount = count[i];
//            }
//            else if (retlen == len[i])
//            {
//                retcount += count[i];
//            }
//        }
//        return retcount;
//    }
//};


// https://leetcode.cn/problems/maximum-length-of-pair-chain/description/
//class Solution {
//public:
//    int findLongestChain(vector<vector<int>>& pairs) {
//        sort(pairs.begin(), pairs.end());
//        int n = pairs.size();
//        int ret = 1;
//        vector<int> dp(n, 1);
//        for (int i = 1; i < n; i++)
//        {
//            for (int j = 0; j < i; j++)
//            {
//                if (pairs[i][0] > pairs[j][1])
//                {
//                    dp[i] = max(dp[j] + 1, dp[i]);
//                }
//            }
//            ret = max(ret, dp[i]);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/longest-valid-parentheses/
//class Solution {
//public:
//    int longestValidParentheses(string s) {
//        int n = s.size();
//        if (!n)
//            return 0;
//        int ret = 0;
//        // dp[i] 表示以下标 i 字符结尾的最长有效括号的长度
//        vector<int> dp(n + 1);
//        for (int i = 2;i < n + 1;i++)
//        {
//            if (s[i - 1] == ')')
//            {
//                if (s[i - 2] == '(')
//                    dp[i] = dp[i - 2] + 2;
//                else if (i - dp[i - 1] - 2 >= 0 && s[i - dp[i - 1] - 2] == '(')
//                {
//                    dp[i] = dp[i - 1] + dp[i - dp[i - 1] - 2] + 2;
//                }
//            }
//            ret = max(ret, dp[i]);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/longest-arithmetic-subsequence-of-given-difference/description/
//class Solution {
//public:
//    int longestSubsequence(vector<int>& arr, int difference)
//    {
//        unordered_map<int, int> hash; // arr[i]与dp[i]
//        int ret = 1;
//        for (int i = 0; i < arr.size(); i++)
//        {
//            hash[arr[i]] = hash[arr[i] - difference] + 1;
//            ret = max(ret, hash[arr[i]]);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/longest-increasing-path-in-a-matrix/description/
//class Solution {
//public:
//    int lenLongestFibSubseq(vector<int>& arr)
//    {
//        int n = arr.size();
//        int ret = 2;
//        unordered_map<int, int> hash;
//        for (int i = 0; i < n; i++)
//        {
//            hash[arr[i]] = i;
//        }
//        vector<vector<int>> dp(n, vector(n, 2));
//        for (int j = 2; j < n; j++) // 固定最后一个元素
//        {
//            for (int i = 1; i < j; i++) // 固定倒数第二个元素
//            {
//                int a = arr[j] - arr[i];
//                if (a < arr[i] && hash.count(a))
//                {
//                    dp[i][j] = dp[hash[a]][i] + 1;
//                }
//                ret = max(ret, dp[i][j]);
//            }
//        }
//        return ret < 3 ? 0 : ret;
//    }
//};


// https://leetcode.cn/problems/longest-arithmetic-subsequence/description/
//class Solution {
//public:
//    int longestArithSeqLength(vector<int>& nums)
//    {
//        int n = nums.size();
//        int ret = 2;
//        unordered_map<int, int> hash;
//        hash[nums[0]] = 0;
//        vector<vector<int>> dp(n, vector(n, 2));
//        for (int i = 1; i < n - 1; i++)
//        {
//            for (int j = i + 1; j < n; j++)
//            {
//                int tmp = nums[i] * 2 - nums[j];
//                if (hash.count(tmp))
//                {
//                    dp[i][j] = dp[hash[tmp]][i] + 1;
//                }
//                ret = max(ret, dp[i][j]);
//            }
//            hash[nums[i]] = i;
//
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/arithmetic-slices-ii-subsequence/description/
//class Solution {
//public:
//    int numberOfArithmeticSlices(vector<int>& nums) {
//        int n = nums.size();
//        int ret = 0;
//        vector<vector<int>> dp(n, vector<int>(n));
//        unordered_map<long long, vector<int>> hash;
//        for (int i = 0; i < n; i++)
//        {
//            hash[nums[i]].push_back(i);
//        }
//        for (int i = 2; i < n; i++)
//        {
//            for (int j = 1; j < i; j++)
//            {
//                long long tmp = (long long)nums[j] * 2 - nums[i];
//                if (hash.count(tmp))
//                {
//                    for (auto& e : hash[tmp])
//                    {
//                        if (e < j)
//                        {
//                            dp[j][i] += dp[e][j] + 1;
//                        }
//                        else
//                            break;
//                    }
//                }
//                ret += dp[j][i];
//            }
//
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/palindromic-substrings/description/
//class Solution {
//public:
//    int countSubstrings(string s)
//    {
//        int ret = 0;
//        int n = s.size();
//        vector<vector<bool>> dp(n, vector<bool>(n, false));
//        for (int i = n - 1; i >= 0; i--)
//        {
//            for (int j = i; j < n; j++)
//            {
//                if (s[i] == s[j])
//                {
//                    dp[i][j] = i + 1 < j ? dp[i + 1][j - 1] : true;
//                }
//                if (dp[i][j])
//                    ret++;
//            }
//        }
//        return ret;
//    }
//};


//  https://leetcode.cn/problems/longest-palindromic-substring/description/
//class Solution {
//public:
//    string longestPalindrome(string s)
//    {
//        int n = s.size();
//        int begin = 0, len = 1;
//        vector<vector<int>> dp(n, vector<int>(n));
//        for (int i = n - 1; i >= 0; i--)
//        {
//            for (int j = i; j < n; j++)
//            {
//                if (s[i] == s[j])
//                {
//                    dp[i][j] = i + 1 < j ? dp[i + 1][j - 1] : true;
//                }
//                if (dp[i][j] && j - i + 1 > len)
//                {
//                    len = j - i + 1;
//                    begin = i;
//                }
//            }
//        }
//        return s.substr(begin, len);
//    }
//};


// https://leetcode.cn/problems/palindrome-partitioning-iv/description/
//class Solution {
//public:
//    bool checkPartitioning(string s)
//    {
//        int n = s.size();
//        vector<vector<int>> dp(n, vector<int>(n));
//        for (int i = n - 1; i >= 0; i--)
//        {
//            for (int j = i; j < n; j++)
//            {
//                if (s[i] == s[j])
//                    dp[i][j] = i + 1 < j ? dp[i + 1][j - 1] : true;
//            }
//        }
//        for (int i = 1; i < n - 1; i++)
//        {
//            for (int j = i; j < n - 1; j++)
//            {
//                if (dp[0][i - 1] && dp[i][j] && dp[j + 1][n - 1])
//                    return true;
//            }
//        }
//        return false;
//    }
//};


// https://leetcode.cn/problems/palindrome-partitioning-ii/description/
//class Solution {
//public:
//    int minCut(string s) {
//        int n = s.size();
//        vector<int> ret(n, 0x3f3f3f3f);
//        vector<vector<bool>> dp(n, vector<bool>(n));
//        for (int i = n - 1; i >= 0; i--)
//        {
//            for (int j = 0; j < n; j++)
//            {
//                if (s[i] == s[j])
//                    dp[i][j] = i + 1 < j ? dp[i + 1][j - 1] : true;
//            }
//        }
//
//        for (int i = 0; i < n; i++)
//        {
//            if (!dp[0][i])
//            {
//                for (int j = 1; j <= i; j++)
//                {
//                    if (dp[j][i])
//                        ret[i] = min(ret[i], ret[j - 1] + 1);
//                }
//            }
//            else
//                ret[i] = 0;
//        }
//        return ret[n - 1];
//    }
//};


// https://leetcode.cn/problems/longest-palindromic-subsequence/description/
//class Solution {
//public:
//    int longestPalindromeSubseq(string s)
//    {
//        int n = s.size();
//        vector<vector<int>> dp(n, vector<int>(n)); // [i,j]位置内所有回文子序列的最长长度
//        for (int i = n - 1; i >= 0; i--)
//        {
//            dp[i][i] = 1;
//            for (int j = i + 1; j < n; j++)
//            {
//                if (s[i] == s[j])
//                {
//                    dp[i][j] = dp[i + 1][j - 1] + 2;
//                }
//                else
//                {
//                    dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
//                }
//            }
//        }
//        return dp[0][n - 1];
//    }
//};


// https://leetcode.cn/problems/minimum-insertion-steps-to-make-a-string-palindrome/description/
//class Solution {
//public:
//    int minInsertions(string s)
//    {
//        int n = s.size();
//        vector<vector<int>> dp(n, vector<int>(n)); // 表示[i,j]区间字符串变成回文的最小次数
//        for (int i = n - 1; i >= 0; i--)
//        {
//            for (int j = i + 1; j < n; j++)
//            {
//                if (s[i] == s[j])
//                    dp[i][j] = dp[i + 1][j - 1];
//                else
//                    dp[i][j] = min(dp[i][j - 1], dp[i + 1][j]) + 1;
//            }
//        }
//        return dp[0][n - 1];
//    }
//};


// https://leetcode.cn/problems/longest-common-subsequence/description/
//class Solution {
//public:
//    int longestCommonSubsequence(string text1, string text2)
//    {
//        int n = text1.size(), m = text2.size();
//        text1 = " " + text1;
//        text2 = " " + text2;
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1)); // 表示text1[0,i]与text2[0,j]之间公共子序列的最长长度,同时引入空串
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                if (text1[i] == text2[j])
//                {
//                    dp[i][j] = dp[i - 1][j - 1] + 1;
//                }
//                else
//                {
//                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
//                }
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/uncrossed-lines/description/
//class Solution {
//public:
//    int maxUncrossedLines(vector<int>& nums1, vector<int>& nums2) {
//        int n = nums1.size(), m = nums2.size();
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1));// 表示nums1[0,i]与nums2[0,j]之间公共子序列的最长长度
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                if (nums1[i - 1] == nums2[j - 1])
//                    dp[i][j] = dp[i - 1][j - 1] + 1;
//                else
//                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/distinct-subsequences/description/
//class Solution {
//public:
//    int numDistinct(string s, string t) {
//        int n = t.size(), m = s.size();
//        vector<vector<double>> dp(n + 1, vector<double>(m + 1)); // 表示s [0,j]区间内所有子序列有多少个t [0,i]区间内的字串
//        for (int j = 0; j <= m; j++)
//            dp[0][j] = 1;
//
//        for (int i = 1; i <= n; i++)
//        {
//            for (int j = 1; j <= m; j++)
//            {
//                if (s[j - 1] == t[i - 1])
//                    dp[i][j] += dp[i - 1][j - 1];
//                dp[i][j] += dp[i][j - 1];
//            }
//        }
//
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/wildcard-matching/description/
//class Solution {
//public:
//    bool isMatch(string s, string p) {
//        int n = s.size(), m = p.size();
//        s = " " + s;
//        p = " " + p;
//        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1));
//        dp[0][0] = true;
//        for (int j = 1; j < m + 1; j++)
//        {
//            if (p[j] == '*')
//                dp[0][j] = true;
//            else
//                break;
//        }
//
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                if (p[j] >= 'a' && p[j] <= 'z' && s[i] == p[j] && dp[i - 1][j - 1])
//                    dp[i][j] = true;
//                else if (p[j] == '?')
//                    dp[i][j] = dp[i - 1][j - 1];
//                else if (p[j] == '*')
//                    dp[i][j] = dp[i - 1][j] || dp[i][j - 1];
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/regular-expression-matching/description/
//class Solution {
//public:
//    bool isMatch(string s, string p) {
//        int n = s.size(), m = p.size();
//        s = " " + s;
//        p = " " + p;
//        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1));
//        dp[0][0] = true;
//        for (int j = 2; j < m + 1; j += 2)
//        {
//            if (p[j] == '*')
//                dp[0][j] = true;
//            else
//                break;
//        }
//
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                if (p[j] == '*')
//                    dp[i][j] = dp[i][j - 2] || (p[j - 1] == '.' || p[j - 1] == s[i]) && dp[i - 1][j];
//                else
//                    dp[i][j] = (p[j] == s[i] || p[j] == '.') && dp[i - 1][j -1];
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/predict-the-winner/description/
//class Solution {
//public:
//    bool predictTheWinner(vector<int>& nums) {
//        int n = nums.size();
//        vector<vector<int>> dp(n, vector<int>(n)); // dp[i][j] 表示作为先手，在区间 nums[i..j] 里进行选择可以获得的 相对分数。相对分数的意思是：当前自己的选择得分为正，对手的选择得分为负。
//
//        for (int i = n - 1; i >= 0; i--)
//        {
//            dp[i][i] = nums[i];
//            for (int j = i + 1; j < n; j++)
//            {
//                dp[i][j] = max(nums[i] - dp[i + 1][j], nums[j] - dp[i][j - 1]);
//            }
//        }
//
//        return dp[0][n - 1] >= 0;
//    }
//};


// https://leetcode.cn/problems/stone-game/description/
//class Solution {
//public:
//    bool stoneGame(vector<int>& piles) {
//        int n = piles.size();
//        vector<vector<int>> dp(n, vector<int>(n)); // dp[i][j] 表示piles[i..j]内该手所得相对于对手的石子数
//        for (int i = n - 1; i >= 0; i--)
//        {
//            dp[i][i] = piles[i];
//            for (int j = i + 1; j < n; j++)
//            {
//                dp[i][j] = max(piles[i] - dp[i + 1][j], piles[j] - dp[i][j - 1]);
//            }
//        }
//
//        return dp[0][n - 1] > 0;
//    }
//};


// https://leetcode.cn/problems/stone-game-iii/description/
//class Solution {
//public:
//    string stoneGameIII(vector<int>& stoneValue) {
//        int n = stoneValue.size();
//        vector<int> dp(n + 1, INT_MIN);
//        dp[n] = 0;
//        for (int i = n - 1; i >= 0; i--)
//        {
//            int presum = 0;
//            for (int j = i + 1; j <= i + 3 && j < n + 1; j++)
//            {
//                presum += stoneValue[j - 1];
//                dp[i] = max(dp[i], presum - dp[j]);
//            }
//        }
//
//        if (dp[0] == 0)
//            return "Tie";
//        else
//            return dp[0] > 0 ? "Alice" : "Bob";
//    }
//};


// https://leetcode.cn/problems/interleaving-string/description/
//class Solution {
//public:
//    bool isInterleave(string s1, string s2, string s3) {
//        int n = s1.size(), m = s2.size();
//        if (n + m != s3.size())
//            return false;
//        s1 = " " + s1;
//        s2 = " " + s2;
//        s3 = " " + s3;
//        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1));
//        dp[0][0] = true;
//        for (int j = 1; j < m + 1; j++)
//        {
//            if (s2[j] != s3[j])
//                break;
//            dp[0][j] = true;
//        }
//        for (int i = 1; i < n + 1; i++)
//        {
//            if (s1[i] != s3[i])
//                break;
//            dp[i][0] = true;
//        }
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                dp[i][j] = (s1[i] == s3[i + j] && dp[i - 1][j]) || (s2[j] == s3[i + j] && dp[i][j - 1]);
//            }
//        }
//        return dp[n][m];
//    }
//};


// https://leetcode.cn/problems/stone-game-viii/description/
//class Solution {
//public:
//    int stoneGameVIII(vector<int>& stones)
//    {
//        int n = stones.size();
//        vector<int> presum(n + 1);
//        for (int i = 1; i < n + 1; i++)
//        {
//            presum[i] = presum[i - 1] + stones[i - 1];
//        }
//        vector<int> dp(n + 1);
//        dp[n] = presum[n];
//        for (int i = n - 1; i >= 2; i--)
//        {
//            dp[i] = max(dp[i + 1], presum[i] - dp[i + 1]);
//        }
//        return dp[2];
//    }
//};


// https://leetcode.cn/problems/minimum-ascii-delete-sum-for-two-strings/description/
//class Solution {
//public:
//    int minimumDeleteSum(string s1, string s2) {
//        int n = s1.size(), m = s2.size();
//        int sum = 0;
//        for (char ch : s1)
//        {
//            sum += ch;
//        }
//        for (char ch : s2)
//        {
//            sum += ch;
//        }
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = 1;j < m + 1;j++)
//            {
//                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
//                if (s1[i - 1] == s2[j - 1])
//                    dp[i][j] = max(dp[i - 1][j - 1] + s1[i - 1], dp[i][j]);
//
//            }
//        }
//        return sum - dp[n][m] * 2;
//    }
//};


// https://leetcode.cn/problems/number-of-sets-of-k-non-overlapping-line-segments/description/
//class Solution {
//public:
//    int numberOfSets(int n, int k) {
//        int mod = 1000000007;
//        // dp[i][j] 表示在 [0,j] 的点上构造 i 条线段的合法方案数
//        vector<int> dp(n), prefixSums(n + 1);
//        for (int j = 0; j < n; j++)
//        {
//            dp[j] = 1;
//            prefixSums[j + 1] = (prefixSums[j] + dp[j]) % mod;
//        }
//        for (int i = 1; i <= k; i++)
//        {
//            dp[0] = 0;
//            for (int j = 1; j < n; j++)
//            {
//                dp[j] = (dp[j - 1] + prefixSums[j]) % mod;
//            }
//            for (int j = 0; j < n; j++)
//            {
//                prefixSums[j + 1] = (prefixSums[j] + dp[j]) % mod;
//            }
//        }
//        return dp[n - 1];
//    }
//};


// https://leetcode.cn/problems/maximum-length-of-repeated-subarray/description/
//class Solution {
//public:
//    int findLength(vector<int>& nums1, vector<int>& nums2) {
//        int n = nums1.size(), m = nums2.size();
//        int ret = 0;
//        // dp[i][j] 表示nums1以i位置结尾的子数组与nums2以j位置结尾的子数组之间最长公共子数组的长度
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = 1;j < m + 1;j++)
//            {
//                if (nums1[i - 1] == nums2[j - 1])
//                    dp[i][j] = dp[i - 1][j - 1] + 1;
//                else
//                    dp[i][j] = 0;
//                ret = max(ret, dp[i][j]);
//            }
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/edit-distance/description/
//class Solution {
//public:
//    int minDistance(string word1, string word2) {
//        // dp[i][j] 代表 word1 中前 i 个字符，变换到 word2 中前 j 个字符，最短需要操作的次数
//        int n = word1.size(), m = word2.size();
//        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
//        for (int i = 1;i < n + 1;i++)
//            dp[i][0] = i;
//        for (int j = 1;j < m + 1;j++)
//            dp[0][j] = j;
//
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = 1;j < m + 1;j++)
//            {
//                if (word1[i - 1] == word2[j - 1])
//                    dp[i][j] = dp[i - 1][j - 1];
//                else
//                    dp[i][j] = min(min(dp[i - 1][j], dp[i][j - 1]), dp[i - 1][j - 1]) + 1;
//
//            }
//        }
//        return dp[n][m];
//    }
//};


// 0-1背包问题 
// https://www.nowcoder.com/practice/fd55637d3f24484e96dad9e992d3f62e?tpId=230&tqId=2032484&ru=/exam/oj&qru=/ta/dynamic-programming/question-ranking&sourceUrl=%2Fexam%2Foj%3Fpage%3D1%26tab%3D%25E7%25AE%2597%25E6%25B3%2595%25E7%25AF%2587%26topicId%3D196
//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//const int N = 1010;
//
//int main()
//{
//    int n, V;
//    cin >> n >> V;
//    vector<int> v(n);
//    vector<int> w(n);
//    for (int i = 0;i < n;i++)
//    {
//        cin >> v[i] >> w[i];
//    }
//
//    vector<vector<int>> dp(n + 1, vector<int>(V + 1));
//	  // dp[i][j]  表示：从前  i  个物品中挑选，总体积「不超过」  j ，所有的选法中，能挑选出来的最⼤价值
//    for (int i = 1;i < n + 1;i++)
//    {
//        for (int j = 0;j < V + 1;j++)
//        {
//            dp[i][j] = dp[i - 1][j];
//            if (j >= v[i - 1])
//                dp[i][j] = max(dp[i][j], dp[i - 1][j - v[i - 1]] + w[i - 1]);
//        }
//    }
//    cout << dp[n][V] << endl;
//
// 
//	  // dp[i][j]  表示：从前  i  个物品中挑选，总体积「正好」等于  j ，所有的选法中，能挑选出来的最⼤价值
//    for (int i = 0;i < n + 1;i++)
//    {
//        for (int j = 0;j < V + 1;j++)
//        {
//            dp[i][j] = 0;
//        }
//    }
//    for (int j = 1;j < V + 1;j++)
//        dp[0][j] = -1;
//    for (int i = 1;i < n + 1;i++)
//    {
//        for (int j = 0;j < V + 1;j++)
//        {
//            dp[i][j] = dp[i - 1][j];
//            if (j >= v[i - 1] && dp[i - 1][j - v[i - 1]] != -1)
//                dp[i][j] = max(dp[i][j], dp[i - 1][j - v[i - 1]] + w[i - 1]);
//        }
//    }
//    cout << (dp[n][V] == -1 ? 0 : dp[n][V]) << endl;
//
//    return 0;
//}
// 
// 一维空间优化后
//int main()
//{
//    int n, V;
//    cin >> n >> V;
//    vector<int> v(n);
//    vector<int> w(n);
//    for (int i = 0;i < n;i++)
//    {
//        cin >> v[i] >> w[i];
//    }
//
//    vector<int> dp(V + 1);
//    // dp[i][j]  表示：从前  i  个物品中挑选，总体积「不超过」  j ，所有的选法中，能挑选出来的最⼤价值
//    for (int i = 1;i < n + 1;i++)
//    {
//        for (int j = V + 1;j >= v[i - 1];j--)
//        {
//                dp[j] = max(dp[j], dp[j - v[i - 1]] + w[i - 1]);
//        }
//    }
//    cout << dp[V] << endl;
//
//
//    // dp[i][j]  表示：从前  i  个物品中挑选，总体积「正好」等于  j ，所有的选法中，能挑选出来的最⼤价值
//    dp[0] = 0;
//    for (int j = 1;j < V + 1;j++)
//        dp[j] = -1;
//    for (int i = 1;i < n + 1;i++)
//    {
//        for (int j = V + 1;j >= v[i - 1];j--)
//        {
//            if (dp[j - v[i - 1]] != -1)
//                dp[j] = max(dp[j], dp[j - v[i - 1]] + w[i - 1]);
//        }
//    }
//    cout << (dp[V] == -1 ? 0 : dp[V]) << endl;
//
//    return 0;
//}



// https://leetcode.cn/problems/partition-equal-subset-sum/description/
//class Solution {
//public:
//    bool canPartition(vector<int>& nums) {
//        int sum = 0;
//        for (auto& v : nums)
//        {
//            sum += v;
//        }
//        if (sum % 2)
//            return false;
//        int n = nums.size();
//        int target = sum / 2;
//        vector<vector<bool>> dp(n + 1, vector<bool>(target + 1));
//        for (int i = 0;i < n + 1;i++)
//        {
//            dp[i][0] = true;
//        }
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = 0;j <= target;j++)
//            {
//                dp[i][j] = dp[i - 1][j];
//                if (j >= nums[i - 1])
//                    dp[i][j] = dp[i][j] || dp[i - 1][j - nums[i - 1]];
//            }
//        }
//
//        return dp[n][target];
//    }
//};
//
// 优化后
//class Solution {
//public:
//    bool canPartition(vector<int>& nums) {
//        int sum = 0;
//        for (auto& e : nums)
//        {
//            sum += e;
//        }
//        if (sum % 2)
//            return false;
//        int tagert = sum / 2;
//        int n = nums.size();
//        vector<bool> dp(tagert + 1);
//        dp[0] = true;
//        for (int i = 1;i <= n;i++)
//        {
//            for (int j = tagert;j >= nums[i - 1];j--)
//            {
//                dp[j] = dp[j] || dp[j - nums[i - 1]];
//            }
//        }
//        return dp[tagert];
//    }
//};


// https://leetcode.cn/problems/target-sum/description/
//class Solution {
//public:
//    int findTargetSumWays(vector<int>& nums, int target) {
//        // 设定所有+数的和为a
//        int sum = 0;
//        for (auto& e : nums)
//        {
//            sum += e;
//        }
//        int a = (sum + target) / 2;
//        if (a < 0 || (sum + target) % 2)
//            return 0;
//        int n = nums.size();
//        // 此时状态表示为选择加上nums里第i个数后等于j的方法数
//        vector<vector<int>> dp(n + 1, vector<int>(a + 1));
//        dp[0][0] = 1;
//        for (int i = 1;i <= n;i++)
//        {
//            for (int j = 0;j <= a;j++)
//            {
//                dp[i][j] = dp[i - 1][j];
//                if (j >= nums[i - 1])
//                    dp[i][j] += dp[i - 1][j - nums[i - 1]];
//            }
//        }
//        return dp[n][a];
//    }
//};
//
// 空间优化后
//class Solution {
//public:
//    int findTargetSumWays(vector<int>& nums, int target) {
//        // 设定所有+数的和为a
//        int sum = 0;
//        for (auto& e : nums)
//        {
//            sum += e;
//        }
//        int a = (sum + target) / 2;
//        if (a < 0 || (sum + target) % 2)
//            return 0;
//        int n = nums.size();
//        vector<int> dp(a + 1);
//        dp[0] = 1;
//        for (int i = 1;i <= n;i++)
//        {
//            for (int j = a;j >= nums[i - 1];j--)
//            {
//                dp[j] += dp[j - nums[i - 1]];
//            }
//        }
//        return dp[a];
//    }
//};


// https://leetcode.cn/problems/last-stone-weight-ii/description/
//class Solution {
//public:
//    int lastStoneWeightII(vector<int>& stones) {
//        // 注意到两个数相减所得的差最小时，这两个数是接近于这两个数相加的和的一半的
//        // 所以有以下状态表示
//        int n = stones.size();
//        int sum = 0;
//        for (auto& e : stones)
//        {
//            sum += e;
//        }
//        int aim = sum / 2;
//        // dp表示在不超过j的情况下到i位置的最大和
//        // 此时dp[n][aim]表示石头总和分成两份后较小的那份
//        vector<vector<int>> dp(n + 1, vector<int>(aim + 1));
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = 1;j < aim + 1;j++)
//            {
//                dp[i][j] = dp[i - 1][j];
//                if (j >= stones[i - 1])
//                    dp[i][j] = max(dp[i][j], dp[i - 1][j - stones[i - 1]] + stones[i - 1]);
//            }
//        }
//        return sum - 2 * dp[n][aim];
//    }
//};
//
// 优化后
//class Solution {
//public:
//    int lastStoneWeightII(vector<int>& stones) {
//		  // 本题对石头的操作可以理解为在各个数量的石头前添加正负号使得到的结果越小
//        // 注意到两个数相减所得的差最小时，这两个数是接近于这两个数相加的和的一半的
//        // 所以有以下状态表示
//        int n = stones.size();
//        int sum = 0;
//        for (auto& e : stones)
//        {
//            sum += e;
//        }
//        int aim = sum / 2;
//        // dp表示在不超过j的情况下到i位置的最大和
//        // 此时dp[n][aim]表示石头总和分成两份后较小的那份
//        vector<int> dp(aim + 1);
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = aim;j >= stones[i - 1];j--)
//            {
//                dp[j] = max(dp[j], dp[j - stones[i - 1]] + stones[i - 1]);
//            }
//        }
//        return sum - 2 * dp[aim];
//    }
//};

// https://leetcode.cn/problems/maximum-number-of-items-from-sale-i/description/
//class Solution {
//public:
//    int maximumSaleItems(vector<vector<int>>& items, int budget) {
//        int max_factor = 0;
//        int min_price = INT_MAX;
//        for (auto& e : items)
//        {
//            max_factor = max(max_factor, e[0]);
//            min_price = min(min_price, e[1]);
//        }
//
//        vector<int> cnt_factor(max_factor + 1);
//        for (auto& e : items)
//        {
//            cnt_factor[e[0]]++;
//        }
//
//        vector<int> cnt_multi(max_factor + 1);
//        vector<int> f(budget + 1);
//        int sum_price = 0;
//
//        for (auto& e : items)
//        {
//            int factor = e[0], price = e[1];
//
//            int& cnt = cnt_multi[factor];
//            if (cnt == 0)
//            {
//                for (int j = factor;j <= max_factor;j += factor)
//                {
//                    cnt += cnt_factor[j];
//                }
//            }
//
//            // 看作一个体积为price，价值为cnt的物品
//            // 已遍历的物品的体积和至多为 sum_price，大于这个值的体积和无法凑出来
//            sum_price = min(sum_price + price, budget);
//            for (int j = sum_price;j >= price;j--)
//            {
//                f[j] = max(f[j], f[j - price] + cnt);
//            }
//        }
//
//        int ret = 0;
//        for (int i = 0;i <= budget;i++)
//        {
//            ret = max(ret, f[i] + (budget - i) / min_price);
//        }
//
//        return ret;
//    }
//};


// https://leetcode.cn/problems/maximum-number-of-items-from-sale-ii/description/
//class Solution {
//public:
//    int maximumSaleItems(vector<vector<int>>& items, int budget) {
//        int n = items.size();
//        vector<int> cnt_factor(n + 1);
//        int min_price = INT_MAX;
//        for (auto& e : items)
//        {
//            cnt_factor[e[0]]++;
//            min_price = min(min_price, e[1]);
//        }
//
//        vector<int> cnt_multi(n + 1);
//        vector<pair<int, int>> a;
//
//        for (auto& e : items)
//        {
//            int factor = e[0], price = e[1];
//            // 贪心，用最小的价格买
//            if (price >= min_price * 2)
//            {
//                continue;
//            }
//
//            int& cnt = cnt_multi[factor];
//            if (!cnt)
//            {
//                for (int j = factor;j <= n;j += factor)
//                {
//                    cnt += cnt_factor[j];
//                }
//            }
//
//            if (cnt > 1)
//            {
//                a.emplace_back(price, cnt - 1); // factor 的倍数不包括该物品
//            }
//        }
//
//        sort(a.begin(), a.end());
//        int ret = 0;
//        for (auto& [price, cnt] : a)
//        {
//            if (budget < price)
//                break;
//            int c = min(cnt, budget / price);
//            budget -= price * c;
//            ret += c * 2;
//        }
//
//        return ret + budget / min_price; // 剩余的钱买最便宜的物品
//    }
//};


// 完全背包
//
// https://www.nowcoder.com/practice/237ae40ea1e84d8980c1d5666d1c53bc?tpId=230&tqId=2032575&ru=/exam/oj&qru=/ta/dynamic-programming/question-ranking&sourceUrl=%2Fexam%2Foj%3Fpage%3D1%26tab%3D%25E7%25AE%2597%25E6%25B3%2595%25E7%25AF%2587%26topicId%3D196
//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main()
//{
//    int n, V;
//    cin >> n >> V;
//    vector<int> w(n + 1), v(n + 1);
//    for (int i = 1;i < n + 1;i++)
//    {
//        cin >> v[i] >> w[i];
//    }
//
//    // 第一问
//    vector<vector<int>> dp(n + 1, vector<int>(V + 1));
//    for (int i = 1;i < n + 1;i++)
//    {
//        for (int j = 0;j < V + 1;j++)
//        {
//            dp[i][j] = dp[i - 1][j];
//            if (j >= v[i])
//                dp[i][j] = max(dp[i][j], dp[i][j - v[i]] + w[i]);
//        }
//    }
//    cout << dp[n][V] << endl;
//
//    // 第二题
//    for (int i = 0;i < n + 1;i++)
//    {
//        for (int j = 0;j < V + 1;j++)
//        {
//            dp[i][j] = 0;
//        }
//    }
//    for (int j = 1; j <= V; j++) dp[0][j] = -1;
//
//    for (int i = 1; i <= n; i++)
//    {
//        for (int j = 1; j <= V; j++)
//        {
//            dp[i][j] = dp[i - 1][j];
//            if (j >= v[i] && dp[i][j - v[i]] != -1)
//                dp[i][j] = max(dp[i][j], dp[i][j - v[i]] + w[i]);
//        }
//    }
//
//    cout << ((dp[n][V] == -1) ? 0 : dp[n][V]) << endl;
//
//    return 0;
//}
//
// 空间优化版本
//int main()
//{
//    int n, V;
//    cin >> n >> V;
//    vector<int> w(n + 1), v(n + 1);
//    for (int i = 1;i < n + 1;i++)
//    {
//        cin >> v[i] >> w[i];
//    }
//
//    // 第一问
//    vector<int> dp(V + 1);
//    for (int i = 1;i < n + 1;i++)
//    {
//        for (int j = v[i];j < V + 1;j++)
//        {
//            dp[j] = max(dp[j], dp[j - v[i]] + w[i]);
//        }
//    }
//    cout << dp[V] << endl;
//
//    // 第二题
//    for (int i = 1;i < V + 1;i++)
//    {
//        dp[i] = -1;
//    }
//
//    for (int i = 1; i <= n; i++)
//    {
//        for (int j = v[i]; j <= V; j++)
//        {
//            if (dp[j - v[i]] != -1)
//                dp[j] = max(dp[j], dp[j - v[i]] + w[i]);
//        }
//    }
//
//    cout << ((dp[V] == -1) ? 0 : dp[V]) << endl;
//
//    return 0;
//}
// 
// 代码写法优化
// 
//int main()
//{
//    int n, V;
//    cin >> n >> V;
//    vector<int> w(n + 1), v(n + 1);
//    for (int i = 1;i < n + 1;i++)
//    {
//        cin >> v[i] >> w[i];
//    }
//
//    // 第一问
//    vector<int> dp(V + 1);
//    for (int i = 1;i < n + 1;i++)
//    {
//        for (int j = v[i];j < V + 1;j++)
//        {
//            dp[j] = max(dp[j], dp[j - v[i]] + w[i]);
//        }
//    }
//    cout << dp[V] << endl;
//
//    // 第二题
//    for (int i = 1;i < V + 1;i++)
//    {
//        dp[i] = -0x3f3f3f3f;
//    }
//
//    for (int i = 1; i <= n; i++)
//    {
//        for (int j = v[i]; j <= V; j++)
//        {
//            dp[j] = max(dp[j], dp[j - v[i]] + w[i]);
//        }
//    }
//
//    cout << ((dp[V] < 0) ? 0 : dp[V]) << endl;
//
//    return 0;
//}


// https://leetcode.cn/problems/coin-change/description/
//class Solution {
//public:
//    const int INF = 0x3f3f3f3f;
//    int coinChange(vector<int>& coins, int amount) {
//        int n = coins.size();
//        // 表示从前i个硬币中挑选出，价值不超过j的硬币最小数量
//        vector<vector<int>> dp(n + 1, vector<int>(amount + 1));
//        for (int j = 1;j < amount + 1;j++)
//            dp[0][j] = INF;
//
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = 0;j < amount + 1;j++)
//            {
//                dp[i][j] = dp[i - 1][j];
//
//                if (j >= coins[i - 1])
//                    dp[i][j] = min(dp[i][j], dp[i][j - coins[i - 1]] + 1);
//
//            }
//        }
//        return dp[n][amount] >= INF ? -1 : dp[n][amount];
//    }
//};
//
// 优化后的版本
//class Solution {
//public:
//    const int INF = 0x3f3f3f3f;
//    int coinChange(vector<int>& coins, int amount) {
//        int n = coins.size();
//        // 表示从前i个硬币中挑选出，价值不超过j的硬币最小数量
//        vector<int> dp(amount + 1);
//        for (int j = 1;j < amount + 1;j++)
//            dp[j] = INF;
//
//        for (int i = 1;i < n + 1;i++)
//        {
//            for (int j = coins[i - 1];j < amount + 1;j++)
//            {
//                dp[j] = min(dp[j], dp[j - coins[i - 1]] + 1);
//
//            }
//        }
//        return dp[amount] >= INF ? -1 : dp[amount];
//    }
//};


// https://leetcode.cn/problems/minimum-xor-path-in-a-grid/description/
//class Solution {
//public:
//    int minCost(vector<vector<int>>& grid) {
//        int n = grid.size(), m = grid[0].size();
//
//        // 计算网格中可能的最大异或值范围
//        int maxVal = 0;
//        for (auto& row : grid) {
//            for (int val : row) {
//                maxVal = max(maxVal, val);
//            }
//        }
//        // 找到比 maxVal 大的下一个 2 的次幂作为状态空间大小
//        int maxXor = 1;
//        while (maxXor <= maxVal) maxXor <<= 1;
//
//        // dp[i][j][k] 表示从 (0,0) 到 (i,j) 是否存在异或值为 k 的路径
//        vector<vector<vector<bool>>> dp(n, vector<vector<bool>>(m, vector<bool>(maxXor, false)));
//
//        dp[0][0][grid[0][0]] = true;
//
//        for (int i = 0; i < n; i++) {
//            for (int j = 0; j < m; j++) {
//                if (i == 0 && j == 0) continue;
//
//                // 遍历所有可能的异或值
//                for (int k = 0; k < maxXor; k++) {
//                    // 如果上方或左侧能到达状态 k
//                    bool reachable = false;
//                    if (i > 0 && dp[i - 1][j][k]) reachable = true;
//                    if (!reachable && j > 0 && dp[i][j - 1][k]) reachable = true;
//
//                    // 如果可达，则异或当前格子的值
//                    if (reachable) {
//                        dp[i][j][k ^ grid[i][j]] = true;
//                    }
//                }
//            }
//        }
//
//        // 从 0 开始找最小的可达异或值
//        for (int k = 0; k < maxXor; k++) {
//            if (dp[n - 1][m - 1][k]) return k;
//        }
//        return -1;
//    }
//};


// https://leetcode.cn/problems/coin-change-ii/description/
//class Solution {
//public:
//    int change(int amount, vector<int>& coins) {
//        // dp[i][j] 表示从前i种挑选硬币总金额为j的方法数
//        vector<size_t> dp(amount + 1);
//        dp[0] = 1;
//        for (auto& coin : coins)
//        {
//            for (size_t j = coin;j < amount + 1;j++)
//                dp[j] += dp[j - coin];
//        }
//        return dp[amount];
//    }
//};


// https://leetcode.cn/problems/perfect-squares/description/
// class Solution {
//public:
//    int numSquares(int n) {
//        int m = sqrt(n);
//        // dp[i][j]表示从请前i个完全平方数中挑选，总和等于j的最少数量
//        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
//        const int INF = 0x3f3f3f3f;
//        for (int j = 1;j < n + 1;j++)
//        {
//            dp[0][j] = INF;
//        }
//        for (int i = 1;i < m + 1;i++)
//        {
//            for (int j = 1;j < n + 1;j++)
//            {
//                dp[i][j] = dp[i - 1][j];
//                if (j >= i * i)
//                    dp[i][j] = min(dp[i][j], dp[i][j - i * i] + 1);
//            }
//        }
//        return dp[m][n];
//    }
//};
// 
//class Solution {
//public:
//    int numSquares(int n) {
//        int m = sqrt(n);
//        // dp[i][j]表示从请前i个完全平方数中挑选，总和等于j的最少数量
//        vector<int> dp(n + 1, 0x3f3f3f3f);
//        dp[0] = 0;
//        for (int i = 1;i < m + 1;i++)
//        {
//            for (int j = i * i;j < n + 1;j++)
//            {
//                dp[j] = min(dp[j], dp[j - i * i] + 1);
//            }
//        }
//        return dp[n];
//    }
//};


// https://leetcode.cn/problems/ones-and-zeroes/description/
//class Solution {
//public:
//    int findMaxForm(vector<string>& strs, int m, int n) {
//        // dp[i][j][k]表示从前i个字符串中挑选，字符0的个数不超过j ，字符1的个数不超过k，所有的选法中，最大的长度
//        int len = strs.size();
//        vector<vector<int>> dp(m + 1,
//            vector<int>(n + 1));
//        for (int i = 1; i <= len; i++)
//        {
//            // 统计⼀下 0 1 的个数
//            int a = 0, b = 0;
//            for (auto ch : strs[i - 1])
//            {
//                if (ch == '0') a++;
//                else b++;
//            }
//            for (int j = m; j >= a; j--)
//            {
//                for (int k = n; k >= b; k--)
//                {
//                    dp[j][k] = max(dp[j][k], dp[j - a][k - b] + 1);
//                }
//            }
//        }
//        return dp[m][n];
//    }
//};


// https://leetcode.cn/problems/profitable-schemes/description/
//class Solution {
//public:
//    int profitableSchemes(int n, int minProfit, vector<int>& group, vector<int>& profit) {
//        int len = group.size();
//        // dp[i][j][k]表示：从前i个计划中挑选，总人数不超过j ，总利润至少为k ，一共有多少种选法
//        vector<vector<vector<int>>> dp(len + 1, vector<vector<int>>(n + 1, vector<int>(minProfit + 1)));
//        for (int j = 0;j < n + 1;j++)
//        {
//            dp[0][j][0] = 1;
//        }
//        for (int i = 1;i < len + 1;i++)
//        {
//            for (int j = 0;j < n + 1;j++)
//            {
//                for (int k = 0;k < minProfit + 1;k++)
//                {
//                    dp[i][j][k] = dp[i - 1][j][k];
//                    if (j >= group[i - 1])
//                        dp[i][j][k] += dp[i - 1][j - group[i - 1]][max(0, k - profit[i - 1])];
//                    dp[i][j][k] %= (long long)1e9 + 7;
//                }
//            }
//        }
//        return dp[len][n][minProfit];
//    }
//};
//
//class Solution {
//public:
//    int profitableSchemes(int n, int minProfit, vector<int>& group, vector<int>& profit) {
//        int len = group.size();
//        // dp[i][j][k]表示：从前i个计划中挑选，总人数不超过j ，总利润至少为k ，一共有多少种选法
//        vector<vector<int>> dp(n + 1, vector<int>(minProfit + 1));
//        for (int j = 0;j < n + 1;j++)
//        {
//            dp[j][0] = 1;
//        }
//        for (int i = 1;i < len + 1;i++)
//        {
//            for (int j = n;j >= group[i - 1];j--)
//            {
//                for (int k = minProfit;k >= 0;k--)
//                {
//                    dp[j][k] += dp[j - group[i - 1]][max(0, k - profit[i - 1])];
//                    dp[j][k] %= (long long)1e9 + 7;
//                }
//            }
//        }
//        return dp[n][minProfit];
//    }
//};


// https://leetcode.cn/problems/combination-sum-iv/description/
//class Solution {
//public:
//    int combinationSum4(vector<int>& nums, int target) {
//        // dp[i]表示要总和为i的排列数的和
//        vector<size_t> dp(target + 1);
//        dp[0] = 1;
//        for (int i = 1;i <= target;i++)
//        {
//            for (auto& e : nums)
//            {
//                if (e <= i)
//                    dp[i] += dp[i - e];
//            }
//        }
//        return dp[target];
//    }
//};


// https://leetcode.cn/problems/unique-binary-search-trees/description/
//class Solution {
//public:
//    int numTrees(int n) {
//        // 根据分析过程中所发现的子问题，抽象出状态表示
//        // dp[i]表示当中间节点的值为i时，一共有多少颗二叉搜索树。
//        // 二叉搜索树节点特点：左子节点 < 根节点 < 右字节点
//        vector<int> dp(n + 1);
//        dp[0] = 1;
//        for (int i = 1;i <= n;i++)
//        {
//            for (int j = 1;j <= i;j++)
//            {
//                dp[i] += dp[j - 1] * dp[i - j];
//            }
//        }
//        return dp[n];
//    }
//};