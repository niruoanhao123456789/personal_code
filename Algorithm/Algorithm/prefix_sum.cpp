#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<unordered_map>
using namespace std;

// 前缀和算法：
// 用于快速求出数组中某个区间的和
// 创建一个前缀和数组，下标从1开始计数，下标为0处用于辅助处理；
// 若下标从0开始，则需考虑边界情况

// https://www.nowcoder.com/practice/acead2f4c28c401889915da98ecdc6bf?tpId=230&tqId=2021480&ru=/exam/oj&qru=/ta/dynamic-programming/question-ranking&sourceUrl=%2Fexam%2Foj%3Fpage%3D1%26tab%3D%25E7%25AE%2597%25E6%25B3%2595%25E7%25AF%2587%26topicId%3D196
//#include <iostream>
//#include<vector>
//using namespace std;
//
//int main() {
//    int n, q;
//    while (cin >> n >> q)
//    {
//        int l = 0, r = 0;
//        long long ret = 0;
//        vector<long long> v(n + 1);
//        vector<long long> dq(n + 1);
//        for (int i = 1; i < n + 1; i++)
//        {
//            cin >> v[i];
//            dq[i] = v[i] + dq[i - 1];
//        }
//
//        for (int i = 0; i < q; i++)
//        {
//            cin >> l >> r;
//            ret = dq[r] - dq[l - 1];
//            cout << ret << endl;
//        }
//
//    }
//
//    return 0;
//}

// https://www.nowcoder.com/practice/99eb8040d116414ea3296467ce81cbbc?tpId=230&tqId=2023819&ru=/exam/oj&qru=/ta/dynamic-programming/question-ranking&sourceUrl=%2Fexam%2Foj%3Fpage%3D1%26tab%3D%25E7%25AE%2597%25E6%25B3%2595%25E7%25AF%2587%26topicId%3D196
//#include <iostream>
//#include<vector>
//#include<cstdio>
//using namespace std;
//
//int main()
//{
//    int n, m, q;
//    while (scanf("%d%d%d", &n, &m, &q) != EOF)
//    {
//        long long ret = 0;
//        vector<vector<long long>> dq(n + 1, vector<long long>(m + 1));
//        vector<vector<long long>> arr(n + 1, vector<long long>(m + 1));
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                scanf("%lld", &arr[i][j]);
//                dq[i][j] = arr[i][j] + dq[i - 1][j] + dq[i][j - 1] - dq[i - 1][j - 1];
//            }
//        }
//        for (int i = 0; i < q; i++)
//        {
//            int x1, x2, y1, y2;
//            scanf("%d%d%d%d", &x1, &y1, &x2, &y2);
//            ret = dq[x2][y2] - dq[x2][y1 - 1] - dq[x1 - 1][y2] + dq[x1 - 1][y1 - 1];
//            printf("%lld\n", ret);
//        }
//    }
//
//    return 0;
//}

// https://leetcode.cn/problems/find-pivot-index/submissions/705871190/
//class Solution {
//public:
//    int pivotIndex(vector<int>& nums) {
//        size_t size = nums.size();
//        vector<int> front(size), back(size);
//        for (int i = 1; i < size; i++)
//        {
//            front[i] = front[i - 1] + nums[i - 1];					// 前缀和
//            back[size - i - 1] = back[size - i] + nums[size - i];		// 后缀和
//        }
//        for (int i = 0; i < size; i++)
//        {
//            if (front[i] == back[i])
//            {
//                return i;
//            }
//        }
//        return -1;
//    }
//};

// https://leetcode.cn/problems/product-of-array-except-self/description/
//class Solution {
//public:
//    vector<int> productExceptSelf(vector<int>& nums) {
//        int n = nums.size();
//        vector<int> pre(n, 1), suf(n, 1), answer(n, 1);
//        for (int i = 1; i < n; i++)
//        {
//            pre[i] = pre[i - 1] * nums[i - 1];
//            suf[n - 1 - i] = suf[n - i] * nums[n - i];
//        }
//        for (int i = 0; i < n; i++)
//        {
//            answer[i] = pre[i] * suf[i];
//        }
//
//        return answer;
//    }
//};


