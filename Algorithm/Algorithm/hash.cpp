#include<iostream>
#include<string>
#include<vector>
#include<unordered_map>
#include<unordered_set>
#include<algorithm>
using namespace std;

// https://leetcode.cn/problems/two-sum/description/
//class Solution {
//public:
//    vector<int> twoSum(vector<int>& nums, int target)
//    {
//        int n = nums.size();
//        unordered_map<int, int> hash;
//        for (int i = 0; i < n; i++)
//        {
//            int t = target - nums[i];
//            if (hash.count(t))
//                return { hash[t],i };
//            hash[nums[i]] = i;
//        }
//        return {};
//    }
//};


// https://leetcode.cn/problems/check-permutation-lcci/description/
//class Solution {
//public:
//    bool CheckPermutation(string s1, string s2)
//    {
//        if (s1.size() != s2.size())
//            return false;
//        int n = s1.size();
//        int hash[26] = { 0 };
//        for (int i = 0; i < n; i++)
//        {
//            hash[s1[i] - 'a']++;
//            hash[s2[i] - 'a']--;
//        }
//        for (int i = 0; i < 26; i++)
//        {
//            if (hash[i] != 0)
//                return false;
//        }
//        return true;
//    }
//};


// https://leetcode.cn/problems/contains-duplicate-ii/description/
//class Solution {
//public:
//    bool containsNearbyDuplicate(vector<int>& nums, int k)
//    {
//        unordered_map<int, int> hash;
//        int n = nums.size();
//        for (int i = 0; i < n; i++)
//        {
//            if (hash.count(nums[i]) && abs(i - hash[nums[i]]) <= k)
//            {
//                return true;
//            }
//            else
//            {
//                hash[nums[i]] = i;
//            }
//        }
//        return false;
//    }
//};


// https://leetcode.cn/problems/group-anagrams/description/
//class Solution {
//public:
//    vector<vector<string>> groupAnagrams(vector<string>& strs)
//    {
//        vector<vector<string>> ret;
//        unordered_map<string, vector<string>> hash;
//        for (int i = 0; i < strs.size(); i++)
//        {
//            string t = strs[i];
//            sort(t.begin(), t.end());
//            hash[t].push_back(strs[i]);
//        }
//        for (auto& strs : hash)
//        {
//            ret.push_back(strs.second);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/longest-consecutive-sequence/description/
//class Solution {
//public:
//    int longestConsecutive(vector<int>& nums) {
//        unordered_set<int> hash(nums.begin(), nums.end());
//        int ret = 0;
//        for (auto& e : hash)
//        {
//            // 寻找起点
//            if (hash.count(e - 1))
//                continue;
//
//            int next = e + 1;
//            while (hash.count(next))
//            {
//                next++;
//            }
//            ret = max(ret, next - e);
//        }
//        return ret;
//    }
//};


// https://leetcode.cn/problems/first-missing-positive/description/
//class Solution {
//public:
//    int firstMissingPositive(vector<int>& nums) {
//        // 原地哈希就相当于，让每个数字n都回到下标为n-1的家里。
//        // 而那些没有回到家里的就成了孤魂野鬼流浪在外，他们要么是根本就没有自己的家（数字小于等于0或者大于nums.size()），要么是自己的家被别人占领了（出现了重复）。
//        // 这些流浪汉被临时安置在下标为i的空房子里，之所以有空房子是因为房子i的主人i+1失踪了（数字i+1缺失）。
//        // 因此通过原地构建哈希让各个数字回家，我们就可以找到原始数组中重复的数字还有消失的数字。
//
//        // 用置换的方式实现原地hash 
//        int n = nums.size();
//        for (int i = 0;i < n;i++)
//        {
//            while (nums[i] > 0 && nums[i] <= n && nums[nums[i] - 1] != nums[i]) {
//                swap(nums[nums[i] - 1], nums[i]);
//            }
//        }
//        for (int i = 0;i < n;i++)
//        {
//            if (nums[i] != i + 1)
//                return i + 1;
//        }
//
//        return n + 1;
//    }
//};


// https://leetcode.cn/problems/minimum-deletions-for-at-most-k-distinct-characters/
//class Solution {
//public:
//    int minDeletion(string s, int k) {
//        int count[26] = { 0 };
//        for (auto& ch : s)
//        {
//            count[ch - 'a']++;
//        }
//        ranges::sort(count);
//        int ret = 0;
//        for (int i = 0;i < 26 - k;i++)
//        {
//            ret += count[i];
//        }
//        return ret;
//    }
//};