// https://leetcode.cn/problems/subarray-sum-equals-k/description/
//class Solution {
//public:
//    int subarraySum(vector<int>& nums, int k) {
//        unordered_map<int, int> hash;
//        hash[0] = 1;
//        int sum = 0, ret = 0;
//        for (auto e : nums)
//        {
//            sum += e; // 计算此时的前缀和
//            if (hash.count(sum - k))
//                ret += hash[sum - k]; // 统计个数
//            ++hash[sum];
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/subarray-sums-divisible-by-k/description/
// 
//  同余定理：  (a-b) % p = 0 -> a % p = b % p
//				(a+p*k) % p = a % p
//  c++/java中 负数%正数的处理：(a%p + p)%p 修正为正数
//class Solution {
//public:
//    int subarraysDivByK(vector<int>& nums, int k) {
//        unordered_map<int, int> hash;
//        hash[0] = 1;
//        int sum = 0, ret = 0;
//        for (auto e : nums)
//        {
//            sum += e;
//            if (hash.count((sum % k + k) % k))
//            {
//                ret += hash[(sum % k + k) % k];
//            }
//            ++hash[(sum % k + k) % k];
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/contiguous-array/description/
//class Solution {
//public:
//    int findMaxLength(vector<int>& nums) {
//        unordered_map<int, int> hash;
//        hash[0] = -1;
//        int sum = 0, ret = 0;
//        for (int i = 0; i < nums.size(); i++)
//        {
//            if (nums[i] == 0)
//                sum += -1;
//            else
//                sum += 1;
//            if (hash.count(sum))
//                ret = max(ret, i - hash[sum]);
//            else
//                hash[sum] = i;
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/matrix-block-sum/description/
//class Solution {
//public:
//    vector<vector<int>> matrixBlockSum(vector<vector<int>>& mat, int k) {
//        int n = mat.size(), m = mat[0].size();
//        vector<vector<int>> dp(mat.size() + 1, vector<int>(mat[0].size() + 1));
//        vector<vector<int>> answer(n, vector<int>(m));
//
//        for (int i = 1; i < n + 1; i++)
//        {
//            for (int j = 1; j < m + 1; j++)
//            {
//                dp[i][j] = mat[i - 1][j - 1] + dp[i][j - 1] + dp[i - 1][j] - dp[i - 1][j - 1];
//            }
//        }
//
//        for (int i = 0; i < n; i++)
//        {
//            for (int j = 0; j < m; j++)
//            {
//                int x1 = max(0, i - k) + 1, y1 = max(0, j - k) + 1;
//                int x2 = min(n - 1, i + k) + 1, y2 = min(m - 1, j + k) + 1;
//                answer[i][j] = dp[x2][y2] - dp[x2][y1 - 1] - dp[x1 - 1][y2] + dp[x1 - 1][y1 - 1];
//            }
//        }
//        return answer;
//    }
//};


// https://leetcode.cn/problems/minimum-positive-sum-subarray/description/
//class Solution {
//public:
//    int minimumSumSubarray(vector<int>& nums, int l, int r) {
//        int n = nums.size();
//        vector<int> presum(n + 1);
//        for (int i = 1;i < n + 1;i++)
//        {
//            presum[i] = presum[i - 1] + nums[i - 1];
//        }
//        int ret = INT_MAX;
//        for (int len = l;len <= r;len++)
//        {
//            for (int begin = 0;begin + len <= n;begin++)
//            {
//                int sum = presum[begin + len] - presum[begin];
//                if (sum > 0)
//                    ret = min(ret, sum);
//            }
//        }
//        return ret == INT_MAX ? -1 : ret;
//    }
//};


// https://leetcode.cn/problems/path-sum-iii/description/
//class Solution {
//public:
//    using ll = long long;
//    int ret = 0;
//    int pathSum(TreeNode* root, int targetSum) {
//        if (!root)
//            return ret;
//
//        vector<ll> prefix_sum;
//        prefix_sum.emplace_back(0);
//        dfs(root, targetSum, prefix_sum);
//        return ret;
//    }
//
//    void dfs(TreeNode* root, int targetSum, vector<ll>& prefix_sum)
//    {
//        if (!root)
//            return;
//        prefix_sum.emplace_back(prefix_sum.back() + root->val);
//        int n = prefix_sum.size();
//        for (int i = 0;i < n - 1;i++)
//        {
//            if (prefix_sum.back() - prefix_sum[i] == targetSum)
//                ret++;
//        }
//        dfs(root->left, targetSum, prefix_sum);
//        dfs(root->right, targetSum, prefix_sum);
//        prefix_sum.pop_back();
//    }
//};